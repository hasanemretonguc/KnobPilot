idf_component_register(
    SRCS "main.c" "display.c" "cat_frames.c" "bt_icons.c" "fonts/kp_font_14.c" "fonts/kp_font_16.c" "fonts/kp_font_20.c" "fonts/kp_font_28.c" "touch.c" "knob.c" "haptic.c" "battery.c" "proto.c" "boot_anim.c" "ui.c"
    INCLUDE_DIRS "."
    REQUIRES esp_lcd esp_driver_spi esp_driver_i2c esp_driver_gpio esp_driver_ledc
             esp_driver_usb_serial_jtag esp_adc esp_timer json nvs_flash mbedtls esp_mm
)
