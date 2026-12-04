#pragma once
#include "cJSON.h"
#include "lvgl.h"

#define KNOBPILOT_FW_VERSION "0.1.0"

void ui_init(lv_display_t *disp);
// Called from the protocol RX task (takes the LVGL lock itself).
void ui_on_host_msg(const cJSON *msg);
// Called from the knob task (takes the LVGL lock itself).
void ui_on_knob(int steps);
