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
void display_set_backlight_cap(int percent);   // max effective backlight %, 0 = none (battery saver, #20)
void display_backlight_on(void);   // apply the stored brightness (backlight starts off)

// i2c bus shared by touch + haptics
esp_err_t i2c_bus_init(i2c_master_bus_handle_t *out_bus);

// touch.c
esp_err_t touch_init(i2c_master_bus_handle_t bus, lv_display_t *disp);
void touch_lowpower(bool on);   // let the touch chip auto-sleep (screen dark on the battery)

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
typedef struct {
    int mv;       // last reading of the board's 5V rail (the cell itself when on the battery)
    int avg_mv;   // smoothed cell voltage (0 on external power)
    int pct;      // estimated charge, -1 = not measured yet (only measurable on the battery)
    bool ext;     // external power (USB host or charger)
} battery_state_t;
void battery_poll(battery_state_t *out);   // take a reading (power task, every few seconds)
battery_state_t battery_state(void);       // last reading
int battery_pct_from_mv(int mv);
