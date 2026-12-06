// Boot animations: 0 cyberpunk glitch, 1 witcher medallion, 2 d20 roll, 3 car-dashboard greeting.
// Built from plain LVGL objects (no canvas/layers), driven by one 33 ms timer; preview: tools/boot-preview.
// All content lives inside the 360x360 round panel; text is short ASCII/Latin-1 with fixed widths.
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "esp_random.h"
#include "boot_anim.h"

LV_FONT_DECLARE(kp_font_14);
LV_FONT_DECLARE(kp_font_20);
LV_FONT_DECLARE(kp_font_28);

#define PI_F 3.14159265f
#define TAU_F 6.28318531f

static lv_obj_t *s_root;
static lv_timer_t *s_timer;
static uint32_t s_t0;
static float s_dur;
static void (*s_frame)(float t);
static void (*s_done)(void);

// ---------- helpers ----------
static float cl(float x) { return x < 0 ? 0 : x > 1 ? 1 : x; }
static float seg(float t, float a, float b) { return cl((t - a) / (b - a)); }
static float eo(float x) { float q = 1 - x; return 1 - q * q * q; }
static float eio(float x) { return x < .5f ? 2 * x * x : 1 - powf(-2 * x + 2, 2) / 2; }
static float eb(float x) { float q = x - 1; return 1 + 2.70158f * q * q * q + 1.70158f * q * q; }
static lv_opa_t opa(float a) { return (lv_opa_t)(cl(a) * 255.f); }

static lv_obj_t *mk_box(int x, int y, int w, int h, uint32_t col, int radius)
{
    lv_obj_t *o = lv_obj_create(s_root);
    lv_obj_remove_style_all(o);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_size(o, w, h);
    lv_obj_set_style_bg_color(o, lv_color_hex(col), 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(o, radius, 0);
    return o;
}

static lv_obj_t *mk_dot(int cx, int cy, int d, uint32_t col) { return mk_box(cx - d / 2, cy - d / 2, d, d, col, LV_RADIUS_CIRCLE); }

static void ring_style(lv_obj_t *o, uint32_t col, int w)   // outline-only circle
{
    lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_color(o, lv_color_hex(col), 0);
    lv_obj_set_style_border_width(o, w, 0);
    lv_obj_set_style_border_opa(o, LV_OPA_COVER, 0);
}

static lv_obj_t *mk_lbl(const lv_font_t *f, uint32_t col, int cx, int y, int w, int spacing, const char *txt)
{
    lv_obj_t *l = lv_label_create(s_root);
    lv_obj_remove_flag(l, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_text_font(l, f, 0);
    lv_obj_set_style_text_color(l, lv_color_hex(col), 0);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_letter_space(l, spacing, 0);
    lv_label_set_long_mode(l, LV_LABEL_LONG_CLIP);
    lv_obj_set_width(l, w);
    lv_obj_set_pos(l, cx - w / 2, y);
    lv_label_set_text(l, txt);
    lv_obj_set_style_text_opa(l, LV_OPA_TRANSP, 0);
    return l;
}

static lv_obj_t *mk_line(uint32_t col, int w, lv_point_precise_t *pts, int n)
{
    lv_obj_t *o = lv_line_create(s_root);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_pos(o, 0, 0);
    lv_obj_set_style_line_color(o, lv_color_hex(col), 0);
    lv_obj_set_style_line_width(o, w, 0);
    lv_obj_set_style_line_rounded(o, true, 0);
    lv_line_set_points(o, pts, n);
    return o;
}

static void set_line(lv_obj_t *o, lv_point_precise_t *pts, int n, float x0, float y0, float x1, float y1)
{
    pts[0].x = (float)x0; pts[0].y = (float)y0;
    pts[1].x = (float)x1; pts[1].y = (float)y1;
    lv_line_set_points(o, pts, n);
}

static lv_obj_t *mk_arc(int cx, int cy, int d, int w, uint32_t col, int a0, int a1)
{
    lv_obj_t *a = lv_arc_create(s_root);
    lv_obj_remove_style(a, NULL, LV_PART_KNOB);
    lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(a, d, d);
    lv_obj_set_pos(a, cx - d / 2, cy - d / 2);
    lv_arc_set_bg_angles(a, a0, a1);
    lv_obj_set_style_arc_width(a, w, LV_PART_MAIN);
    lv_obj_set_style_arc_color(a, lv_color_hex(col), LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(a, true, LV_PART_MAIN);
    lv_obj_set_style_arc_width(a, w, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(a, true, LV_PART_INDICATOR);
    lv_obj_set_style_arc_opa(a, LV_OPA_TRANSP, LV_PART_INDICATOR);
    return a;
}

static float frac(float x) { return x - floorf(x); }

// ---------- 0: cyberpunk glitch ----------
#define CY_GLITCH 4
static lv_obj_t *cy_mg, *cy_cy, *cy_wh, *cy_bar, *cy_fill, *cy_pct, *cy_sweep, *cy_gl[CY_GLITCH];

static void cyber_build(void)
{
    lv_obj_set_style_bg_color(s_root, lv_color_hex(0x07060D), 0);
    for (int i = 0; i <= 360; i += 30) {   // neon grid
        lv_obj_t *v = mk_box(i, 0, 1, 360, 0x00F0FF, 0), *h = mk_box(0, i, 360, 1, 0x00F0FF, 0);
        lv_obj_set_style_bg_opa(v, 30, 0);
        lv_obj_set_style_bg_opa(h, 30, 0);
    }
    cy_mg = mk_lbl(&kp_font_28, 0xFF2A6D, 180, 142, 320, 2, "KNOBPILOT");
    cy_cy = mk_lbl(&kp_font_28, 0x00F0FF, 180, 142, 320, 2, "KNOBPILOT");
    cy_wh = mk_lbl(&kp_font_28, 0xFFFFFF, 180, 142, 320, 2, "KNOBPILOT");
    for (int i = 0; i < CY_GLITCH; i++) {
        cy_gl[i] = mk_box(0, 0, 60, 4, 0x00F0FF, 0);
        lv_obj_set_style_bg_opa(cy_gl[i], 130, 0);
        lv_obj_add_flag(cy_gl[i], LV_OBJ_FLAG_HIDDEN);
    }
    cy_bar = mk_box(90, 225, 180, 16, 0x07060D, 0);
    lv_obj_set_style_border_color(cy_bar, lv_color_hex(0xFCEE0A), 0);
    lv_obj_set_style_border_width(cy_bar, 3, 0);
    lv_obj_set_style_opa(cy_bar, LV_OPA_TRANSP, 0);
    cy_fill = mk_box(93, 228, 1, 10, 0xFCEE0A, 0);
    lv_obj_set_style_opa(cy_fill, LV_OPA_TRANSP, 0);
    cy_pct = mk_lbl(&kp_font_14, 0xFCEE0A, 180, 252, 200, 2, "");
    cy_sweep = mk_box(0, -30, 360, 24, 0x00F0FF, 0);
    lv_obj_set_style_bg_opa(cy_sweep, 26, 0);
}

static void cyber_frame(float t)
{
    int seed = (int)(t * 24);
#define RND(n) frac(sinf(seed * 91.7f + (n) * 17.3f) * 43758.5f)
    bool gl = (t > .3f && t < 1.4f) || (t > 2.9f && t < 3.1f);
    float sh = gl ? (RND(1) - .5f) * 22 : 0, a = seg(t, .3f, 1.2f);
    lv_obj_set_x(cy_mg, 20 + (int)(sh - 3));
    lv_obj_set_x(cy_cy, 20 + (int)(-sh + 3));
    lv_obj_set_style_text_opa(cy_mg, opa(a), 0);
    lv_obj_set_style_text_opa(cy_cy, opa(a), 0);
    lv_obj_set_style_text_opa(cy_wh, opa(a), 0);
    for (int i = 0; i < CY_GLITCH; i++) {
        if (!gl) { lv_obj_add_flag(cy_gl[i], LV_OBJ_FLAG_HIDDEN); continue; }
        lv_obj_remove_flag(cy_gl[i], LV_OBJ_FLAG_HIDDEN);
        lv_obj_set_pos(cy_gl[i], (int)(RND(i) * 200), 100 + (int)(RND(i + 5) * 120));
        lv_obj_set_size(cy_gl[i], 60 + (int)(RND(i + 9) * 120), 3 + (int)(RND(i + 3) * 8));
    }
    float p = eio(seg(t, 1.3f, 3));
    lv_obj_set_style_opa(cy_bar, opa(seg(t, 1.2f, 1.5f)), 0);
    lv_obj_set_style_opa(cy_fill, opa(seg(t, 1.2f, 1.5f)), 0);
    lv_obj_set_width(cy_fill, 1 + (int)(174 * p));
    char b[32];
    snprintf(b, sizeof(b), "SYSTEM BOOT %d%%", (int)(p * 100));
    lv_label_set_text(cy_pct, b);
    lv_obj_set_style_text_opa(cy_pct, opa(seg(t, 1.2f, 1.5f)), 0);
    lv_obj_set_y(cy_sweep, (int)(frac(t * .9f) * 400) - 20);
}

// ---------- 1: witcher medallion ----------
#define WI_EMBERS 20
static lv_obj_t *wi_chain, *wi_med, *wi_eye[2], *wi_ember[WI_EMBERS], *wi_txt;
static lv_point_precise_t wi_chain_pts[2], wi_wolf_pts[11];

static void witcher_build(void)
{
    lv_obj_set_style_bg_color(s_root, lv_color_hex(0x0A0C0F), 0);
    wi_chain = mk_line(0x777777, 3, wi_chain_pts, 2);
    wi_med = mk_box(0, 0, 200, 200, 0, 0);                 // container: children are relative to its centre
    lv_obj_set_style_bg_opa(wi_med, LV_OPA_TRANSP, 0);
    lv_obj_t *old = s_root;
    s_root = wi_med;
    lv_obj_t *disc = mk_box(28, 28, 144, 144, 0x232323, LV_RADIUS_CIRCLE);
    lv_obj_set_style_border_color(disc, lv_color_hex(0xC9B27C), 0);
    lv_obj_set_style_border_width(disc, 7, 0);
    lv_obj_t *in = mk_box(40, 40, 120, 120, 0, LV_RADIUS_CIRCLE);
    ring_style(in, 0xC9B27C, 3);
    static const int8_t wolf[11][2] = {{0, 50}, {-38, 12}, {-44, -34}, {-24, -18}, {-18, -44}, {0, -24},
                                       {18, -44}, {24, -18}, {44, -34}, {38, 12}, {0, 50}};
    for (int i = 0; i < 11; i++) { wi_wolf_pts[i].x = 100 + wolf[i][0]; wi_wolf_pts[i].y = 100 + wolf[i][1]; }
    mk_line(0xC9B27C, 5, wi_wolf_pts, 11);
    wi_eye[0] = mk_dot(86, 94, 9, 0xFF7A2B);
    wi_eye[1] = mk_dot(114, 94, 9, 0xFF7A2B);
    s_root = old;
    for (int i = 0; i < WI_EMBERS; i++) {
        wi_ember[i] = mk_dot(180, 170, 4, i % 2 ? 0xFF7A2B : 0xFFC15A);
        lv_obj_set_style_bg_opa(wi_ember[i], LV_OPA_TRANSP, 0);
    }
    wi_txt = mk_lbl(&kp_font_20, 0xC9B27C, 180, 290, 260, 6, "KNOBPILOT");
}

static void witcher_frame(float t)
{
    float sw = sinf(t * 3) * 8 * (1 - seg(t, 1.2f, 2));
    float vib = seg(t, 1.6f, 3.4f) * (1 - seg(t, 3.4f, 3.9f));
    float sx = sw + sinf(t * 90) * 3 * vib, sy = cosf(t * 80) * 3 * vib;
    float y = 170 + sy + (1 - eb(seg(t, .1f, .9f))) * -260;
    lv_obj_set_pos(wi_med, (int)(180 + sx - 100), (int)(y - 100));
    set_line(wi_chain, wi_chain_pts, 2, 180, 0, 180 + sx, y - 72);
    float eg = seg(t, 1.6f, 2.2f);
    for (int i = 0; i < 2; i++) lv_obj_set_style_bg_opa(wi_eye[i], opa(.3f + .7f * eg), 0);
    float ig = seg(t, 2.4f, 3.2f);
    for (int i = 0; i < WI_EMBERS; i++) {
        float ph = frac(t * 1.5f + i * .137f), a = (float)i / WI_EMBERS * TAU_F, r = 95 + ph * 30;
        int d = (int)(2 * (5 * (1 - ph) + 1));
        lv_obj_set_size(wi_ember[i], d, d);
        lv_obj_set_pos(wi_ember[i], (int)(180 + cosf(a) * r) - d / 2, (int)(170 + sinf(a) * r - ph * 40) - d / 2);
        lv_obj_set_style_bg_opa(wi_ember[i], opa((1 - ph) * ig), 0);
    }
    lv_obj_set_style_text_opa(wi_txt, opa(seg(t, 3, 3.6f)), 0);
}

// ---------- 2: d20 roll ----------
#define D20_RAYS 12
static lv_obj_t *d_disc, *d_hex, *d_in, *d_spoke[6], *d_ray[D20_RAYS], *d_num, *d_crit, *d_name;
static lv_point_precise_t d_hex_pts[7], d_in_pts[7], d_spoke_pts[6][2], d_ray_pts[D20_RAYS][2];
static int d_last_num = -1;

static void d20_build(void)
{
    lv_obj_set_style_bg_color(s_root, lv_color_hex(0x120D16), 0);
    d_disc = mk_dot(180, 170, 152, 0x3A2766);
    d_hex = mk_line(0xC9B6E4, 5, d_hex_pts, 7);
    d_in = mk_line(0xC9B6E4, 3, d_in_pts, 7);
    for (int i = 0; i < 6; i++) d_spoke[i] = mk_line(0xC9B6E4, 3, d_spoke_pts[i], 2);
    for (int i = 0; i < D20_RAYS; i++) { d_ray[i] = mk_line(0xF2D36B, 4, d_ray_pts[i], 2); lv_obj_add_flag(d_ray[i], LV_OBJ_FLAG_HIDDEN); }
    d_num = mk_lbl(&lv_font_montserrat_48, 0xFFFFFF, 180, 142, 120, 0, "1");
    d_crit = mk_lbl(&kp_font_20, 0xF2D36B, 180, 288, 260, 1, "Critical Success!");
    d_name = mk_lbl(&kp_font_14, 0x8C8A93, 180, 316, 160, 4, "KnobPilot");
    d_last_num = -1;
}

static void d20_frame(float t)
{
    float roll = seg(t, .2f, 2.2f), rot = (1 - eo(roll)) * 8 * PI_F;
    float bounce = (t > 1.1f && t < 1.7f) ? -sinf(seg(t, 1.1f, 1.7f) * PI_F) * 40 : 0;
    float cy = t < 1.1f ? -60 + 230 * eio(seg(t, .1f, 1.1f)) : 170 + bounce;
    float glow = seg(t, 2.3f, 2.8f);
    uint32_t col = glow > 0 ? 0xF2D36B : 0xC9B6E4;
    lv_obj_set_y(d_disc, (int)cy - 76);
    for (int i = 0; i < 7; i++) {
        float a = PI_F / 6 + rot + i * PI_F / 3;
        d_hex_pts[i].x = (float)(180 + cosf(a) * 88); d_hex_pts[i].y = (float)(cy + sinf(a) * 88);
        d_in_pts[i].x = (float)(180 + cosf(a) * 46);  d_in_pts[i].y = (float)(cy + sinf(a) * 46);
    }
    lv_line_set_points(d_hex, d_hex_pts, 7);
    lv_line_set_points(d_in, d_in_pts, 7);
    lv_obj_set_style_line_color(d_hex, lv_color_hex(col), 0);
    lv_obj_set_style_line_color(d_in, lv_color_hex(col), 0);
    for (int i = 0; i < 6; i++) {
        float a = PI_F / 6 + rot + i * PI_F / 3;
        set_line(d_spoke[i], d_spoke_pts[i], 2, 180 + cosf(a) * 46, cy + sinf(a) * 46, 180 + cosf(a) * 88, cy + sinf(a) * 88);
        lv_obj_set_style_line_color(d_spoke[i], lv_color_hex(col), 0);
    }
    int n = roll < 1 ? ((int)(t * 30) % 20) + 1 : 20;
    if (n != d_last_num) { char b[8]; snprintf(b, sizeof(b), "%d", n); lv_label_set_text(d_num, b); d_last_num = n; }
    lv_obj_set_y(d_num, (int)cy - 28);
    lv_obj_set_style_text_opa(d_num, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(d_num, lv_color_hex(glow > 0 ? 0xF2D36B : 0xFFFFFF), 0);
    float p = seg(t, 2.3f, 3.2f);
    for (int i = 0; i < D20_RAYS; i++) {
        if (glow <= 0) break;
        float a = i * PI_F / 6, r = 95 + eo(p) * 35;
        lv_obj_remove_flag(d_ray[i], LV_OBJ_FLAG_HIDDEN);
        set_line(d_ray[i], d_ray_pts[i], 2, 180 + cosf(a) * r, 170 + sinf(a) * r, 180 + cosf(a) * (r + 16), 170 + sinf(a) * (r + 16));
        lv_obj_set_style_line_opa(d_ray[i], opa(1 - p), 0);
    }
    lv_obj_set_style_text_opa(d_crit, opa(seg(t, 2.7f, 3.2f)), 0);
    lv_obj_set_style_text_opa(d_name, opa(seg(t, 3.1f, 3.6f)), 0);
}

// ---------- 3: car dashboard greeting ----------
#define DB_TICKS 41
#define DB_CX 180
#define DB_CY 185
static lv_obj_t *db_tick[DB_TICKS], *db_num[9], *db_arc, *db_needle, *db_blade[3], *db_icon[5], *db_hi[2], *db_hello, *db_name;
static lv_point_precise_t db_tick_pts[DB_TICKS][2], db_needle_pts[2];
static int8_t db_tick_state[DB_TICKS];

static void dash_build(void)
{
    static const uint32_t icon_col[5] = {0xF0545C, 0xF2B35A, 0xF2B35A, 0x3FCF7F, 0x3FCF7F};
    lv_obj_set_style_bg_color(s_root, lv_color_hex(0x08090C), 0);
    for (int i = 0; i < DB_TICKS; i++) {
        float a = (135 + 270.f * i / 40) * PI_F / 180, len = (i % 5 == 0) ? 18 : 9;
        db_tick[i] = mk_line(0x2A2D36, i % 5 == 0 ? 4 : 2, db_tick_pts[i], 2);
        set_line(db_tick[i], db_tick_pts[i], 2, DB_CX + cosf(a) * 140, DB_CY + sinf(a) * 140,
                 DB_CX + cosf(a) * (140 - len), DB_CY + sinf(a) * (140 - len));
        db_tick_state[i] = -1;
        if (i % 5 == 0) {
            char b[4];
            snprintf(b, sizeof(b), "%d", i / 5);
            db_num[i / 5] = mk_lbl(&kp_font_14, 0x8C8A93, (int)(DB_CX + cosf(a) * 106), (int)(DB_CY + sinf(a) * 106) - 9, 24, 0, b);
        }
    }
    db_arc = mk_arc(DB_CX, DB_CY, 300, 4, 0x2A2D36, 135, 45);
    lv_arc_set_range(db_arc, 0, 1000);
    lv_arc_set_value(db_arc, 0);
    lv_obj_set_style_arc_opa(db_arc, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_arc_opa(db_arc, 150, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(db_arc, lv_color_hex(0x6AA8FF), LV_PART_INDICATOR);
    db_needle = mk_line(0xF0545C, 4, db_needle_pts, 2);
    lv_obj_t *hub = mk_dot(DB_CX, DB_CY, 88, 0x14151A);
    lv_obj_set_style_border_color(hub, lv_color_hex(0x3A3D48), 0);
    lv_obj_set_style_border_width(hub, 3, 0);
    for (int i = 0; i < 3; i++) db_blade[i] = mk_arc(DB_CX, DB_CY, 60, 7, i == 0 ? 0xF0545C : 0x6AA8FF, 0, 81);
    lv_obj_t *cap = mk_dot(DB_CX, DB_CY, 24, 0x1A1B21);
    lv_obj_set_style_border_color(cap, lv_color_hex(0x5A5F70), 0);
    lv_obj_set_style_border_width(cap, 2, 0);
    for (int i = 0; i < 5; i++) { db_icon[i] = mk_dot(130 + i * 25, 300, 12, icon_col[i]); lv_obj_set_style_bg_opa(db_icon[i], LV_OPA_TRANSP, 0); }
    db_hello = mk_lbl(&kp_font_20, 0xF2F1EE, 180, 238, 130, 1, "Hoş geldin");
    db_name = mk_lbl(&kp_font_14, 0x8C8A93, 180, 268, 130, 3, "KnobPilot");
    for (int i = 0; i < 2; i++) {
        db_hi[i] = mk_box(i ? 198 : 118, 325, 44, 10, 0xEAF4FF, LV_RADIUS_CIRCLE);
        lv_obj_set_style_bg_opa(db_hi[i], LV_OPA_TRANSP, 0);
    }
}

static void dash_frame(float t)
{
    float sweep = t < .2f ? 0 : t < 1.1f ? eio(seg(t, .2f, 1.1f)) : t < 1.9f ? 1 - eio(seg(t, 1.1f, 1.9f)) * .93f : .07f;
    float on = seg(t, 0, .3f);
    for (int i = 0; i < DB_TICKS; i++) {
        int st = (i / 40.f <= sweep + .001f) ? (i / 40.f > .8f ? 2 : 1) : 0;
        if (st == db_tick_state[i]) continue;
        db_tick_state[i] = st;
        lv_obj_set_style_line_color(db_tick[i], lv_color_hex(st == 2 ? 0xF0545C : st == 1 ? 0x6AA8FF : 0x2A2D36), 0);
    }
    for (int i = 0; i < DB_TICKS; i++) lv_obj_set_style_line_opa(db_tick[i], opa(on), 0);
    for (int i = 0; i < 9; i++) lv_obj_set_style_text_opa(db_num[i], opa(on * .7f), 0);
    lv_arc_set_value(db_arc, (int)(sweep * 1000));
    float na = (135 + 270 * sweep) * PI_F / 180;
    set_line(db_needle, db_needle_pts, 2, DB_CX + cosf(na) * 14, DB_CY + sinf(na) * 14, DB_CX + cosf(na) * 114, DB_CY + sinf(na) * 114);
    float spin = t < 1.9f ? 7 * t : 13.3f + 2.2f * (t - 1.9f);
    for (int i = 0; i < 3; i++) lv_arc_set_rotation(db_blade[i], ((int)(spin * 57.3f) + i * 120) % 360);
    for (int i = 0; i < 5; i++) {
        float p = seg(t, .4f + i * .18f, .6f + i * .18f), fl = (p > 0 && t < 2.4f) ? fabsf(sinf(t * 10 + i)) * .6f + .4f : (t >= 2.4f ? .18f : 0);
        lv_obj_set_style_bg_opa(db_icon[i], opa(fl), 0);
    }
    float w = seg(t, 2.2f, 2.8f), hl = seg(t, 3, 3.5f);
    lv_obj_set_style_text_opa(db_hello, opa(w), 0);
    lv_obj_set_style_text_opa(db_name, opa(seg(t, 2.8f, 3.4f)), 0);
    for (int i = 0; i < 2; i++) lv_obj_set_style_bg_opa(db_hi[i], opa(hl * .8f), 0);
}

// ---------- driver ----------
static void finish(void)
{
    if (s_timer) { lv_timer_delete(s_timer); s_timer = NULL; }
    if (s_root) { lv_obj_delete(s_root); s_root = NULL; }
    void (*d)(void) = s_done;
    s_done = NULL;
    s_frame = NULL;
    if (d) d();
}

static void timer_cb(lv_timer_t *tm)
{
    float t = lv_tick_elaps(s_t0) / 1000.f;
    if (t > s_dur + .2f) { finish(); return; }
    s_frame(t > s_dur ? s_dur : t);
}

static void skip_cb(lv_event_t *e) { finish(); }

void boot_anim_start(int which, void (*done)(void))
{
    if (s_root) return;
    if (which < 0 || which >= BOOT_ANIM_COUNT) which = (int)(esp_random() % BOOT_ANIM_COUNT);
    s_root = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s_root);
    lv_obj_set_size(s_root, 360, 360);
    lv_obj_set_pos(s_root, 0, 0);
    lv_obj_set_style_bg_opa(s_root, LV_OPA_COVER, 0);
    lv_obj_remove_flag(s_root, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(s_root, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s_root, skip_cb, LV_EVENT_CLICKED, NULL);
    s_done = done;
    switch (which) {
    case 0: cyber_build();   s_frame = cyber_frame;   s_dur = 3.8f; break;
    case 1: witcher_build(); s_frame = witcher_frame; s_dur = 4.0f; break;
    case 2: d20_build();     s_frame = d20_frame;     s_dur = 4.0f; break;
    default: dash_build();   s_frame = dash_frame;    s_dur = 4.2f; break;
    }
    s_t0 = lv_tick_get();
    s_frame(0);
    s_timer = lv_timer_create(timer_cb, 33, NULL);
}
