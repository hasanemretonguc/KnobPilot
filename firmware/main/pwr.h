// Power analysis (#20): cheap event counters + a sampler that reports CPU load per core, the busiest tasks,
// activity rates and the display state to the host. Off by default; `knobpilot power on` enables it.
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    PWR_FLUSH,       // frames pushed to the panel
    PWR_TOUCH,       // touch controller reads (I2C)
    PWR_KNOB,        // knob sampling timer ticks (3 ms while it is awake)
    PWR_HAPTIC,      // haptic effects played
    PWR_TX_BYTES,    // protocol bytes sent (USB or Wi-Fi)
    PWR_RX_BYTES,    // protocol bytes received
    PWR_RX_MSGS,     // protocol lines received
    PWR_N
} pwr_ctr_t;

void pwr_count(pwr_ctr_t c, uint32_t n);          // safe from any task, timer or ISR
void pwr_init(void);                              // starts the (idle) sampler task
void pwr_set(bool on, int period_s);              // 1..60 s, 0 = off
