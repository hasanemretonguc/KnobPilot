// KnobPilot firmware entry point.
#include <stdlib.h>
#include <string.h>
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "driver/rtc_io.h"
#include "esp_sleep.h"
#include "esp_pm.h"
#include "esp_core_dump.h"
#include "esp_timer.h"

#include "board.h"
#include "hw.h"
#include "proto.h"
#include "pwr.h"
#include "ui.h"
#include "wifi_link.h"

static const char *TAG = "main";

static void on_host_msg(const cJSON *msg)
{
    const cJSON *t = cJSON_GetObjectItem(msg, "t");
    if (cJSON_IsString(t) && strcmp(t->valuestring, "pwr") == 0) {   // power analysis on/off (#20)
        const cJSON *on = cJSON_GetObjectItem(msg, "on"), *s = cJSON_GetObjectItem(msg, "s");
        pwr_set(cJSON_IsTrue(on) || (cJSON_IsNumber(on) && on->valueint), cJSON_IsNumber(s) ? s->valueint : 5);
        return;
    }
    ui_on_host_msg(msg);
}
// Note: proto_init runs first so boot logs reach the host; ui_on_host_msg drops messages until ui_init is done.
static void on_knob(int steps) { ui_on_knob(steps); }

// Power (#18): every 5 s read the battery, tell the UI and the host, pick the Wi-Fi power mode,
// report link changes, and put an empty knob into deep sleep before the cell is drained.
#define EMPTY_MV       3400
#define EMPTY_SAMPLES  6          // 30 s below EMPTY_MV
static void power_task(void *arg)
{
    bool last_ext = true, last_alive = false;
    int last_pct = -2, empty = 0, tick = 0;
    proto_link_t last_link = LINK_NONE;
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(5000));
        tick++;
        battery_state_t b;
        battery_poll(&b);
        if (b.ext != last_ext || b.pct != last_pct) {
            if (b.ext != last_ext) {
                ESP_LOGI(TAG, "%s (%d mV)", b.ext ? "external power" : "on battery", b.mv);
                wifi_link_power(!b.ext);
                // Battery saver (#20): 160 MHz and a 60 % backlight cap; the cable gets full speed.
                esp_pm_config_t pm = { .max_freq_mhz = b.ext ? 240 : 160, .min_freq_mhz = b.ext ? 240 : 160 };
                esp_pm_configure(&pm);
                display_set_backlight_cap(b.ext ? 0 : 60);
            }
            ui_knob_battery(b.pct, b.ext);
        }
        bool alive = proto_host_alive();
        proto_link_t link = proto_link();
        if (b.ext != last_ext || b.pct != last_pct || tick % 6 == 0) {
            // ip: the daemon remembers it, so it finds the knob even when a firewall eats the beacon.
            char ip[16];
            wifi_link_ip(ip, sizeof(ip));
            if (alive) proto_sendf("bat", "\"mv\":%d,\"pct\":%d,\"ext\":%d,\"link\":\"%s\",\"ip\":\"%s\"", b.mv, b.pct,
                                   b.ext, proto_link_name(), ip);
        }
        // Cable or Wi-Fi: say so when the computer goes away or comes back over the air.
        if (link == LINK_WIFI && last_link != LINK_WIFI) ui_link_event(UI_LINK_WIFI);
        else if (last_alive && !alive && !proto_usb_alive()) ui_link_event(UI_LINK_LOST);
        last_ext = b.ext;
        last_pct = b.pct;
        last_alive = alive;
        last_link = link;

        empty = (!b.ext && b.avg_mv && b.avg_mv < EMPTY_MV) ? empty + 1 : 0;
        if (empty >= EMPTY_SAMPLES && !proto_usb_alive() && esp_timer_get_time() > 60LL * 1000 * 1000) {
            // Never with a USB host: deep sleep drops USB-Serial-JTAG off the bus (no BOOT button).
            ESP_LOGW(TAG, "battery empty (%d mV): deep sleep, turn the knob to wake", b.avg_mv);
            ui_battery_empty();
            vTaskDelay(pdMS_TO_TICKS(4000));
            display_set_brightness(0);
            rtc_gpio_pullup_en(PIN_KNOB_A);
            rtc_gpio_pullup_en(PIN_KNOB_B);
            esp_sleep_enable_ext1_wakeup((1ULL << PIN_KNOB_A) | (1ULL << PIN_KNOB_B), ESP_EXT1_WAKEUP_ANY_LOW);
            esp_deep_sleep_start();
        }
    }
}

// The last panic, if one was saved: which task, where (addr2line on build/*.elf) and the call chain.
static void report_last_panic(void)
{
    if (esp_core_dump_image_check() != ESP_OK) return;
    esp_core_dump_summary_t *sum = malloc(sizeof(*sum));
    if (sum && esp_core_dump_get_summary(sum) == ESP_OK) {
        char bt[160] = "";
        size_t n = 0;
        for (uint32_t i = 0; i < sum->exc_bt_info.depth && i < 12 && n < sizeof(bt) - 12; i++)
            n += snprintf(bt + n, sizeof(bt) - n, "0x%08x ", (unsigned)sum->exc_bt_info.bt[i]);
        ESP_LOGE(TAG, "LAST PANIC task=%s cause=%u pc=0x%08x vaddr=0x%08x bt=%s", sum->exc_task, (unsigned)sum->ex_info.exc_cause,
                 (unsigned)sum->exc_pc, (unsigned)sum->ex_info.exc_vaddr, bt);
    }
    free(sum);
    esp_core_dump_image_erase();
}

void app_main(void)
{
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase();
        nvs_flash_init();
    }

    ESP_ERROR_CHECK(proto_init(on_host_msg));
    ESP_LOGI(TAG, "KnobPilot %s booting", KNOBPILOT_FW_VERSION);
    report_last_panic();

    lv_display_t *disp = NULL;
    ESP_ERROR_CHECK(display_init(&disp));

    i2c_master_bus_handle_t bus = NULL;
    ESP_ERROR_CHECK(i2c_bus_init(&bus));
    touch_init(bus, disp);
    haptic_init(bus);
    battery_init();

    ui_init(disp);
    ESP_ERROR_CHECK(knob_init(on_knob));
    // Big stack (ui_knob_battery rebuilds the Battery page rows on this task), in PSRAM: internal RAM
    // feeds the display's DMA bounce buffers and the Wi-Fi driver. This task never touches flash.
    xTaskCreatePinnedToCoreWithCaps(power_task, "power", 8192, NULL, 2, NULL, tskNO_AFFINITY, MALLOC_CAP_SPIRAM);
    wifi_link_start();
    pwr_init();

    haptic_play(HAPTIC_CLICK);
    battery_state_t b;
    battery_poll(&b);
    proto_sendf("hello", "\"fw\":\"%s\",\"bat_mv\":%d,\"page\":\"home\"", KNOBPILOT_FW_VERSION, b.mv);
    ESP_LOGI(TAG, "ready (internal free %u, largest %u; DMA free %u)",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
}
