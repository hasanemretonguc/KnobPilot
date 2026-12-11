#include "hw.h"
#include "pwr.h"
#include "board.h"
#include "lcd_init_cmds.h"

#include "driver/ledc.h"
#include "driver/spi_master.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_st77916.h"
#include "esp_log.h"
#include "esp_lvgl_port.h"
#include "esp_heap_caps.h"
#ifndef KP_PERF
#define KP_PERF 0
#endif
#include "esp_timer.h"

static const char *TAG = "display";

#define BL_LEDC_TIMER    LEDC_TIMER_0
#define BL_LEDC_CHANNEL  LEDC_CHANNEL_0
#define BL_LEDC_RES      LEDC_TIMER_10_BIT
#define BL_LEDC_MAX      ((1 << 10) - 1)

#ifndef LCD_PCLK_HZ
#define LCD_PCLK_HZ (80 * 1000 * 1000)   // vendor default 40 MHz; halves the time to push a frame
#endif
#define DRAW_BUF_LINES   12   // SPI transaction size: PSRAM frame is bounced through internal RAM in 12-line chunks
                              // (was 16; #18 made room for the Wi-Fi driver: 3 x 8.6 KB instead of 3 x 11.5 KB)

static int s_brightness = 80;

static void backlight_init(void)
{
    const ledc_timer_config_t timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .duty_resolution = BL_LEDC_RES,
        .timer_num = BL_LEDC_TIMER,
        .freq_hz = 20000,
        .clk_cfg = LEDC_AUTO_CLK,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&timer));
    const ledc_channel_config_t ch = {
        .gpio_num = PIN_LCD_BL,
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .channel = BL_LEDC_CHANNEL,
        .timer_sel = BL_LEDC_TIMER,
        .duty = 0,
        .hpoint = 0,
    };
    ESP_ERROR_CHECK(ledc_channel_config(&ch));
}

static int s_bl_cap;   // 0 = no cap
void display_set_backlight_cap(int percent)
{
    s_bl_cap = percent;
    display_set_brightness(s_brightness);
}

void display_set_brightness(int percent)
{
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    s_brightness = percent;
    if (s_bl_cap && percent > s_bl_cap) percent = s_bl_cap;   // on the battery the backlight is the biggest draw (#20)
    // Perceptual curve: small values stay visible, top end is not wasted.
    uint32_t duty = (uint32_t)(BL_LEDC_MAX * (percent * percent) / 10000);
    if (percent > 0 && duty < 8) duty = 8;
    ledc_set_duty(LEDC_LOW_SPEED_MODE, BL_LEDC_CHANNEL, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, BL_LEDC_CHANNEL);
}

int display_get_brightness(void) { return s_brightness; }
void display_backlight_on(void) { display_set_brightness(s_brightness); }

// Flush watchdog: when the SPI driver cannot queue a frame (no internal DMA memory for the bounce
// buffer: "spi transmit (queue) color failed"), the LVGL port never reports the flush as done and
// LVGL waits for it forever (task_wdt on taskLVGL, frozen screen). After 500 ms that frame is given
// up so the next one can go out.
static lv_display_t *s_disp;
static volatile int64_t s_wait_since;   // 0 = not waiting for a flush

static void flush_wait_cb(lv_event_t *e)
{
    if (lv_event_get_code(e) == LV_EVENT_FLUSH_WAIT_START) pwr_count(PWR_FLUSH, 1);
    s_wait_since = lv_event_get_code(e) == LV_EVENT_FLUSH_WAIT_START ? esp_timer_get_time() : 0;
}

static void flush_guard_cb(void *arg)
{
    int64_t since = s_wait_since;
    if (since && esp_timer_get_time() - since > 500 * 1000) {
        s_wait_since = 0;
        ESP_LOGW(TAG, "flush lost, frame dropped (internal DMA free %u, largest %u)",
                 (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL),
                 (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
        lv_display_flush_ready(s_disp);
    }
}

// Perf log (#9), build with -DKP_PERF=1: frames, render and flush-wait time per 5 s window, printed to the serial log.
#if KP_PERF
static int64_t s_r0, s_f0, s_win;
static uint32_t s_frames, s_rsum, s_rmax, s_fsum, s_fmax;

static void perf_cb(lv_event_t *e)
{
    lv_event_code_t c = lv_event_get_code(e);
    int64_t now = esp_timer_get_time();
    if (c == LV_EVENT_RENDER_START) { s_r0 = now; return; }
    if (c == LV_EVENT_FLUSH_WAIT_START) { s_f0 = now; return; }
    if (c == LV_EVENT_FLUSH_WAIT_FINISH) {
        uint32_t d = (uint32_t)(now - s_f0); s_fsum += d; if (d > s_fmax) s_fmax = d; return;
    }
    uint32_t d = (uint32_t)(now - s_r0); s_frames++; s_rsum += d; if (d > s_rmax) s_rmax = d;
    if (!s_win) s_win = now;
    if (now - s_win >= 5000000) {
        ESP_LOGW(TAG, "perf: %.1f fps, render avg %u max %u ms, flush wait avg %u max %u ms",
                 s_frames * 1e6 / (double)(now - s_win), (unsigned)(s_rsum / s_frames / 1000),
                 (unsigned)(s_rmax / 1000), (unsigned)(s_fsum / s_frames / 1000), (unsigned)(s_fmax / 1000));
        s_win = now; s_frames = s_rsum = s_rmax = s_fsum = s_fmax = 0;
    }
}

#endif

// ST77916 needs flush areas aligned to even pixel boundaries.
static void rounder_cb(lv_event_t *e)
{
    lv_area_t *a = (lv_area_t *)lv_event_get_param(e);
    a->x1 &= ~1;
    a->y1 &= ~1;
    a->x2 |= 1;
    a->y2 |= 1;
}

esp_err_t display_init(lv_display_t **out_disp)
{
    backlight_init();

    ESP_LOGI(TAG, "QSPI bus");
    const spi_bus_config_t buscfg = ST77916_PANEL_BUS_QSPI_CONFIG(
        PIN_LCD_CLK, PIN_LCD_D0, PIN_LCD_D1, PIN_LCD_D2, PIN_LCD_D3,
        LCD_H_RES * DRAW_BUF_LINES * sizeof(uint16_t));
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_HOST, &buscfg, SPI_DMA_CH_AUTO));

    esp_lcd_panel_io_handle_t io = NULL;
    esp_lcd_panel_io_spi_config_t io_cfg = ST77916_PANEL_IO_QSPI_CONFIG(PIN_LCD_CS, NULL, NULL);
    io_cfg.pclk_hz = LCD_PCLK_HZ;
    // The PSRAM frame is bounced through internal DMA RAM, one 8.6 KB buffer per queued chunk. The
    // vendor default queues 10 (~115 KB held every frame); once the UI's small LVGL allocations
    // (internal RAM, SPIRAM_MALLOC_ALWAYSINTERNAL) leave no room, the malloc fails, the frame is lost
    // and the flush watchdog stalls the UI 0.5 s per frame (#8). Three in flight keep the bus busy.
    // (psram_dma_direct is no way out: at 80 MHz QSPI the DMA underflows reading PSRAM.)
    io_cfg.trans_queue_depth = 3;
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_HOST, &io_cfg, &io));

    st77916_vendor_config_t vendor = {
        .init_cmds = knob_lcd_init_cmds,
        .init_cmds_size = sizeof(knob_lcd_init_cmds) / sizeof(knob_lcd_init_cmds[0]),
        .flags = { .use_qspi_interface = 1 },
    };
    const esp_lcd_panel_dev_config_t panel_cfg = {
        .reset_gpio_num = PIN_LCD_RST,
        .rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB,
        .bits_per_pixel = 16,
        .vendor_config = &vendor,
    };
    esp_lcd_panel_handle_t panel = NULL;
    ESP_ERROR_CHECK(esp_lcd_new_panel_st77916(io, &panel_cfg, &panel));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_disp_on_off(panel, true));

    ESP_LOGI(TAG, "LVGL port");
    lvgl_port_cfg_t port_cfg = ESP_LVGL_PORT_INIT_CONFIG();
    port_cfg.task_priority = 4;
    port_cfg.task_stack = 8192;
    port_cfg.task_affinity = 1;
    ESP_ERROR_CHECK(lvgl_port_init(&port_cfg));

    const lvgl_port_display_cfg_t disp_cfg = {
        .io_handle = io,
        .panel_handle = panel,
        // Whole frame is rendered first, then pushed at once: no band-by-band tearing while swiping.
        .buffer_size = LCD_H_RES * LCD_V_RES,
        .double_buffer = true,
        .hres = LCD_H_RES,
        .vres = LCD_V_RES,
        .monochrome = false,
        .color_format = LV_COLOR_FORMAT_RGB565,
        .rotation = { .swap_xy = false, .mirror_x = DISPLAY_ROTATE_180, .mirror_y = DISPLAY_ROTATE_180 },
        .flags = { .buff_spiram = true, .swap_bytes = true, .full_refresh = true },
    };
    lv_display_t *disp = lvgl_port_add_disp(&disp_cfg);
    if (!disp) return ESP_FAIL;
    lv_display_add_event_cb(disp, rounder_cb, LV_EVENT_INVALIDATE_AREA, NULL);
    s_disp = disp;
    lv_display_add_event_cb(disp, flush_wait_cb, LV_EVENT_FLUSH_WAIT_START, NULL);
    lv_display_add_event_cb(disp, flush_wait_cb, LV_EVENT_FLUSH_WAIT_FINISH, NULL);
#if KP_PERF
    lv_display_add_event_cb(disp, perf_cb, LV_EVENT_RENDER_START, NULL);
    lv_display_add_event_cb(disp, perf_cb, LV_EVENT_RENDER_READY, NULL);
    lv_display_add_event_cb(disp, perf_cb, LV_EVENT_FLUSH_WAIT_START, NULL);
    lv_display_add_event_cb(disp, perf_cb, LV_EVENT_FLUSH_WAIT_FINISH, NULL);
#endif
    const esp_timer_create_args_t guard = {.callback = flush_guard_cb, .name = "flush_guard"};
    esp_timer_handle_t t;
    if (esp_timer_create(&guard, &t) == ESP_OK) esp_timer_start_periodic(t, 200 * 1000);

    // Backlight stays off until the first frame is on the panel (display_backlight_on), so the panel's
    // power-on GRAM contents are never shown.
    *out_disp = disp;
    return ESP_OK;
}
