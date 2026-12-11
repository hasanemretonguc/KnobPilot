#include <stdarg.h>
// Desktop renderer for the KnobPilot UI: builds firmware/main/ui.c against LVGL with ESP stubs and
// writes screenshots, so layouts can be checked without the knob.
//
//   knobsim <script>     script lines:  {json}         host message (ui_on_host_msg)
//                                       knob <d>       knob turn
//                                       link <0|1>     host alive or silent (game face "no link")
//                                       kbat <pct> <ext> knob battery (ext 1 = on the cable)
//                                       linkev <0|1>   link toast (0 lost, 1 Wi-Fi)
//                                       batempty       battery-empty card
//                                       wait <ms>      advance the clock
//                                       snapnow <f>    snap without the 800 ms settle
//                                       snap <file>    write <file>.ppm (screen + top layer)
//                                       style <n>      NVS style id before boot (first line only)
//                                       # comment
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "lvgl.h"
#include "cJSON.h"
#include "esp_system.h"
#include "nvs.h"
#include "hw.h"
#include "proto.h"
#include "ui.h"
#include "boot_anim.h"

static uint32_t s_ms;
static uint32_t tick_cb(void) { return s_ms; }

// ---- ESP stubs ----
int64_t esp_timer_get_time(void) { return (int64_t)s_ms * 1000; }
static int s_restart;
void esp_restart(void) { s_restart = 1; }
esp_reset_reason_t esp_reset_reason(void) { return ESP_RST_POWERON; }

static int s_bright = 80;
void display_set_brightness(int p) { s_bright = p < 0 ? 0 : p > 100 ? 100 : p; }
int display_get_brightness(void) { return s_bright; }
void display_backlight_on(void) {}
void display_set_backlight_cap(int p) { (void)p; }
void touch_lowpower(bool on) { (void)on; }
void haptic_play(haptic_t k) { (void)k; }
void haptic_effect(uint8_t e) { (void)e; }
int battery_mv(void) { return 4100; }
// Knob battery (#18): "kbat <pct> <ext>" script lines drive ui_knob_battery like the power task.
battery_state_t battery_state(void) { battery_state_t b = { .mv = 4720, .avg_mv = 0, .pct = -1, .ext = true }; return b; }
void proto_send(cJSON *m)   // knob -> host lines go to stderr ("tx {...}") so scripts can check taps
{
    char *j = cJSON_PrintUnformatted(m);
    if (j) { fprintf(stderr, "tx %s\n", j); cJSON_free(j); }
    cJSON_Delete(m);
}
void proto_sendf(const char *t, const char *f, ...)
{
    char b[512];
    va_list ap;
    va_start(ap, f);
    vsnprintf(b, sizeof(b), f, ap);
    va_end(ap);
    fprintf(stderr, "tx {\"t\":\"%s\",%s}\n", t, b);
}
static bool s_alive = true;
bool proto_host_alive(void) { return s_alive; }
bool proto_usb_alive(void) { return s_alive; }
void boot_anim_start(int which, void (*done)(void)) { (void)which; if (done) done(); }

// In-memory NVS: a few keys are enough.
static struct { char k[16]; uint8_t v[1024]; size_t n; } s_nvs[16];
static int nvs_find(const char *k, int create)
{
    for (int i = 0; i < 16; i++) if (s_nvs[i].k[0] && strcmp(s_nvs[i].k, k) == 0) return i;
    if (!create) return -1;
    for (int i = 0; i < 16; i++) if (!s_nvs[i].k[0]) { snprintf(s_nvs[i].k, 16, "%s", k); return i; }
    return -1;
}
esp_err_t nvs_open(const char *ns, nvs_open_mode_t m, nvs_handle_t *h) { (void)ns; (void)m; *h = 1; return ESP_OK; }
esp_err_t nvs_get_blob(nvs_handle_t h, const char *k, void *v, size_t *len)
{
    int i = nvs_find(k, 0);
    if (i < 0) return ESP_FAIL;
    if (*len < s_nvs[i].n) return ESP_FAIL;
    memcpy(v, s_nvs[i].v, s_nvs[i].n);
    *len = s_nvs[i].n;
    return ESP_OK;
}
esp_err_t nvs_set_blob(nvs_handle_t h, const char *k, const void *v, size_t len)
{
    int i = nvs_find(k, 1);
    if (i < 0 || len > sizeof(s_nvs[i].v)) return ESP_FAIL;
    memcpy(s_nvs[i].v, v, len);
    s_nvs[i].n = len;
    return ESP_OK;
}
esp_err_t nvs_get_u8(nvs_handle_t h, const char *k, uint8_t *v) { size_t n = 1; return nvs_get_blob(h, k, v, &n); }
esp_err_t nvs_set_u8(nvs_handle_t h, const char *k, uint8_t v) { return nvs_set_blob(h, k, &v, 1); }
esp_err_t nvs_commit(nvs_handle_t h) { return ESP_OK; }
void nvs_close(nvs_handle_t h) {}

// ---- runner ----
static void run(uint32_t ms)
{
    for (uint32_t t = 0; t < ms; t += 5) {
        s_ms += 5;
        lv_timer_handler();
    }
}

static void snap(const char *path)
{
    lv_refr_now(NULL);
    lv_draw_buf_t *scr = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_ARGB8888);
    lv_draw_buf_t *top = lv_snapshot_take(lv_layer_top(), LV_COLOR_FORMAT_ARGB8888);
    lv_draw_buf_t *sys = lv_snapshot_take(lv_layer_sys(), LV_COLOR_FORMAT_ARGB8888);
    FILE *f = fopen(path, "wb");
    if (!f || !scr) { fprintf(stderr, "snap failed %s\n", path); exit(1); }
    uint32_t w = scr->header.w, h = scr->header.h;
    fprintf(f, "P6\n%u %u\n255\n", w, h);
    for (uint32_t y = 0; y < h; y++) {
        for (uint32_t x = 0; x < w; x++) {
            const uint8_t *p = scr->data + y * scr->header.stride + x * 4;
            int r = p[2], g = p[1], b = p[0];
            lv_draw_buf_t *ly[2] = {top, sys};
            for (int k = 0; k < 2; k++) {
                if (!ly[k] || x >= ly[k]->header.w || y >= ly[k]->header.h) continue;
                const uint8_t *q = ly[k]->data + y * ly[k]->header.stride + x * 4;
                int a = q[3];
                r = (q[2] * a + r * (255 - a)) / 255;
                g = (q[1] * a + g * (255 - a)) / 255;
                b = (q[0] * a + b * (255 - a)) / 255;
            }
            uint8_t px[3] = {(uint8_t)r, (uint8_t)g, (uint8_t)b};
            fwrite(px, 1, 3, f);
        }
    }
    fclose(f);
    lv_draw_buf_destroy(scr);
    if (top) lv_draw_buf_destroy(top);
    if (sys) lv_draw_buf_destroy(sys);
}

static void flush_cb(lv_display_t *d, const lv_area_t *a, uint8_t *px) { (void)a; (void)px; lv_display_flush_ready(d); }

// Script finger ("drag" / "tap"): one touch point, read by LVGL like the real panel.
static int s_tx, s_ty;
static bool s_tdown;
static void touch_read_cb(lv_indev_t *in, lv_indev_data_t *d)
{
    (void)in;
    d->point.x = s_tx;
    d->point.y = s_ty;
    d->state = s_tdown ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
}

int main(int argc, char **argv)
{
    if (argc < 2) { fprintf(stderr, "usage: knobsim <script>\n"); return 2; }
    FILE *sc = fopen(argv[1], "r");
    if (!sc) { perror(argv[1]); return 2; }
    static char line[16384];
    long body = 0;
    // "style <n>" lines before anything else preset the NVS style before ui_init.
    while (fgets(line, sizeof(line), sc)) {
        if (strncmp(line, "style ", 6) == 0) { uint8_t v = (uint8_t)atoi(line + 6); nvs_set_u8(1, "style", v); body = ftell(sc); continue; }
        if (line[0] == '#' || line[0] == '\n') { body = ftell(sc); continue; }
        break;
    }
    fseek(sc, body, SEEK_SET);

    lv_init();
    lv_tick_set_cb(tick_cb);
    lv_display_t *disp = lv_display_create(360, 360);
    static uint16_t buf[360 * 60] __attribute__((aligned(64)));
    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, flush_cb);
    lv_indev_t *in = lv_indev_create();
    lv_indev_set_type(in, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(in, touch_read_cb);
    ui_init(disp);
    run(1500);

    while (fgets(line, sizeof(line), sc)) {
        line[strcspn(line, "\r\n")] = 0;
        if (!line[0] || line[0] == '#') continue;
        if (line[0] == '{') {
            cJSON *m = cJSON_Parse(line);
            if (!m) { fprintf(stderr, "bad json: %s\n", line); continue; }
            ui_on_host_msg(m);
            cJSON_Delete(m);
            run(60);
        } else if (strncmp(line, "knob ", 5) == 0) {
            ui_on_knob(atoi(line + 5));
            run(60);
        } else if (strncmp(line, "kbat ", 5) == 0) {   // knob battery: kbat <pct> <ext 0|1>
            int p = -1, e = 1;
            sscanf(line + 5, "%d %d", &p, &e);
            ui_knob_battery(p, e != 0);
        } else if (strncmp(line, "linkev ", 7) == 0) {   // link toast: linkev 0 lost / 1 wifi
            ui_link_event(atoi(line + 7) ? UI_LINK_WIFI : UI_LINK_LOST);
        } else if (strcmp(line, "batempty") == 0) {
            ui_battery_empty();
        } else if (strncmp(line, "link ", 5) == 0) {   // host alive (1) or silent (0)
            s_alive = atoi(line + 5) != 0;
        } else if (strncmp(line, "hold ", 5) == 0) {   // finger held still: hold x y ms (long press)
            int x, y, ms;
            sscanf(line + 5, "%d %d %d", &x, &y, &ms);
            s_tx = x; s_ty = y; s_tdown = true;
            run(ms);
            s_tdown = false;
            run(400);
        } else if (strncmp(line, "drag ", 5) == 0 || strncmp(line, "tap ", 4) == 0) {   // finger: drag x1 y1 x2 y2 / tap x y
            int x1, y1, x2, y2;
            if (line[0] == 't') { sscanf(line + 4, "%d %d", &x1, &y1); x2 = x1; y2 = y1; }
            else sscanf(line + 5, "%d %d %d %d", &x1, &y1, &x2, &y2);
            s_tx = x1; s_ty = y1; s_tdown = true;
            run(60);
            for (int k = 1; k <= 8; k++) { s_tx = x1 + (x2 - x1) * k / 8; s_ty = y1 + (y2 - y1) * k / 8; run(20); }
            s_tdown = false;
            run(400);
        } else if (strncmp(line, "wait ", 5) == 0) {
            run((uint32_t)atoi(line + 5));
        } else if (strncmp(line, "snap ", 5) == 0) {
            run(800);
            snap(line + 5);
        } else if (strncmp(line, "snapnow ", 8) == 0) {   // no settle time (volume being turned)
            run(30);
            snap(line + 8);
        }
        if (s_restart) { fprintf(stderr, "esp_restart() requested\n"); s_restart = 0; }
    }
    return 0;
}
