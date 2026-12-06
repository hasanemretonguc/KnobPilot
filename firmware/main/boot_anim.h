#pragma once
#include "lvgl.h"

#define BOOT_ANIM_COUNT 4
// Plays one of the boot animations on lv_layer_top (which = -1: random). Call with the LVGL lock held.
// A tap skips it. done() runs (LVGL lock held) once the overlay is gone.
void boot_anim_start(int which, void (*done)(void));
