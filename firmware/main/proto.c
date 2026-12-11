#include "proto.h"
#include "pwr.h"
#include "esp_heap_caps.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "lwip/sockets.h"

#include "wifi_link.h"

#define RX_LINE_MAX  4096
#define HOST_TIMEOUT_US (6 * 1000 * 1000)

// Two links carry the same newline-delimited JSON (#18): the USB cable (USB-Serial-JTAG) and an
// authenticated TCP socket over Wi-Fi (wifi_link.c). Reader tasks hand complete lines to one dispatcher
// task, so message handlers always run on the same (big-stack) task whatever the link.
// The cable wins: while the host talks over USB the TCP client is dropped and its lines are ignored,
// so one event never goes out twice (a doubled "enc" is a doubled volume step).
typedef struct {
    char *line;
    uint8_t src;
} rx_item_t;

static SemaphoreHandle_t s_tx_lock;
static QueueHandle_t s_rxq;
static proto_rx_cb_t s_cb;
static volatile int64_t s_last_rx_us, s_last_usb_us;
static volatile int s_tcp_fd = -1;   // authenticated client, -1 = none

static bool recent(int64_t t) { return t && (esp_timer_get_time() - t) < HOST_TIMEOUT_US; }
bool proto_host_alive(void) { return recent(s_last_rx_us); }
bool proto_usb_alive(void) { return recent(s_last_usb_us); }

proto_link_t proto_link(void)
{
    if (proto_usb_alive()) return LINK_USB;
    if (s_tcp_fd >= 0 && proto_host_alive()) return LINK_WIFI;
    return LINK_NONE;
}

const char *proto_link_name(void)
{
    switch (proto_link()) {
    case LINK_USB: return "usb";
    case LINK_WIFI: return "wifi";
    default: return "none";
    }
}

void proto_set_tcp(int fd)
{
    xSemaphoreTake(s_tx_lock, portMAX_DELAY);
    s_tcp_fd = fd;
    xSemaphoreGive(s_tx_lock);
}

static bool tcp_write_all(int fd, const char *buf, size_t len)
{
    while (len) {
        int n = send(fd, buf, len, 0);
        if (n <= 0) return false;
        buf += n;
        len -= (size_t)n;
    }
    return true;
}

static void tx_raw(const char *buf, size_t len, bool log_line)
{
    // A send that logs (lwIP, the USB driver) would come back here holding the lock: drop that line.
    if (xSemaphoreGetMutexHolder(s_tx_lock) == xTaskGetCurrentTaskHandle()) return;
    // A log line (maybe from the lwIP/Wi-Fi tasks) never waits long behind a socket send: drop it instead.
    if (xSemaphoreTake(s_tx_lock, log_line ? pdMS_TO_TICKS(20) : portMAX_DELAY) != pdTRUE) return;
    pwr_count(PWR_TX_BYTES, (uint32_t)len + 1);
    int fd = s_tcp_fd;
    // Firmware logs stay on USB: a log written from inside the Wi-Fi/lwIP tasks must never block on a socket.
    if (fd >= 0 && !log_line && !proto_usb_alive()) {
        if (!tcp_write_all(fd, buf, len) || !tcp_write_all(fd, "\n", 1)) {
            s_tcp_fd = -1;
            shutdown(fd, SHUT_RDWR);   // the reader task notices and cleans up
        }
    } else {
        // If no host is reading, do not stall callers: drop instead of blocking.
        TickType_t wait = proto_usb_alive() ? pdMS_TO_TICKS(50) : 0;
        usb_serial_jtag_write_bytes(buf, len, wait);
        usb_serial_jtag_write_bytes("\n", 1, wait);
    }
    xSemaphoreGive(s_tx_lock);
}

static void send_json(cJSON *msg, bool log_line)
{
    if (!msg) return;
    char *s = cJSON_PrintUnformatted(msg);
    cJSON_Delete(msg);
    if (!s) return;
    tx_raw(s, strlen(s), log_line);
    cJSON_free(s);
}

void proto_send(cJSON *msg) { send_json(msg, false); }

void proto_sendf(const char *type, const char *fields_fmt, ...)
{
    char fields[384] = "";
    if (fields_fmt && *fields_fmt) {
        va_list ap;
        va_start(ap, fields_fmt);
        vsnprintf(fields, sizeof(fields), fields_fmt, ap);
        va_end(ap);
    }
    char line[512];
    int n = snprintf(line, sizeof(line), "{\"t\":\"%s\"%s%s}", type, fields[0] ? "," : "", fields);
    if (n > 0) tx_raw(line, n < (int)sizeof(line) ? (size_t)n : sizeof(line) - 1, false);
}

// Route ESP_LOG output into {"t":"log"} frames so the wire stays line-delimited JSON.
static int log_vprintf(const char *fmt, va_list ap)
{
    char msg[256];
    int n = vsnprintf(msg, sizeof(msg), fmt, ap);
    if (n <= 0) return n;
    // Strip trailing newline and ANSI color codes.
    size_t len = strnlen(msg, sizeof(msg));
    while (len && (msg[len - 1] == '\n' || msg[len - 1] == '\r')) msg[--len] = 0;
    cJSON *o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "t", "log");
    cJSON_AddStringToObject(o, "m", msg);
    send_json(o, true);
    return n;
}

void proto_push_line(const char *line, size_t len, proto_src_t src)
{
    if (!len || !s_rxq) return;
    pwr_count(PWR_RX_BYTES, (uint32_t)len + 1);
    pwr_count(PWR_RX_MSGS, 1);
    rx_item_t it = { .line = malloc(len + 1), .src = (uint8_t)src };
    if (!it.line) return;
    memcpy(it.line, line, len);
    it.line[len] = 0;
    xQueueSend(s_rxq, &it, portMAX_DELAY);   // a full queue back-pressures the reader (USB buffer / TCP window)
}

static void dispatch_task(void *arg)
{
    rx_item_t it;
    for (;;) {
        if (xQueueReceive(s_rxq, &it, portMAX_DELAY) != pdTRUE) continue;
        cJSON *msg = cJSON_Parse(it.line);
        free(it.line);
        if (!msg) continue;
        int64_t now = esp_timer_get_time();
        if (it.src == SRC_USB) {
            bool was_usb = proto_usb_alive();
            s_last_usb_us = now;
            if (!was_usb && s_tcp_fd >= 0) {
                ESP_LOGI("proto", "host on USB: dropping the Wi-Fi link");
                wifi_link_kick();
            }
        } else if (proto_usb_alive()) {
            cJSON_Delete(msg);   // the cable wins
            continue;
        }
        s_last_rx_us = now;
        const char *t = cJSON_GetStringValue(cJSON_GetObjectItem(msg, "t"));
        if (t && (strcmp(t, "wifi") == 0 || strcmp(t, "pair") == 0)) {
            // Credentials and the link key are only ever accepted over the cable.
            if (it.src == SRC_USB) wifi_link_cmd(msg);
        } else if (s_cb) {
            s_cb(msg);
        }
        cJSON_Delete(msg);
    }
}

static void usb_rx_task(void *arg)
{
    char *line = heap_caps_malloc(RX_LINE_MAX, MALLOC_CAP_SPIRAM);   // PSRAM: 4 KB of internal RAM stay free for Wi-Fi
    if (!line) vTaskDelete(NULL);
    size_t len = 0;
    bool overflow = false;
    uint8_t buf[256];
    for (;;) {
        int n = usb_serial_jtag_read_bytes(buf, sizeof(buf), pdMS_TO_TICKS(100));
        for (int i = 0; i < n; i++) {
            char c = (char)buf[i];
            if (c == '\n' || c == '\r') {
                if (len && !overflow) proto_push_line(line, len, SRC_USB);
                len = 0;
                overflow = false;
            } else if (len < RX_LINE_MAX - 1) {
                line[len++] = c;
            } else {
                overflow = true;
            }
        }
    }
}

esp_err_t proto_init(proto_rx_cb_t cb)
{
    s_cb = cb;
    s_tx_lock = xSemaphoreCreateMutex();
    s_rxq = xQueueCreate(24, sizeof(rx_item_t));
    usb_serial_jtag_driver_config_t cfg = {
        .tx_buffer_size = 4096,
        .rx_buffer_size = 16384,   // absorbs album-art bursts while a full-frame render holds the UI lock
    };
    esp_err_t err = usb_serial_jtag_driver_install(&cfg);
    if (err != ESP_OK) return err;
    usb_serial_jtag_vfs_use_driver();
    esp_log_set_vprintf(log_vprintf);
    // Large stack: message handlers create LVGL objects and the debug snapshot renders the whole screen here.
    xTaskCreatePinnedToCore(dispatch_task, "proto_rx", 20480, NULL, 5, NULL, 0);
    xTaskCreatePinnedToCore(usb_rx_task, "usb_rx", 3072, NULL, 5, NULL, 0);
    return ESP_OK;
}
