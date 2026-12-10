// Shared building blocks of the display styles (#9). Included into ui.c: uses its statics directly.
#include <stdarg.h>

// ---------- derived colours ----------
// theme_swap() recolours widgets by matching palette colours exactly. Colours computed from the
// palette (lines, the glass window, text on a coloured tile) are registered here and computed again
// after every swap. Only for widgets that live as long as the UI (never feed rows or the idle face).
#define DC_MAX 96
static struct { lv_obj_t *o; lv_style_prop_t p; lv_style_selector_t sel; dcol_fn f; bool on; } s_dc[DC_MAX];
static int s_dc_n;

static lv_color_t mixc(lv_color_t a, lv_color_t b, int a_parts)   // a_parts of 255 from a
{
    return lv_color_mix(a, b, (uint8_t)a_parts);
}
static bool col_light(lv_color_t c) { return rgb_lum(color_u32(c)) > 140; }
static lv_color_t on_col(lv_color_t fill) { return col_light(fill) ? lv_color_hex(0x1A1A1A) : lv_color_white(); }

static lv_color_t c_line(void) { return mixc(C_TEXT, C_BG, 72); }
static lv_color_t c_gametop(void) { return mixc(C_GAME, C_BG, 26); }
static lv_color_t c_gamehi(void) { return pal_light(&s_pal) ? C_GAME : mixc(lv_color_white(), C_GAME, 64); }
static lv_color_t c_glass(void) { return pal_light(&s_pal) ? mixc(lv_color_black(), C_TEXT, 115) : mixc(lv_color_black(), C_BG, 115); }
static lv_color_t c_gtext(void) { return pal_light(&s_pal) ? C_BG : C_TEXT; }
static lv_color_t c_gtrack(void) { return mixc(c_gtext(), c_glass(), 33); }
static lv_color_t c_gdim(void) { return mixc(c_gtext(), c_glass(), 153); }
static lv_color_t c_onvol(void) { return on_col(C_AMBER); }
static lv_color_t c_onmail(void) { return on_col(C_MAIL); }
static lv_color_t c_onclaude(void) { return on_col(C_CLAUDE); }

static lv_color_t dc_eval(dcol_fn f, bool on) { return on ? on_col(f()) : f(); }
static void dc_add(lv_obj_t *o, lv_style_prop_t p, lv_style_selector_t sel, dcol_fn f, bool on)
{
    lv_style_value_t v = {.color = dc_eval(f, on)};
    lv_obj_set_local_style_prop(o, p, v, sel);
    if (s_dc_n < DC_MAX) s_dc[s_dc_n++] = (typeof(s_dc[0])){o, p, sel, f, on};
    else ESP_LOGW(TAG, "derived colour table full");
}
static void dc(lv_obj_t *o, lv_style_prop_t p, lv_style_selector_t sel, dcol_fn f) { dc_add(o, p, sel, f, false); }
// Text on a fill of `fill`'s colour (any accent: a page's own colour too, #13).
static void dc_text_on(lv_obj_t *o, dcol_fn fill) { dc_add(o, LV_STYLE_TEXT_COLOR, 0, fill, true); }
static void dc_bg(lv_obj_t *o, dcol_fn f) { dc(o, LV_STYLE_BG_COLOR, 0, f); }
static void dc_text(lv_obj_t *o, dcol_fn f) { dc(o, LV_STYLE_TEXT_COLOR, 0, f); }

static void dc_apply(void)
{
    for (int i = 0; i < s_dc_n; i++) {
        lv_style_value_t v = {.color = dc_eval(s_dc[i].f, s_dc[i].on)};
        lv_obj_set_local_style_prop(s_dc[i].o, s_dc[i].p, v, s_dc[i].sel);
    }
}

// ---------- cheap updates: nothing is redrawn when nothing changed ----------
static void st_text(lv_obj_t *l, const char *t)
{
    if (l && strcmp(lv_label_get_text(l), t) != 0) lv_label_set_text(l, t);
}
static void st_textf(lv_obj_t *l, const char *fmt, ...)
{
    char b[160];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(b, sizeof(b), fmt, ap);
    va_end(ap);
    st_text(l, b);
}
static void st_tcol(lv_obj_t *o, lv_color_t c)
{
    if (o && !lv_color_eq(lv_obj_get_style_text_color(o, 0), c)) lv_obj_set_style_text_color(o, c, 0);
}
static void st_bgcol(lv_obj_t *o, lv_color_t c)
{
    if (o && !lv_color_eq(lv_obj_get_style_bg_color(o, 0), c)) lv_obj_set_style_bg_color(o, c, 0);
}
static void st_hide(lv_obj_t *o, bool hide)
{
    if (!o || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) == hide) return;
    if (hide) lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_remove_flag(o, LV_OBJ_FLAG_HIDDEN);
}
static void st_bar_set(lv_obj_t *bar, int v)
{
    if (bar && lv_bar_get_value(bar) != v) lv_bar_set_value(bar, v, LV_ANIM_OFF);
}

// ---------- widgets ----------
// Label at (x, y) from the top-left. w > 0: one line of that width, "…" when longer, `align` inside it.
static lv_obj_t *st_lbl(lv_obj_t *parent, const lv_font_t *f, lv_color_t c, int x, int y, int w, lv_text_align_t align)
{
    lv_obj_t *l = label(parent, f, c, "");
    if (w > 0) {
        lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
        lv_obj_set_size(l, w, lv_font_get_line_height(f));
        lv_obj_set_style_text_align(l, align, 0);
    }
    lv_obj_set_pos(l, x, y);
    return l;
}
// Same, centred on x = 180 (+dx).
static lv_obj_t *st_lblc(lv_obj_t *parent, const lv_font_t *f, lv_color_t c, int dx, int y, int w)
{
    lv_obj_t *l = st_lbl(parent, f, c, 0, y, w, LV_TEXT_ALIGN_CENTER);
    lv_obj_align(l, LV_ALIGN_TOP_MID, dx, y);
    return l;
}

static lv_obj_t *st_box(lv_obj_t *parent, int x, int y, int w, int h, lv_color_t c, int radius)
{
    lv_obj_t *o = plain(parent, w, h);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_style_bg_color(o, c, 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(o, radius, 0);
    return o;
}

static lv_obj_t *st_rule(lv_obj_t *parent, int y, int x0, int x1)
{
    lv_obj_t *o = st_box(parent, x0, y, x1 - x0, 2, C_TEXT, 0);
    dc_bg(o, c_line);
    return o;
}

static lv_obj_t *st_bar(lv_obj_t *parent, int x, int y, int w, int h, lv_color_t track, lv_color_t ind, int radius)
{
    lv_obj_t *b = lv_bar_create(parent);
    lv_obj_set_size(b, w, h);
    lv_obj_set_pos(b, x, y);
    lv_bar_set_range(b, 0, 100);
    lv_obj_set_style_bg_color(b, track, LV_PART_MAIN);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_PART_MAIN);
    lv_obj_set_style_bg_color(b, ind, LV_PART_INDICATOR);
    lv_obj_set_style_radius(b, radius, LV_PART_MAIN);
    lv_obj_set_style_radius(b, radius, LV_PART_INDICATOR);
    lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE);
    return b;
}

// Tap target sending a Home button id (prev / playpause / next / mute).
static lv_obj_t *st_tap(lv_obj_t *parent, int x, int y, int w, int h, const char *id)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_set_size(b, w, h);
    lv_obj_set_pos(b, x, y);
    lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_radius(b, 0, 0);
    lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_add_event_cb(b, btn_event_cb, LV_EVENT_CLICKED, (void *)id);
    return b;
}

// Filled key: background, centred label. `game`: sends through the game face (always "home").
static lv_obj_t *st_key(lv_obj_t *parent, int x, int y, int w, int h, int radius, lv_color_t bg, lv_color_t fg,
                        const lv_font_t *f, const char *text, const char *id, bool game)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_set_size(b, w, h);
    lv_obj_set_pos(b, x, y);
    lv_obj_set_style_radius(b, radius, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_pad_all(b, 0, 0);
    lv_obj_set_style_bg_color(b, bg, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(b, lv_color_lighten(bg, 30), LV_STATE_PRESSED);
    lv_obj_set_ext_click_area(b, 4);
    lv_obj_t *l = label(b, f, fg, text);
    lv_obj_center(l);
    if (id) lv_obj_add_event_cb(b, game ? game_media_cb : btn_event_cb, LV_EVENT_CLICKED, (void *)id);
    return b;
}

// Album cover in a w x h window (round: circle). The 360 px cover is scaled to cover the window.
static lv_obj_t *st_art(lv_obj_t *parent, int x, int y, int w, int h, bool round)
{
    lv_obj_t *box = st_box(parent, x, y, w, h, C_SURF2, round ? LV_RADIUS_CIRCLE : 0);
    if (round) lv_obj_set_style_clip_corner(box, true, 0);
    int side = w > h ? w : h;
    uint32_t scale = (uint32_t)side * 256 / ART_DST + 1;
    for (int i = 0; i < 2; i++) {
        lv_obj_t *img = lv_image_create(box);
        lv_image_set_scale(img, scale);
        lv_obj_center(img);
        lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(img, LV_OBJ_FLAG_CLICKABLE);
        if (i == 0) s_art_img = img;
        else s_art_top = img;
    }
    return box;
}

// Play state in words: "▶ PLAYING" / "PAUSED" / "" (nothing at all).
static const char *st_state(bool upper)
{
    if (s_playing) return upper ? LV_SYMBOL_PLAY " PLAYING" : LV_SYMBOL_PLAY " playing";
    if (*s_track) return upper ? LV_SYMBOL_PAUSE " PAUSED" : LV_SYMBOL_PAUSE " paused";
    return "";
}
static const char *st_track(void) { return *s_track ? s_track : "Nothing playing"; }

// Upper-case copy, Turkish letters included (ç ğ ı i ö ş ü -> Ç Ğ I İ Ö Ş Ü).
static void st_upper(char *dst, size_t n, const char *src)
{
    size_t o = 0;
    for (const unsigned char *p = (const unsigned char *)src; *p && o + 3 < n; p++) {
        unsigned c = *p;
        if (c >= 'a' && c <= 'z') { dst[o++] = (char)(c - 32); continue; }
        if (c == 'i') { dst[o++] = 'I'; continue; }
        if (c == 0xC4 && p[1] == 0xB1) { dst[o++] = 'I'; p++; continue; }                       // ı -> I
        if (c == 0xC4 && p[1] == 0x9F) { dst[o++] = (char)0xC4; dst[o++] = (char)0x9E; p++; continue; }   // ğ
        if (c == 0xC5 && p[1] == 0x9F) { dst[o++] = (char)0xC5; dst[o++] = (char)0x9E; p++; continue; }   // ş
        if (c == 0xC3 && p[1] >= 0xA0 && p[1] <= 0xBE && p[1] != 0xB7) { dst[o++] = (char)0xC3; dst[o++] = (char)(p[1] - 0x20); p++; continue; }
        dst[o++] = (char)c;
    }
    dst[o] = 0;
}

// Unread count text: "✉ 2", "✉ 99+", "" (none).
static void st_unread(char *b, size_t n)
{
    if (!s_unread) b[0] = 0;
    else if (s_unread > 99) snprintf(b, n, LV_SYMBOL_ENVELOPE " 99+");
    else snprintf(b, n, LV_SYMBOL_ENVELOPE " %d", s_unread);
}

static lv_color_t st_fps_col(int f) { return f >= 60 ? C_GREEN : f >= 30 ? C_AMBER : C_RED; }
static const char *st_fps_word(int f) { return f >= 60 ? "SMOOTH" : f >= 30 ? "OK" : "LOW"; }

// Load value of a game bar ("34%", "69% · 71°", "--").
static void st_load(char *b, size_t n, int i, bool pct)
{
    int v = s_game_load[i];
    if (!s_game_linked || v < 0) snprintf(b, n, "--");
    else if (i == 1 && s_game_temp > 0) snprintf(b, n, pct ? "%d%% · %d°" : "%d · %d°", v, s_game_temp);
    else snprintf(b, n, pct ? "%d%%" : "%d", v);
}

// ---------- approval screen ----------
static void st_choice_cb(lv_event_t *e)
{
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    if (!s_ask_count || esp_timer_get_time() - s_ov_shown_us < 300000) return;
    if (ASK_FOCUS || s_choice == idx) {   // tap on the chosen option confirms it
        ov_answer();
        return;
    }
    haptic_play(HAPTIC_TICK);   // tap on another option only moves the choice there
    s_choice = idx;
    ov_render_choice();
}

// Tool name (monospace, up to two lines), the request in a scrolling box of `lines` lines, the
// "swipe up for more" hint under it. Fills s_ov_tool, s_ov_detail, s_ov_hint.
static int st_ask_body(lv_obj_t *p, int x, int y, int w, const lv_font_t *body, int lines, lv_color_t col)
{
    s_ov_tool = label(p, &st_mono_14, col, "");
    lv_label_set_long_mode(s_ov_tool, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_ov_tool, w, 2 * lv_font_get_line_height(&st_mono_14));
    lv_obj_set_pos(s_ov_tool, x, y);
    int by = y + 2 * lv_font_get_line_height(&st_mono_14) + 6;
    int lh = lv_font_get_line_height(body);
    lv_obj_t *box = lv_obj_create(p);
    lv_obj_remove_style_all(box);
    lv_obj_set_size(box, w, lines * lh);
    lv_obj_set_pos(box, x, by);
    lv_obj_set_scroll_dir(box, LV_DIR_VER);
    lv_obj_set_scrollbar_mode(box, LV_SCROLLBAR_MODE_AUTO);
    lv_obj_set_style_bg_color(box, col, LV_PART_SCROLLBAR);
    lv_obj_set_style_bg_opa(box, LV_OPA_60, LV_PART_SCROLLBAR);
    lv_obj_set_style_width(box, 3, LV_PART_SCROLLBAR);
    lv_obj_set_style_pad_right(box, 0, LV_PART_SCROLLBAR);
    s_ov_detail = label(box, body, col, "");
    lv_label_set_long_mode(s_ov_detail, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_ov_detail, w - 10);
    s_ov_hint = label(p, &kp_font_14, C_DIM, LV_SYMBOL_UP " swipe for more");
    lv_obj_set_width(s_ov_hint, w);
    lv_obj_set_style_text_align(s_ov_hint, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_pos(s_ov_hint, x, by + lines * lh + 2);
    return by + lines * lh + 2 + lv_font_get_line_height(&kp_font_14);
}

// After a new request is shown: the hint only when the text is longer than its box.
static void st_ask_hint(void)
{
    if (!s_ov_detail || !s_ov_hint) return;
    lv_obj_t *box = lv_obj_get_parent(s_ov_detail);
    lv_obj_update_layout(box);
    st_hide(s_ov_hint, lv_obj_get_height(s_ov_detail) <= lv_obj_get_height(box));
}

// "+2 waiting" line; every style places it.
static void st_ask_queue(lv_obj_t *p, const lv_font_t *f, int y)
{
    s_ov_queue = label(p, f, C_AMBER, "");
    lv_obj_align(s_ov_queue, LV_ALIGN_TOP_MID, 0, y);
    lv_obj_add_flag(s_ov_queue, LV_OBJ_FLAG_HIDDEN);
}

static const char *st_choice_name(int choice, bool upper)
{
    if (choice == 2 && ASK_FOCUS) return upper ? "FOCUS" : "Focus";
    static const char *U[3] = {"DENY", "ALLOW", "TERMINAL"}, *L[3] = {"Deny", "Allow", "Terminal"};
    return upper ? U[choice] : L[choice];
}
static lv_color_t st_choice_col(int choice) { return choice == 1 ? C_GREEN : choice == 0 ? C_RED : C_DIM; }

// ---------- sleep face ----------
static void st_idle_icon(int y)   // gesture feedback on the media sleep face (play / next / previous)
{
    s_idle_media_icon = label(s_idle, &lv_font_montserrat_48, C_TEXT, "");
    lv_obj_align(s_idle_media_icon, LV_ALIGN_TOP_MID, 0, y);
    lv_obj_set_style_opa(s_idle_media_icon, LV_OPA_TRANSP, 0);
}

// ---------- page header used by several styles ----------
static void st_inbox_status(lv_obj_t *page, const lv_font_t *f, int x, int y, int w)
{
    s_inbox_status = st_lbl(page, f, C_MAIL, x, y, w, LV_TEXT_ALIGN_LEFT);
    lv_obj_add_flag(s_inbox_status, LV_OBJ_FLAG_HIDDEN);   // host status lines only matter when something is wrong
}

// ---------- volume being turned on the knob (Home shows it louder for a moment) ----------
static lv_timer_t *s_turn_timer;
static void turn_end_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    if (ST->home_render) ST->home_render();
}
static bool st_turning(void)
{
    int64_t left = s_vol_local_until - esp_timer_get_time();
    if (left <= 0) return false;
    if (!s_turn_timer) s_turn_timer = lv_timer_create(turn_end_cb, 450, NULL);
    lv_timer_set_period(s_turn_timer, (uint32_t)(left / 1000) + 30);
    lv_timer_reset(s_turn_timer);
    lv_timer_resume(s_turn_timer);
    return true;
}

static bool st_music(void) { return *s_track || s_playing; }

// ---------- marks: many dots / bars drawn by one object (no object per dot) ----------
// Each mark is a w x h rounded box at (x, y) inside the object. The first `lit` marks use `on`, the
// rest `off`. Colours are looked up while drawing (a theme change needs no bookkeeping); the sleep
// face, drawn on the dark twin palette, passes fixed colours instead (on/off NULL).
#define MARKS_MAX 64
typedef struct {
    int16_t n, lit, w, h, radius;
    int16_t x[MARKS_MAX], y[MARKS_MAX];
    dcol_fn on, off;
    lv_color_t on_c, off_c;
    lv_color_t (*each)(int i, bool lit);   // optional per-mark colour (level ladders)
} marks_t;
#define MK(o) ((marks_t *)lv_obj_get_user_data(o))

static void marks_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target(e);
    marks_t *m = MK(o);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t c;
    lv_obj_get_coords(o, &c);
    lv_draw_rect_dsc_t d;
    lv_draw_rect_dsc_init(&d);
    d.radius = m->radius;
    d.bg_opa = LV_OPA_COVER;
    lv_color_t on = m->on ? m->on() : m->on_c, off = m->off ? m->off() : m->off_c;
    for (int i = 0; i < m->n; i++) {
        bool lit = i < m->lit;
        d.bg_color = m->each ? m->each(i, lit) : lit ? on : off;
        lv_area_t a = {c.x1 + m->x[i], c.y1 + m->y[i], c.x1 + m->x[i] + m->w - 1, c.y1 + m->y[i] + m->h - 1};
        lv_draw_rect(layer, &d, &a);
    }
}

static void marks_free_cb(lv_event_t *e) { lv_free(lv_obj_get_user_data(lv_event_get_target(e))); }

static lv_obj_t *marks_new(lv_obj_t *parent, int x, int y, int w, int h, int mw, int mh, int radius, dcol_fn on, dcol_fn off)
{
    marks_t *m = lv_malloc_zeroed(sizeof(marks_t));
    LV_ASSERT_MALLOC(m);
    m->w = (int16_t)mw;
    m->h = (int16_t)mh;
    m->radius = (int16_t)radius;
    m->on = on;
    m->off = off;
    lv_obj_t *o = plain(parent, w, h);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_user_data(o, m);
    lv_obj_add_event_cb(o, marks_draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_event_cb(o, marks_free_cb, LV_EVENT_DELETE, NULL);
    return o;
}

static void marks_add(lv_obj_t *o, int x, int y)
{
    marks_t *m = MK(o);
    if (m->n < MARKS_MAX) {
        m->x[m->n] = (int16_t)x;
        m->y[m->n] = (int16_t)y;
        m->n++;
    }
}

// `rows` rows of `n` marks, `gap` apart (left to right, then the next row).
static void marks_grid(lv_obj_t *o, int n, int rows, int gap, int row_gap)
{
    for (int r = 0; r < rows; r++)
        for (int i = 0; i < n; i++) marks_add(o, i * gap, r * row_gap);
}

// `n` marks on a circle of radius r around (cx, cy) inside the object, from angle a0 (deg, 0 = right).
static void marks_ring(lv_obj_t *o, int n, int cx, int cy, int r, int a0, int a1)
{
    marks_t *m = MK(o);
    for (int i = 0; i < n; i++) {
        int a = a0 + (a1 - a0) * i / (a1 - a0 >= 360 ? n : LV_MAX(n - 1, 1));
        int x = cx + r * lv_trigo_cos(a) / LV_TRIGO_SIN_MAX, y = cy + r * lv_trigo_sin(a) / LV_TRIGO_SIN_MAX;
        marks_add(o, x - m->w / 2, y - m->h / 2);
    }
}

static void marks_set(lv_obj_t *o, int lit)
{
    if (!o || MK(o)->lit == lit) return;
    MK(o)->lit = (int16_t)lit;
    lv_obj_invalidate(o);
}

static lv_color_t c_text(void) { return C_TEXT; }
static lv_color_t c_track(void) { return C_TRACK; }
static lv_color_t c_amber(void) { return C_AMBER; }
static lv_color_t c_vol(void) { return s_muted ? C_DIM : C_AMBER; }
static lv_color_t c_claude(void) { return C_CLAUDE; }
static lv_color_t c_game(void) { return C_GAME; }
static lv_color_t c_bg(void) { return C_BG; }
static lv_color_t c_green(void) { return C_GREEN; }
static lv_color_t c_mail(void) { return C_MAIL; }
// The other palette roles, for page accents and row colours (pages.inc, #13).
static lv_color_t c_accent(void) { return C_ACCENT; }
static lv_color_t c_teal(void) { return C_TEAL; }
static __attribute__((unused)) lv_color_t c_blue(void) { return C_BLUE; }
static __attribute__((unused)) lv_color_t c_red(void) { return C_RED; }
static __attribute__((unused)) lv_color_t c_dim(void) { return C_DIM; }

// Sleep face's second line when no music plays: what the page was about (#12).
static const char *st_idle_line(void)
{
    static char b[64];
    if (s_idle_page == PG_CLAUDE) {
        usage_text(b, sizeof(b), " · ", false);
        return b[0] ? b : "Claude";
    }
    if (s_idle_page == PG_BT) {
        if (!s_bt_n) return "No devices";
        int lo = 0;
        for (int i = 1; i < s_bt_n; i++)
            if (s_bt_pct[i] < s_bt_pct[lo]) lo = i;
        snprintf(b, sizeof(b), "%.12s %d%%%s", s_bt_short[lo], s_bt_pct[lo], s_bt_chg[lo] ? " +" : "");
        return b;
    }
    if (PAGES[s_idle_page].idle_line) {   // pages.inc
        PAGES[s_idle_page].idle_line(b, sizeof(b));
        return b;
    }
    return s_date_str;
}

// ---------- kit helpers (#12) ----------
static const char *st_upper_tmp(const char *t)
{
    static char b[40];
    st_upper(b, sizeof(b), t);
    return b;
}
