#include "proto.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "driver/usb_serial_jtag.h"
#include "driver/usb_serial_jtag_vfs.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#define RX_LINE_MAX  4096
#define HOST_TIMEOUT_US (6 * 1000 * 1000)

static SemaphoreHandle_t s_tx_lock;
static proto_rx_cb_t s_cb;
static volatile int64_t s_last_rx_us;

bool proto_host_alive(void)
{
    return s_last_rx_us && (esp_timer_get_time() - s_last_rx_us) < HOST_TIMEOUT_US;
}

static void tx_raw(const char *buf, size_t len)
{
    // If no host is reading, do not stall callers: drop instead of blocking.
    TickType_t wait = proto_host_alive() ? pdMS_TO_TICKS(50) : 0;
    xSemaphoreTake(s_tx_lock, portMAX_DELAY);
    usb_serial_jtag_write_bytes(buf, len, wait);
    usb_serial_jtag_write_bytes("\n", 1, wait);
    xSemaphoreGive(s_tx_lock);
}

void proto_send(cJSON *msg)
{
    if (!msg) return;
    char *s = cJSON_PrintUnformatted(msg);
    cJSON_Delete(msg);
    if (!s) return;
    tx_raw(s, strlen(s));
    cJSON_free(s);
}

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
    if (n > 0) tx_raw(line, n < (int)sizeof(line) ? (size_t)n : sizeof(line) - 1);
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
    proto_send(o);
    return n;
}

static void rx_task(void *arg)
{
    static char line[RX_LINE_MAX];
    size_t len = 0;
    bool overflow = false;
    uint8_t buf[256];
    for (;;) {
        int n = usb_serial_jtag_read_bytes(buf, sizeof(buf), pdMS_TO_TICKS(100));
        for (int i = 0; i < n; i++) {
            char c = (char)buf[i];
            if (c == '\n' || c == '\r') {
                if (len && !overflow) {
                    line[len] = 0;
                    cJSON *msg = cJSON_Parse(line);
                    if (msg) {
                        s_last_rx_us = esp_timer_get_time();
                        if (s_cb) s_cb(msg);
                        cJSON_Delete(msg);
                    }
                }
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
    usb_serial_jtag_driver_config_t cfg = {
        .tx_buffer_size = 4096,
        .rx_buffer_size = 16384,   // absorbs album-art bursts while a full-frame render holds the UI lock
    };
    esp_err_t err = usb_serial_jtag_driver_install(&cfg);
    if (err != ESP_OK) return err;
    usb_serial_jtag_vfs_use_driver();
    esp_log_set_vprintf(log_vprintf);
    // Large stack: message handlers create LVGL objects and the debug snapshot renders the whole screen here.
    xTaskCreatePinnedToCore(rx_task, "proto_rx", 20480, NULL, 5, NULL, 0);
    return ESP_OK;
}
