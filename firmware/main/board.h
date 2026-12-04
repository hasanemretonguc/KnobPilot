#pragma once
// Waveshare ESP32-S3-Knob-Touch-LCD-1.8 pin map (ESP32-S3 side).
// Verified against the board schematic (page 2) and Waveshare demo code.

// LCD: ST77916, QSPI
#define PIN_LCD_CS    14
#define PIN_LCD_CLK   13
#define PIN_LCD_D0    15
#define PIN_LCD_D1    16
#define PIN_LCD_D2    17
#define PIN_LCD_D3    18
#define PIN_LCD_RST   21
#define PIN_LCD_BL    47

#define LCD_H_RES     360
#define LCD_V_RES     360
#define LCD_HOST      SPI2_HOST
// Rotate display + touch by 180 degrees (USB-C at the bottom vs. top). 0 or 1.
#define DISPLAY_ROTATE_180  1

// Shared I2C bus: CST816 touch (0x15) + DRV2605 haptics (0x5A)
#define PIN_I2C_SDA   11
#define PIN_I2C_SCL   12
#define PIN_TP_INT    9
#define PIN_TP_RST    10
#define I2C_ADDR_TOUCH   0x15
#define I2C_ADDR_HAPTIC  0x5A

// Knob: bidirectional switch (NOT quadrature). Pulse on A = clockwise, pulse on B = counter-clockwise.
#define PIN_KNOB_A    8
#define PIN_KNOB_B    7

// Battery voltage divider 10k/10k on ADC1_CH0
#define PIN_BAT_ADC   1

// GPIO0 is the audio mux select (I2S_SWITCH_IN). There is no BOOT button on the S3 side,
// so the native USB (USB-Serial-JTAG) must stay alive for flashing. Do not enable TinyUSB.
