#pragma once
#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c_master.h"
#include "lvgl.h"

// display.c
esp_err_t display_init(lv_display_t **out_disp);
void display_set_brightness(int percent);   // 0..100
int display_get_brightness(void);
void display_backlight_on(void);   // apply the stored brightness (backlight starts off)

// i2c bus shared by touch + haptics
esp_err_t i2c_bus_init(i2c_master_bus_handle_t *out_bus);

// touch.c
esp_err_t touch_init(i2c_master_bus_handle_t bus, lv_display_t *disp);

// knob.c
typedef void (*knob_cb_t)(int steps);   // +1 clockwise, -1 counter-clockwise
esp_err_t knob_init(knob_cb_t cb);

// haptic.c
typedef enum {
    HAPTIC_TICK = 1,      // light click (knob detent)
    HAPTIC_CLICK,         // tap confirm
    HAPTIC_ALERT,         // incoming approval request
    HAPTIC_NOTIFY,        // notification
} haptic_t;
esp_err_t haptic_init(i2c_master_bus_handle_t bus);
void haptic_play(haptic_t kind);
void haptic_effect(uint8_t effect_id);   // raw DRV2605 library effect 1..123

// battery.c
esp_err_t battery_init(void);
int battery_mv(void);
