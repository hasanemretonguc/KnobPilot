// DRV2605 haptic driver with an LRA motor, internal-trigger mode, ROM library 6 (LRA).
#include "hw.h"
#include "pwr.h"
#include "board.h"

#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

static const char *TAG = "haptic";
static i2c_master_dev_handle_t s_dev;
static QueueHandle_t s_q;
static bool s_ok;

#define REG_STATUS    0x00
#define REG_MODE      0x01
#define REG_RTP       0x02
#define REG_LIBRARY   0x03
#define REG_WAVESEQ1  0x04
#define REG_WAVESEQ2  0x05
#define REG_GO        0x0C
#define REG_FEEDBACK  0x1A
#define REG_CONTROL3  0x1D

static esp_err_t wr(uint8_t reg, uint8_t val)
{
    uint8_t b[2] = {reg, val};
    return i2c_master_transmit(s_dev, b, 2, 50);
}

static esp_err_t rd(uint8_t reg, uint8_t *val)
{
    return i2c_master_transmit_receive(s_dev, &reg, 1, val, 1, 50);
}

static void haptic_task(void *arg)
{
    uint8_t seq[3];
    for (;;) {
        if (xQueueReceive(s_q, seq, portMAX_DELAY) != pdTRUE) continue;
        pwr_count(PWR_HAPTIC, 1);
        wr(REG_MODE, 0x00);   // out of standby (it idles at ~25 uA there instead of ~2 mA, #20)
        wr(REG_WAVESEQ1, seq[0]);
        wr(REG_WAVESEQ1 + 1, seq[1]);
        wr(REG_WAVESEQ1 + 2, seq[2]);
        wr(REG_WAVESEQ1 + 3, 0);
        wr(REG_GO, 1);
        // Wait for playback to finish so effects do not cut each other off.
        uint8_t go = 1;
        for (int i = 0; i < 100 && go; i++) {
            vTaskDelay(pdMS_TO_TICKS(5));
            if (rd(REG_GO, &go) != ESP_OK) break;
        }
        if (!uxQueueMessagesWaiting(s_q)) wr(REG_MODE, 0x40);   // back to standby
    }
}

esp_err_t haptic_init(i2c_master_bus_handle_t bus)
{
    const i2c_device_config_t cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = I2C_ADDR_HAPTIC,
        .scl_speed_hz = 300000,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &cfg, &s_dev));

    uint8_t status = 0;
    if (rd(REG_STATUS, &status) != ESP_OK) {
        ESP_LOGW(TAG, "DRV2605 not found");
        return ESP_ERR_NOT_FOUND;
    }
    uint8_t fb = 0;
    rd(REG_FEEDBACK, &fb);
    wr(REG_MODE, 0x00);                 // out of standby, internal trigger
    wr(REG_RTP, 0x00);
    wr(REG_FEEDBACK, fb | 0x80);        // N_ERM_LRA = 1 (LRA)
    wr(REG_LIBRARY, 6);                 // LRA library
    wr(REG_CONTROL3, 0xA8);             // value verified on this board by the community test app

    wr(REG_MODE, 0x40);                 // standby until the first effect (#20)
    s_q = xQueueCreate(8, 3);
    xTaskCreatePinnedToCore(haptic_task, "haptic", 3072, NULL, 3, NULL, 0);
    s_ok = true;
    ESP_LOGI(TAG, "ready (status 0x%02x)", status);
    return ESP_OK;
}

static void play_seq(uint8_t a, uint8_t b, uint8_t c)
{
    if (!s_ok) return;
    uint8_t seq[3] = {a, b, c};
    xQueueSend(s_q, seq, 0);
}

void haptic_effect(uint8_t effect_id)
{
    if (effect_id >= 1 && effect_id <= 123) play_seq(effect_id, 0, 0);
}

void haptic_play(haptic_t kind)
{
    switch (kind) {
    case HAPTIC_TICK:   play_seq(24, 0, 0); break;              // sharp tick 1 - 100%
    case HAPTIC_CLICK:  play_seq(1, 0, 0); break;               // strong click 100%
    case HAPTIC_ALERT:  play_seq(52, 0x80 | 15, 52); break;     // pulsing strong, 150 ms gap, again
    case HAPTIC_NOTIFY: play_seq(10, 0, 0); break;              // double click 100%
    }
}
