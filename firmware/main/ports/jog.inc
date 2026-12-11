// ---------- port: Jog Dial (from KnobOS) ----------
// Included from pages.inc when CONFIG_KP_PORT_JOG is set. The knob as a scroll / zoom / scrub wheel for the
// computer: every turn sends {"t":"jog","mode":"scroll_v","d":3,"x":4} and the host daemon injects the input
// (host/knobpilot/ports/jog.py), so it only works while the daemon runs.
//   knob = act in the current mode    tap = next mode    long press = mode list (knob browses, tap selects)
// Scroll modes accelerate with turn speed (x = 1/2/4/7/12). The mode lives in NVS ("knobpilot"/"jog_mode").
// One generic layout for every style: a tick ring that turns with the knob, the mode symbol and name.
#define JOG_TICKS 60

enum { JM_SCROLL_V, JM_SCROLL_H, JM_ZOOM, JM_FRAMES, JM_VOLUME, JM_COUNT };
static const struct {
    const char *wire, *name, *icon;
    bool accel;   // speed multiplier on fast turns
} JOG_MODES[JM_COUNT] = {
    [JM_SCROLL_V] = {"scroll_v", "Scroll", LV_SYMBOL_UP " " LV_SYMBOL_DOWN, true},
    [JM_SCROLL_H] = {"scroll_h", "Scroll H", LV_SYMBOL_LEFT " " LV_SYMBOL_RIGHT, true},
    [JM_ZOOM] = {"zoom", "Zoom", "- +", false},
    [JM_FRAMES] = {"frames", "Frames", LV_SYMBOL_PREV " " LV_SYMBOL_NEXT, false},
    [JM_VOLUME] = {"volume", "Volume", LV_SYMBOL_VOLUME_MAX, false},
};

static int s_jog_mode, s_jog_pick, s_jog_pos, s_jog_rate;
static bool s_jog_list;
static int64_t s_jog_last_us;
static lv_obj_t *s_jog_ticks, *s_jog_icon, *s_jog_name, *s_jog_hint, *s_jog_menu, *s_jog_row[JM_COUNT];

static void jog_load(void)
{
    nvs_handle_t h;
    uint8_t m = 0;
    if (nvs_open("knobpilot", NVS_READONLY, &h) == ESP_OK) {
        nvs_get_u8(h, "jog_mode", &m);
        nvs_close(h);
    }
    s_jog_mode = m < JM_COUNT ? m : 0;
}

static void jog_save(void)
{
    nvs_handle_t h;
    if (nvs_open("knobpilot", NVS_READWRITE, &h) == ESP_OK) {
        nvs_set_u8(h, "jog_mode", (uint8_t)s_jog_mode);
        nvs_commit(h);
        nvs_close(h);
    }
}

static void jog_render(void)
{
    if (!s_jog_hint) return;
    lv_label_set_text(s_jog_icon, JOG_MODES[s_jog_mode].icon);
    lv_label_set_text(s_jog_name, JOG_MODES[s_jog_mode].name);
    lv_label_set_text(s_jog_hint, proto_host_alive() ? "Tap next  ·  Hold list" : "Host not connected");
    for (int i = 0; i < JM_COUNT; i++) {
        bool pick = i == s_jog_pick, cur = i == s_jog_mode;
        lv_obj_set_style_bg_opa(s_jog_row[i], pick ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
        lv_obj_set_style_bg_color(s_jog_row[i], C_SURF2, 0);
        lv_obj_set_style_text_color(lv_obj_get_child(s_jog_row[i], 0), pick ? C_TEXT : cur ? C_ACCENT : C_DIM, 0);
    }
}

static void jog_set_mode(int m)
{
    s_jog_mode = m;
    jog_save();
    jog_render();
}

static void jog_list_show(bool on)
{
    s_jog_list = on;
    s_jog_pick = s_jog_mode;
    if (on) lv_obj_remove_flag(s_jog_menu, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(s_jog_menu, LV_OBJ_FLAG_HIDDEN);
    jog_render();
}

static void jog_ticks_draw_cb(lv_event_t *e)
{
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t a;
    lv_obj_get_coords(lv_event_get_target_obj(e), &a);
    float cx = (a.x1 + a.x2) / 2.0f, cy = (a.y1 + a.y2) / 2.0f;
    const float step = 360.0f / JOG_TICKS, r_out = 176.0f;
    float off = (((s_jog_pos % JOG_TICKS) + JOG_TICKS) % JOG_TICKS) * step;
    lv_draw_line_dsc_t d;
    lv_draw_line_dsc_init(&d);
    d.round_start = d.round_end = 0;
    for (int i = 0; i < JOG_TICKS; i++) {
        float deg = fmodf(i * step + off, 360.0f);
        bool top = deg < 0.5f || deg > 359.5f, major = i % 5 == 0;   // the tick at the top is the pointer
        float r_in = top ? 146.0f : major ? 156.0f : 164.0f, ang = (deg - 90.0f) * (float)M_PI / 180.0f;
        d.color = top ? C_ACCENT : major ? C_DIM : C_TRACK;
        d.width = top ? 5 : major ? 4 : 3;
        float c = cosf(ang), s = sinf(ang);
        d.p1.x = cx + c * r_in;
        d.p1.y = cy + s * r_in;
        d.p2.x = cx + c * r_out;
        d.p2.y = cy + s * r_out;
        lv_draw_line(layer, &d);
    }
}

static void jog_tap_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    jog_set_mode((s_jog_mode + 1) % JM_COUNT);
}

static void jog_hold_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    lv_indev_wait_release(lv_indev_active());   // the release must not click what appears under the finger
    jog_list_show(true);
}

static void jog_menu_cb(lv_event_t *e)   // a row picks itself, the empty part takes the highlighted one
{
    haptic_play(HAPTIC_CLICK);
    intptr_t i = (intptr_t)lv_event_get_user_data(e);
    int m = i >= 0 ? (int)i : s_jog_pick;
    jog_list_show(false);
    jog_set_mode(m);
}

static void jog_timer_cb(lv_timer_t *t)
{
    if (s_page == PG_JOG) jog_render();   // the host link comes and goes
}

static void pg_jog_build(lv_obj_t *page)
{
    jog_load();
    lv_obj_t *pad = lv_button_create(page);   // a button: a long press here is the mode list, not the main menu
    lv_obj_remove_style_all(pad);
    lv_obj_set_size(pad, LV_PCT(100), LV_PCT(100));
    lv_obj_remove_flag(pad, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(pad, jog_tap_cb, LV_EVENT_SHORT_CLICKED, NULL);
    lv_obj_add_event_cb(pad, jog_hold_cb, LV_EVENT_LONG_PRESSED, NULL);
    s_jog_ticks = plain(pad, LCD_H_RES, LCD_V_RES);
    lv_obj_add_event_cb(s_jog_ticks, jog_ticks_draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    s_jog_icon = label(page, &kp_font_28, C_ACCENT, "");
    s_jog_name = label(page, &kp_font_28, C_TEXT, "");
    s_jog_hint = label(page, row_f2(), C_DIM, "");
    lv_obj_t *l[3] = {s_jog_icon, s_jog_name, s_jog_hint};
    int y[3] = {-44, 6, 50};
    for (int i = 0; i < 3; i++) {
        lv_label_set_long_mode(l[i], LV_LABEL_LONG_DOT);
        lv_obj_set_width(l[i], 220);
        lv_obj_set_style_text_align(l[i], LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_align(l[i], LV_ALIGN_CENTER, 0, y[i]);
    }
    // mode list over the page
    s_jog_menu = plain(page, LCD_H_RES, LCD_V_RES);
    lv_obj_set_style_bg_color(s_jog_menu, C_BG, 0);
    lv_obj_set_style_bg_opa(s_jog_menu, LV_OPA_COVER, 0);
    lv_obj_add_flag(s_jog_menu, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s_jog_menu, jog_menu_cb, LV_EVENT_CLICKED, (void *)(intptr_t)-1);
    for (int i = 0; i < JM_COUNT; i++) {
        lv_obj_t *r = plain(s_jog_menu, 220, 40);
        lv_obj_set_style_radius(r, 12, 0);
        lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_align(r, LV_ALIGN_CENTER, 0, (i - 2) * 46);
        lv_obj_t *t = label(r, &kp_font_20, C_DIM, JOG_MODES[i].name);
        lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
        lv_obj_set_width(t, 196);
        lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_center(t);
        lv_obj_add_event_cb(r, jog_menu_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        s_jog_row[i] = r;
    }
    lv_obj_add_flag(s_jog_menu, LV_OBJ_FLAG_HIDDEN);
    s_jog_pick = s_jog_mode;
    lv_timer_create(jog_timer_cb, 1000, NULL);
    jog_render();
}

static void pg_jog_enter(void) { jog_render(); }
static void pg_jog_leave(void)
{
    if (s_jog_list) jog_list_show(false);
}

// Turn speed -> multiplier: slow turns stay 1 notch = 1 step, fast ones get bigger.
static int jog_accel(int n)
{
    int64_t now = esp_timer_get_time();
    int64_t dt = (now - s_jog_last_us) / 1000;
    s_jog_last_us = now;
    if (dt > 250) s_jog_rate = 0;
    int rate = dt > 0 ? (int)(n * 1000 / dt) : 200;
    s_jog_rate = (s_jog_rate + rate) / 2;
    return s_jog_rate < 14 ? 1 : s_jog_rate < 28 ? 2 : s_jog_rate < 45 ? 4 : s_jog_rate < 70 ? 7 : 12;
}

static bool pg_jog_knob(int steps)
{
    if (s_jog_list) {
        s_jog_pick = ((s_jog_pick + (steps > 0 ? 1 : -1)) % JM_COUNT + JM_COUNT) % JM_COUNT;
        jog_render();
        return true;
    }
    s_jog_pos += steps;
    lv_obj_invalidate(s_jog_ticks);
    if (JOG_MODES[s_jog_mode].accel)
        proto_sendf("jog", "\"mode\":\"%s\",\"d\":%d,\"x\":%d", JOG_MODES[s_jog_mode].wire, steps, jog_accel(LV_ABS(steps)));
    else
        proto_sendf("jog", "\"mode\":\"%s\",\"d\":%d", JOG_MODES[s_jog_mode].wire, steps);
    return true;
}

static void pg_jog_live(char *b, size_t n) { snprintf(b, n, "%s", JOG_MODES[s_jog_mode].name); }
static void pg_jog_idle(char *b, size_t n) { snprintf(b, n, "Jog · %s", JOG_MODES[s_jog_mode].name); }
