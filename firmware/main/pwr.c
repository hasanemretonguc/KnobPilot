// Power analysis sampler (#20). See pwr.h.
#include "pwr.h"

#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>

#include "esp_heap_caps.h"
#include "esp_pm.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "hw.h"
#include "proto.h"
#include "ui.h"
#include "wifi_link.h"

static _Atomic uint32_t s_ctr[PWR_N];
static volatile int s_period_s;
static TaskHandle_t s_task;

void pwr_count(pwr_ctr_t c, uint32_t n) { atomic_fetch_add_explicit(&s_ctr[c], n, memory_order_relaxed); }

#define MAX_TASKS 40
typedef struct { uint32_t num; uint32_t rt; char name[configMAX_TASK_NAME_LEN]; } snap_t;

static int take(snap_t *out, uint32_t *total)
{
    TaskStatus_t st[MAX_TASKS];
    uint32_t tot = 0;
    UBaseType_t n = uxTaskGetSystemState(st, MAX_TASKS, &tot);
    for (UBaseType_t i = 0; i < n; i++) {
        out[i].num = st[i].xTaskNumber;
        out[i].rt = st[i].ulRunTimeCounter;
        strlcpy(out[i].name, st[i].pcTaskName, sizeof(out[i].name));
    }
    *total = tot;
    return (int)n;
}

static void sampler(void *arg)
{
    snap_t *prev = heap_caps_malloc(sizeof(snap_t) * MAX_TASKS, MALLOC_CAP_SPIRAM);
    snap_t *cur = heap_caps_malloc(sizeof(snap_t) * MAX_TASKS, MALLOC_CAP_SPIRAM);
    if (!prev || !cur) vTaskDelete(NULL);
    for (;;) {
        if (!s_period_s) {
            ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
            continue;
        }
        uint32_t t0, t1, c0[PWR_N], c1[PWR_N];
        int n0 = take(prev, &t0);
        for (int i = 0; i < PWR_N; i++) c0[i] = atomic_load(&s_ctr[i]);
        int64_t us0 = esp_timer_get_time();
        if (ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(s_period_s * 1000)) && !s_period_s) continue;
        int n1 = take(cur, &t1);
        for (int i = 0; i < PWR_N; i++) c1[i] = atomic_load(&s_ctr[i]);
        int64_t us = esp_timer_get_time() - us0;
        uint32_t dt = t1 - t0;
        if (!dt || us <= 0) continue;

        // Per-core busy % from the two idle tasks, and the three busiest non-idle tasks.
        int idle[2] = {0, 0}, ncore = 0;
        struct { char name[configMAX_TASK_NAME_LEN]; int pct; } top[3] = {{"", 0}, {"", 0}, {"", 0}};
        for (int i = 0; i < n1; i++) {
            uint32_t was = 0;
            for (int j = 0; j < n0; j++) if (prev[j].num == cur[i].num) { was = prev[j].rt; break; }
            int pct = (int)((uint64_t)(cur[i].rt - was) * 1000 / dt);   // per mille of wall time
            if (strncmp(cur[i].name, "IDLE", 4) == 0) {
                if (ncore < 2) idle[ncore++] = pct;
                continue;
            }
            for (int k = 0; k < 3; k++) {
                if (pct > top[k].pct) {
                    for (int m = 2; m > k; m--) top[m] = top[m - 1];
                    top[k].pct = pct;
                    strlcpy(top[k].name, cur[i].name, sizeof(top[k].name));
                    break;
                }
            }
        }
        esp_pm_config_t pm;
        int mhz = esp_pm_get_configuration(&pm) == ESP_OK ? pm.max_freq_mhz : 0;   // fails without PM: not fatal
        wifi_ap_record_t ap;
        int rssi = esp_wifi_sta_get_ap_info(&ap) == ESP_OK ? ap.rssi : 0;
        battery_state_t b = battery_state();
        float sec = (float)us / 1e6f;
        ui_power_info_t ui;
        ui_power_info(&ui);
        proto_sendf("pwr",
                    "\"dt\":%d,\"mhz\":%d,\"c0\":%d,\"c1\":%d,"
                    "\"top\":[[\"%s\",%d],[\"%s\",%d],[\"%s\",%d]],"
                    "\"fps\":%.1f,\"touch\":%.1f,\"knob\":%.1f,\"hap\":%u,\"txb\":%.0f,\"rxb\":%.0f,\"rxm\":%.1f,"
                    "\"scr\":\"%s\",\"bl\":%d,\"ref\":%d,\"mv\":%d,\"avg\":%d,\"ext\":%d,\"link\":\"%s\",\"rssi\":%d,"
                    "\"heap\":%u,\"page\":\"%s\"",
                    (int)(us / 1000), mhz, 1000 - idle[0], 1000 - idle[1],
                    top[0].name, top[0].pct, top[1].name, top[1].pct, top[2].name, top[2].pct,
                    (c1[PWR_FLUSH] - c0[PWR_FLUSH]) / sec, (c1[PWR_TOUCH] - c0[PWR_TOUCH]) / sec,
                    (c1[PWR_KNOB] - c0[PWR_KNOB]) / sec, (unsigned)(c1[PWR_HAPTIC] - c0[PWR_HAPTIC]),
                    (c1[PWR_TX_BYTES] - c0[PWR_TX_BYTES]) / sec, (c1[PWR_RX_BYTES] - c0[PWR_RX_BYTES]) / sec,
                    (c1[PWR_RX_MSGS] - c0[PWR_RX_MSGS]) / sec, ui.screen, ui.backlight, ui.refresh_ms, b.mv, b.avg_mv,
                    b.ext, proto_link_name(), rssi, (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL), ui.page);
    }
}

void pwr_init(void)
{
    xTaskCreatePinnedToCoreWithCaps(sampler, "pwrstat", 4096, NULL, 1, &s_task, tskNO_AFFINITY, MALLOC_CAP_SPIRAM);
}

void pwr_set(bool on, int period_s)
{
    if (period_s < 1) period_s = 1;
    if (period_s > 60) period_s = 60;
    s_period_s = on ? period_s : 0;
    if (s_task) xTaskNotifyGive(s_task);
}
