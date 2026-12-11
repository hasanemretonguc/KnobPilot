// CST816 capacitive touch over the shared I2C bus, exposed to LVGL as a pointer input device.
#include "hw.h"
#include "pwr.h"
#include "board.h"

#include "driver/gpio.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "touch";
static i2c_master_dev_handle_t s_dev;

esp_err_t i2c_bus_init(i2c_master_bus_handle_t *out_bus)
{
    const i2c_master_bus_config_t cfg = {
        .i2c_port = I2C_NUM_0,
        .sda_io_num = PIN_I2C_SDA,
        .scl_io_num = PIN_I2C_SCL,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    return i2c_new_master_bus(&cfg, out_bus);
}

static bool touch_read(uint16_t *x, uint16_t *y)
{
    pwr_count(PWR_TOUCH, 1);
    uint8_t reg = 0x00;
    uint8_t d[7] = {0};
    if (i2c_master_transmit_receive(s_dev, &reg, 1, d, sizeof(d), 20) != ESP_OK) return false;
    if ((d[2] & 0x0F) == 0) return false;
    *x = ((uint16_t)(d[3] & 0x0F) << 8) | d[4];
    *y = ((uint16_t)(d[5] & 0x0F) << 8) | d[6];
    if (*x >= LCD_H_RES) *x = LCD_H_RES - 1;
    if (*y >= LCD_V_RES) *y = LCD_V_RES - 1;
#if DISPLAY_ROTATE_180
    *x = LCD_H_RES - 1 - *x;
    *y = LCD_V_RES - 1 - *y;
#endif
    return true;
}

static void lv_touch_read_cb(lv_indev_t *indev, lv_indev_data_t *data)
{
    static uint16_t last_x, last_y;
    uint16_t x, y;
    if (touch_read(&x, &y)) {
        last_x = x;
        last_y = y;
        data->state = LV_INDEV_STATE_PRESSED;
    } else {
        data->state = LV_INDEV_STATE_RELEASED;
    }
    data->point.x = last_x;
    data->point.y = last_y;
}

esp_err_t touch_init(i2c_master_bus_handle_t bus, lv_display_t *disp)
{
    gpio_config_t rst = {
        .pin_bit_mask = 1ULL << PIN_TP_RST,
        .mode = GPIO_MODE_OUTPUT,
    };
    gpio_config(&rst);
    gpio_set_level(PIN_TP_RST, 0);
    vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(PIN_TP_RST, 1);
    vTaskDelay(pdMS_TO_TICKS(60));

    const i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = I2C_ADDR_TOUCH,
        .scl_speed_hz = 300000,
    };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dev_cfg, &s_dev));

    // Normal mode, and disable auto-sleep so the first tap after idle is not lost.
    uint8_t normal[2] = {0x00, 0x00};
    uint8_t no_sleep[2] = {0xFE, 0x01};
    if (i2c_master_transmit(s_dev, normal, 2, 50) != ESP_OK) ESP_LOGW(TAG, "CST816 not responding");
    i2c_master_transmit(s_dev, no_sleep, 2, 50);

    lvgl_port_lock(0);
    lv_indev_t *indev = lv_indev_create();
    lv_indev_set_type(indev, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(indev, lv_touch_read_cb);
    lv_indev_set_display(indev, disp);
    lvgl_port_unlock();
    ESP_LOGI(TAG, "ready");
    return ESP_OK;
}

// Battery saver (#20): with the screen dark the CST816 may fall asleep by itself (it wakes on touch; the
// first tap can be eaten, the knob wakes the screen too). Lit: auto-sleep off so no tap is lost.
void touch_lowpower(bool on)
{
    if (!s_dev) return;
    uint8_t v[2] = {0xFE, on ? 0x00 : 0x01};
    i2c_master_transmit(s_dev, v, 2, 50);
}
