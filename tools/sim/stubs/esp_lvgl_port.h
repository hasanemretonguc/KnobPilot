#pragma once
#include <stdbool.h>
static inline bool lvgl_port_lock(int t) { (void)t; return true; }
static inline void lvgl_port_unlock(void) {}
