// KnobPilot firmware entry point.
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"

#include "hw.h"
#include "proto.h"
#include "ui.h"

static const char *TAG = "main";

static void on_host_msg(const cJSON *msg) { ui_on_host_msg(msg); }
// Note: proto_init runs first so boot logs reach the host; ui_on_host_msg drops messages until ui_init is done.
static void on_knob(int steps) { ui_on_knob(steps); }

static void battery_task(void *arg)
{
    for (;;) {
        vTaskDelay(pdMS_TO_TICKS(30000));
        if (proto_host_alive()) proto_sendf("bat", "\"mv\":%d", battery_mv());
    }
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

    lv_display_t *disp = NULL;
    ESP_ERROR_CHECK(display_init(&disp));

    i2c_master_bus_handle_t bus = NULL;
    ESP_ERROR_CHECK(i2c_bus_init(&bus));
    touch_init(bus, disp);
    haptic_init(bus);
    battery_init();

    ui_init(disp);
    ESP_ERROR_CHECK(knob_init(on_knob));
    xTaskCreate(battery_task, "bat", 3072, NULL, 2, NULL);

    haptic_play(HAPTIC_CLICK);
    proto_sendf("hello", "\"fw\":\"%s\",\"bat_mv\":%d,\"page\":\"home\"", KNOBPILOT_FW_VERSION, battery_mv());
    ESP_LOGI(TAG, "ready (internal free %u, largest %u; DMA free %u)",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL),
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
}
