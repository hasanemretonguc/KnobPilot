// Direct link over Bluetooth LE (#31). ESP-IDF has no Wi-Fi Direct and macOS offers no API for it, so the
// "direct" path is BLE: the computer keeps its Wi-Fi, the knob needs no access point.
//
// One GATT service with two characteristics: RX (the host writes, with or without response) and TX (the
// knob notifies). Both carry the same newline-delimited JSON as the cable, cut into MTU-sized pieces.
// After the host subscribes to TX the knob sends {"t":"auth",...}; the host must answer with the proof
// for one of the paired keys (wifi_link.c link_verify) before any line reaches the UI. pair/wifi/profile
// stay cable-only (proto.c). The radio is shared with Wi-Fi: link_mgr.c decides which one runs.
#include "ble_link.h"

#include <string.h>

#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/stream_buffer.h"
#include "freertos/task.h"
#include "host/ble_hs.h"
#include "host/util/util.h"
#include "nimble/nimble_port.h"
#include "nimble/nimble_port_freertos.h"
#include "services/gap/ble_svc_gap.h"
#include "services/gatt/ble_svc_gatt.h"

#include "proto.h"
#include "wifi_link.h"

static const char *TAG = "ble";

#define LINE_MAX_BLE   4096
#define RX_BUF_BYTES   (16 * 1024)    // host writes land here (PSRAM); album art arrives in bursts
#define AUTH_TIMEOUT_US (5 * 1000 * 1000)
#define MIN_DMA_FREE   (28 * 1024)    // same guard as wifi_link.c: the display's bounce buffers come first

// UUIDs of ble_link.h, little-endian
static const ble_uuid128_t SVC_UUID = BLE_UUID128_INIT(0x95, 0xe2, 0xed, 0xeb, 0x1b, 0xa0, 0x39, 0x8a,
                                                       0xdf, 0x4b, 0xd3, 0x8e, 0x00, 0x75, 0xc8, 0xa3);
static const ble_uuid128_t RX_UUID = BLE_UUID128_INIT(0x95, 0xe2, 0xed, 0xeb, 0x1b, 0xa0, 0x39, 0x8a,
                                                      0xdf, 0x4b, 0xd3, 0x8e, 0x01, 0x75, 0xc8, 0xa3);
static const ble_uuid128_t TX_UUID = BLE_UUID128_INIT(0x95, 0xe2, 0xed, 0xeb, 0x1b, 0xa0, 0x39, 0x8a,
                                                      0xdf, 0x4b, 0xd3, 0x8e, 0x02, 0x75, 0xc8, 0xa3);

static volatile bool s_on, s_nomem, s_authed, s_battery = true;
static volatile uint16_t s_conn = BLE_HS_CONN_HANDLE_NONE;
static uint16_t s_tx_handle;
static uint8_t s_addr_type;
static char s_nonce[33];
static volatile bool s_challenged;   // this connection got a fresh challenge; the nonce is good for one answer
static SemaphoreHandle_t s_bmx;      // the stack's life (start/stop) vs. the rx task and the power task
static StreamBufferHandle_t s_rx;
static TaskHandle_t s_rx_task;
static esp_timer_handle_t s_auth_timer;
static char s_name[24];

static int chr_access(uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctxt, void *arg);
static int gap_event(struct ble_gap_event *ev, void *arg);

static const struct ble_gatt_svc_def SVCS[] = {
    {
        .type = BLE_GATT_SVC_TYPE_PRIMARY,
        .uuid = &SVC_UUID.u,
        .characteristics = (struct ble_gatt_chr_def[]){
            { .uuid = &RX_UUID.u, .access_cb = chr_access,
              .flags = BLE_GATT_CHR_F_WRITE | BLE_GATT_CHR_F_WRITE_NO_RSP },
            { .uuid = &TX_UUID.u, .access_cb = chr_access, .val_handle = &s_tx_handle,
              .flags = BLE_GATT_CHR_F_NOTIFY },
            { 0 },
        },
    },
    { 0 },
};

bool ble_link_on(void) { return s_on; }
bool ble_link_linked(void) { return s_on && s_authed && s_conn != BLE_HS_CONN_HANDLE_NONE; }

const char *ble_link_state(void)
{
    if (s_nomem) return "nomem";
    if (!s_on) return "off";
    return ble_link_linked() ? "linked" : "adv";
}

// ---------- sending ----------
// Raw notify of one piece; the stack may be out of buffers for a moment while the host is slow.
static bool notify(const uint8_t *p, size_t n)
{
    for (int tries = 0; tries < 200; tries++) {
        uint16_t c = s_conn;
        if (c == BLE_HS_CONN_HANDLE_NONE) return false;
        struct os_mbuf *om = ble_hs_mbuf_from_flat(p, n);
        if (om) {
            int rc = ble_gatts_notify_custom(c, s_tx_handle, om);   // consumes om either way
            if (rc == 0) return true;
            if (rc != BLE_HS_ENOMEM && rc != BLE_HS_EBUSY) return false;
        }
        vTaskDelay(pdMS_TO_TICKS(5));
    }
    return false;
}

static bool send_raw(const char *buf, size_t len)
{
    uint16_t c = s_conn;
    if (c == BLE_HS_CONN_HANDLE_NONE) return false;
    size_t chunk = ble_att_mtu(c);
    chunk = chunk > 3 ? chunk - 3 : 20;
    while (len) {
        size_t n = len < chunk ? len : chunk;
        if (!notify((const uint8_t *)buf, n)) return false;
        buf += n;
        len -= n;
    }
    return true;
}

bool ble_link_send(const char *buf, size_t len)
{
    if (!ble_link_linked()) return false;
    if (send_raw(buf, len) && send_raw("\n", 1)) return true;
    ble_link_kick();
    return false;
}

// ---------- receiving ----------
static int chr_access(uint16_t conn, uint16_t attr, struct ble_gatt_access_ctxt *ctxt, void *arg)
{
    if (ctxt->op != BLE_GATT_ACCESS_OP_WRITE_CHR) return BLE_ATT_ERR_UNLIKELY;
    for (struct os_mbuf *om = ctxt->om; om; om = SLIST_NEXT(om, om_next)) {
        // A full buffer means the UI is busy: hold the host for a moment (its writes back up) rather than
        // lose bytes in the middle of a line.
        if (xStreamBufferSend(s_rx, om->om_data, om->om_len, pdMS_TO_TICKS(200)) != om->om_len) {
            ESP_LOGW(TAG, "rx overflow: dropping the host");
            ble_link_kick();
            return BLE_ATT_ERR_INSUFFICIENT_RES;
        }
    }
    return 0;
}

static void handle_line(char *line, size_t len)
{
    if (!s_authed) {
        // Only an answer to this connection's own challenge counts: a recorded answer from an earlier
        // connection (the link is not encrypted) must not get in. Bytes before the challenge are dropped.
        xSemaphoreTake(s_bmx, portMAX_DELAY);
        bool live = s_on && s_conn != BLE_HS_CONN_HANDLE_NONE;
        if (!live || !s_challenged) {
            xSemaphoreGive(s_bmx);
            return;
        }
        char ok[128];
        line[len] = 0;
        int who = link_verify(s_nonce, line, ok, sizeof(ok));
        s_challenged = false;                 // one answer per challenge
        memset(s_nonce, 0, sizeof(s_nonce));
        if (who < 0 || !send_raw(ok, strlen(ok)) || !send_raw("\n", 1)) {
            xSemaphoreGive(s_bmx);
            ESP_LOGW(TAG, "host refused");
            ble_link_kick();
            return;
        }
        esp_timer_stop(s_auth_timer);
        s_authed = true;
        proto_set_ble(true);
        ESP_LOGI(TAG, "host linked over Bluetooth (mtu %u)", (unsigned)ble_att_mtu(s_conn));
        xSemaphoreGive(s_bmx);
        return;
    }
    proto_push_line(line, len, SRC_BLE);
}

static void rx_task(void *arg)
{
    char *line = heap_caps_malloc(LINE_MAX_BLE, MALLOC_CAP_SPIRAM);
    uint8_t chunk[256];
    size_t len = 0;
    bool overflow = false;
    for (;;) {
        size_t n = xStreamBufferReceive(s_rx, chunk, sizeof(chunk), portMAX_DELAY);
        if (ulTaskNotifyTake(pdTRUE, 0)) { len = 0; overflow = false; }   // a new connection: forget the old tail
        for (size_t i = 0; i < n && line; i++) {
            char c = (char)chunk[i];
            if (c == '\n' || c == '\r') {
                if (len && !overflow) handle_line(line, len);
                len = 0;
                overflow = false;
            } else if (len < LINE_MAX_BLE - 1) {
                line[len++] = c;
            } else {
                overflow = true;
            }
        }
    }
}

// ---------- GAP ----------
static void adv_start(void)
{
    if (!s_on || s_conn != BLE_HS_CONN_HANDLE_NONE) return;
    struct ble_hs_adv_fields f = { 0 };
    f.flags = BLE_HS_ADV_F_DISC_GEN | BLE_HS_ADV_F_BREDR_UNSUP;
    f.uuids128 = &SVC_UUID;
    f.num_uuids128 = 1;
    f.uuids128_is_complete = 1;
    int rc = ble_gap_adv_set_fields(&f);
    struct ble_hs_adv_fields r = { 0 };
    r.name = (uint8_t *)s_name;
    r.name_len = strlen(s_name);
    r.name_is_complete = 1;
    if (rc == 0) rc = ble_gap_adv_rsp_set_fields(&r);
    // The computer scans when it lost the knob: 100 ms on the cable, 500 ms on the battery.
    struct ble_gap_adv_params p = { 0 };
    p.conn_mode = BLE_GAP_CONN_MODE_UND;
    p.disc_mode = BLE_GAP_DISC_MODE_GEN;
    p.itvl_min = BLE_GAP_ADV_ITVL_MS(s_battery ? 500 : 100);
    p.itvl_max = BLE_GAP_ADV_ITVL_MS(s_battery ? 600 : 150);
    if (rc == 0) rc = ble_gap_adv_start(s_addr_type, NULL, BLE_HS_FOREVER, &p, gap_event, NULL);
    if (rc != 0 && rc != BLE_HS_EALREADY) ESP_LOGW(TAG, "advertising failed: %d", rc);
}

static void auth_timeout(void *arg)
{
    if (!s_authed) {
        ESP_LOGW(TAG, "no handshake: dropping the host");
        ble_link_kick();
    }
}

static int gap_event(struct ble_gap_event *ev, void *arg)
{
    switch (ev->type) {
    case BLE_GAP_EVENT_CONNECT:
        if (ev->connect.status != 0) { adv_start(); break; }
        s_authed = false;
        s_challenged = false;
        memset(s_nonce, 0, sizeof(s_nonce));
        s_conn = ev->connect.conn_handle;
        if (s_rx_task) xTaskNotifyGive(s_rx_task);
        esp_timer_stop(s_auth_timer);
        esp_timer_start_once(s_auth_timer, AUTH_TIMEOUT_US + 10 * 1000 * 1000);   // subscribe + handshake
        ESP_LOGI(TAG, "host connected");
        break;
    case BLE_GAP_EVENT_DISCONNECT:
        ESP_LOGW(TAG, "host gone (reason 0x%x)", ev->disconnect.reason);   // warning: it reaches the daemon log
        esp_timer_stop(s_auth_timer);
        // Connection gone first: a send in progress (proto.c holds its TX lock meanwhile) stops retrying at
        // once instead of keeping this task waiting for the lock.
        s_conn = BLE_HS_CONN_HANDLE_NONE;
        s_challenged = false;
        memset(s_nonce, 0, sizeof(s_nonce));
        if (s_authed) proto_set_ble(false);
        s_authed = false;
        adv_start();
        break;
    case BLE_GAP_EVENT_SUBSCRIBE:
        // The host listens: challenge it. Every key the knob remembers may answer.
        if (ev->subscribe.attr_handle == s_tx_handle && ev->subscribe.cur_notify && !s_authed) {
            char line[160];
            link_challenge(s_nonce, line, sizeof(line));
            s_challenged = true;
            esp_timer_stop(s_auth_timer);
            esp_timer_start_once(s_auth_timer, AUTH_TIMEOUT_US);
            if (!send_raw(line, strlen(line)) || !send_raw("\n", 1)) ble_link_kick();
        }
        break;
    case BLE_GAP_EVENT_ADV_COMPLETE:
        adv_start();
        break;
    case BLE_GAP_EVENT_MTU:
        ESP_LOGI(TAG, "mtu %u", ev->mtu.value);
        break;
    default:
        break;
    }
    return 0;
}

static void on_sync(void)
{
    ble_hs_util_ensure_addr(0);
    ble_hs_id_infer_auto(0, &s_addr_type);
    adv_start();
}

static void on_reset(int reason) { ESP_LOGW(TAG, "stack reset: %d", reason); }

static void host_task(void *arg)
{
    nimble_port_run();   // returns after nimble_port_stop()
    nimble_port_freertos_deinit();
}

void ble_link_power(bool on_battery)
{
    if (s_battery == on_battery) return;
    s_battery = on_battery;
    if (!s_bmx) return;
    xSemaphoreTake(s_bmx, portMAX_DELAY);   // not while the stack is being taken down
    if (s_on && s_conn == BLE_HS_CONN_HANDLE_NONE) {
        ble_gap_adv_stop();
        adv_start();
    }
    xSemaphoreGive(s_bmx);
}

void ble_link_kick(void)
{
    uint16_t c = s_conn;
    if (c != BLE_HS_CONN_HANDLE_NONE) ble_gap_terminate(c, BLE_ERR_REM_USER_CONN_TERM);
}

void ble_link_start(void)
{
    if (s_on || s_nomem || !link_paired()) return;
    if (!s_rx) {
        s_bmx = xSemaphoreCreateMutex();
        s_rx = xStreamBufferCreateWithCaps(RX_BUF_BYTES, 1, MALLOC_CAP_SPIRAM);
        const esp_timer_create_args_t ta = { .callback = auth_timeout, .name = "ble_auth" };
        esp_timer_create(&ta, &s_auth_timer);
        xTaskCreatePinnedToCoreWithCaps(rx_task, "ble_rx", 4096, NULL, 5, &s_rx_task, 0, MALLOC_CAP_SPIRAM);
    }
    snprintf(s_name, sizeof(s_name), "KnobPilot %s", link_knob_id());
    ESP_LOGI(TAG, "before init: internal DMA free %u",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
    if (nimble_port_init() != ESP_OK) {
        ESP_LOGE(TAG, "init failed");
        return;
    }
    ble_hs_cfg.sync_cb = on_sync;
    ble_hs_cfg.reset_cb = on_reset;
    ble_svc_gap_init();
    ble_svc_gatt_init();
    ble_gatts_count_cfg(SVCS);
    ble_gatts_add_svcs(SVCS);
    ble_svc_gap_device_name_set(s_name);
    ble_att_set_preferred_mtu(247);
    s_on = true;
    nimble_port_freertos_init(host_task);
    size_t dma = heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    ESP_LOGI(TAG, "started (internal DMA free %u, largest %u)", (unsigned)dma,
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
    if (dma < MIN_DMA_FREE) {
        ESP_LOGE(TAG, "not enough internal RAM left for the display (%u): Bluetooth off", (unsigned)dma);
        ble_link_stop();
        s_nomem = true;
    }
}

void ble_link_stop(void)
{
    if (!s_on) return;
    ble_link_kick();
    for (int i = 0; i < 50 && s_conn != BLE_HS_CONN_HANDLE_NONE; i++) vTaskDelay(pdMS_TO_TICKS(10));
    xSemaphoreTake(s_bmx, portMAX_DELAY);   // the rx task is not in the middle of a handshake reply
    esp_timer_stop(s_auth_timer);
    if (s_authed) proto_set_ble(false);
    s_authed = false;
    s_challenged = false;
    s_conn = BLE_HS_CONN_HANDLE_NONE;
    s_on = false;
    ble_gap_adv_stop();
    nimble_port_stop();
    nimble_port_deinit();
    xSemaphoreGive(s_bmx);
    ESP_LOGI(TAG, "stopped (internal DMA free %u)",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
}
