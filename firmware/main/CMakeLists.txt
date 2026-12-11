# Display styles (#9): their fonts and the Style tab previews.
file(GLOB STYLE_SRCS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "fonts/st_*.c" "assets/*.c")
if(CONFIG_KP_PORT_ICONS)
    file(GLOB ICON_SRCS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} "fonts/kp_icons_*.c")
    list(APPEND STYLE_SRCS ${ICON_SRCS})
endif()

idf_component_register(
    SRCS ${STYLE_SRCS} "main.c" "display.c" "cat_frames.c" "bt_icons.c" "fonts/kp_font_14.c" "fonts/kp_font_16.c" "fonts/kp_font_20.c" "fonts/kp_font_28.c" "touch.c" "knob.c" "haptic.c" "battery.c" "proto.c" "wifi_link.c" "pwr.c" "boot_anim.c" "ui.c"
    INCLUDE_DIRS "."
    REQUIRES esp_lcd esp_driver_spi esp_driver_i2c esp_driver_gpio esp_driver_ledc
             esp_driver_usb_serial_jtag esp_adc esp_timer json nvs_flash mbedtls esp_mm
             esp_wifi esp_netif esp_event lwip esp_pm espcoredump
)
