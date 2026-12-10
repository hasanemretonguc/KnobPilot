// Hi-Fi (v5): an 80s music system. Seven-segment digits (dark segments stay visible) in a dark glass
// window, level ladders, push keys with an LED. No glow (expensive in LVGL). VT323.

#define HF24 (&st_hf_txt_24)
#define HF18 (&st_hf_txt_18)

// ---------- seven-segment display ----------
typedef struct {
    char txt[12];
    int16_t w, h, gap;
    lv_color_t on;
    dcol_fn ghost;       // NULL: ghost_c (sleep face, dark twin palette)
    lv_color_t ghost_c;
} seg_t;
#define SEG(o) ((seg_t *)lv_obj_get_user_data(o))

static const uint8_t SEG_BITS[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};   // gfedcba

static void seg_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target(e);
    seg_t *s = SEG(o);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t c;
    lv_obj_get_coords(o, &c);
    lv_draw_rect_dsc_t d;
    lv_draw_rect_dsc_init(&d);
    d.bg_opa = LV_OPA_COVER;
    int w = s->w, h = s->h, t = LV_MAX(3, w * 17 / 100), hh = h / 2;
    d.radius = t / 2;
    lv_color_t ghost = s->ghost ? s->ghost() : s->ghost_c;
    int x = c.x1, y = c.y1;
    for (const char *p = s->txt; *p; p++) {
        if (*p == ':') {
            d.bg_color = s->on;
            d.radius = LV_RADIUS_CIRCLE;
            int r = LV_MAX(2, w * 9 / 100);
            lv_area_t a1 = {x + 4 - r, y + h * 3 / 10 - r, x + 4 + r, y + h * 3 / 10 + r};
            lv_area_t a2 = {x + 4 - r, y + h * 7 / 10 - r, x + 4 + r, y + h * 7 / 10 + r};
            lv_draw_rect(layer, &d, &a1);
            lv_draw_rect(layer, &d, &a2);
            d.radius = t / 2;
            x += 8 + s->gap;
            continue;
        }
        uint8_t bits = *p >= '0' && *p <= '9' ? SEG_BITS[*p - '0'] : *p == '-' ? 0x40 : 0;
        const int16_t sg[7][4] = {
            {t / 2, 0, w - t, t},             // a
            {w - t, t / 2, t, hh - t / 2},    // b
            {w - t, hh, t, hh - t / 2},       // c
            {t / 2, h - t, w - t, t},         // d
            {0, hh, t, hh - t / 2},           // e
            {0, t / 2, t, hh - t / 2},        // f
            {t / 2, hh - t / 2, w - t, t},    // g
        };
        for (int k = 0; k < 7; k++) {
            d.bg_color = bits & (1 << k) ? s->on : ghost;
            lv_area_t a = {x + sg[k][0], y + sg[k][1], x + sg[k][0] + sg[k][2] - 1, y + sg[k][1] + sg[k][3] - 1};
            lv_draw_rect(layer, &d, &a);
        }
        x += w + s->gap;
    }
}

static void seg_free_cb(lv_event_t *e) { lv_free(lv_obj_get_user_data(lv_event_get_target(e))); }

static lv_obj_t *seg_new(lv_obj_t *p, int x, int y, int chars, int w, int h, int gap, dcol_fn ghost)
{
    seg_t *s = lv_malloc_zeroed(sizeof(seg_t));
    LV_ASSERT_MALLOC(s);
    s->w = (int16_t)w;
    s->h = (int16_t)h;
    s->gap = (int16_t)gap;
    s->ghost = ghost;
    s->on = C_TEXT;
    lv_obj_t *o = plain(p, chars * (w + gap), h);
    lv_obj_set_pos(o, x, y);
    lv_obj_set_user_data(o, s);
    lv_obj_add_event_cb(o, seg_draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_event_cb(o, seg_free_cb, LV_EVENT_DELETE, NULL);
    return o;
}

static void seg_set(lv_obj_t *o, const char *txt, lv_color_t on)
{
    seg_t *s = SEG(o);
    if (!strcmp(s->txt, txt) && lv_color_eq(s->on, on)) return;
    snprintf(s->txt, sizeof(s->txt), "%s", txt);
    s->on = on;
    lv_obj_invalidate(o);
}

// ---------- pieces ----------
static lv_obj_t *hf_window(lv_obj_t *p, int x, int y, int w, int h)
{
    lv_obj_t *o = st_box(p, x, y, w, h, C_BG, 14);
    dc_bg(o, c_glass);
    lv_obj_set_style_border_width(o, 2, 0);
    dc(o, LV_STYLE_BORDER_COLOR, 0, c_line);
    return o;
}

static lv_obj_t *hf_c(lv_obj_t *p, const lv_font_t *f, lv_color_t c, int cx, int cy, int w)
{
    lv_obj_t *l = label(p, f, c, "");
    if (w > 0) {
        lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
        lv_obj_set_size(l, w, lv_font_get_line_height(f));
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    }
    lv_obj_align(l, LV_ALIGN_CENTER, cx - 180, cy - 180);
    return l;
}

// Push key: raised cap (darker bottom edge), lit = text colour cap.
static lv_obj_t *hf_key(lv_obj_t *p, int x, int y, int w, int h, const char *text, bool lit, const char *id, bool game)
{
    lv_obj_t *b = st_key(p, x, y, w, h, 6, lit ? C_TEXT : C_SURF2, lit ? C_BG : C_TEXT, HF24, text, id, game);
    lv_obj_set_style_border_side(b, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(b, 4, 0);
    lv_obj_set_style_border_color(b, lv_color_black(), 0);
    lv_obj_set_style_border_opa(b, LV_OPA_40, 0);
    lv_obj_set_style_translate_y(b, 2, LV_STATE_PRESSED);
    return b;
}

static lv_color_t c_gtext_(void) { return c_gtext(); }
static lv_color_t hf_hot(int i, bool lit)   // volume ladder: green, then amber and red at the top
{
    if (!lit) return C_TRACK;
    if (s_muted) return C_DIM;
    return i >= 16 ? C_RED : i >= 14 ? C_AMBER : C_GREEN;
}
static lv_color_t hf_glass_load(int i, bool lit) { return lit ? c_gtext() : c_gtrack(); }

static void hf_unread(lv_obj_t *l)
{
    if (s_unread) st_textf(l, LV_SYMBOL_ENVELOPE "%d", LV_MIN(s_unread, 99));
    else st_text(l, "");
}

static void hf_seg_num(lv_obj_t *seg, int v, int width, lv_color_t col)
{
    char b[16];
    snprintf(b, sizeof(b), "%*d", width, LV_CLAMP(-99, v, 999));
    seg_set(seg, b, col);
}

// ---------- Home ----------
static lv_obj_t *hf_time, *hf_mail, *hf_seg, *hf_cap, *hf_state, *hf_ladder, *hf_title, *hf_artist, *hf_play;

static void hf_home(lv_obj_t *page)
{
    hf_time = hf_c(page, HF24, C_DIM, 120, 40, 0);
    hf_mail = hf_c(page, HF24, C_MAIL, 240, 40, 0);
    lv_obj_t *win = hf_window(page, 36, 62, 288, 130);
    lv_obj_add_flag(win, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(win, btn_event_cb, LV_EVENT_CLICKED, (void *)"mute");
    hf_seg = seg_new(win, 128, 14, 3, 36, 66, 10, c_gtrack);
    hf_cap = st_lbl(win, HF24, C_TEXT, 18, 12, 110, LV_TEXT_ALIGN_LEFT);
    dc_text(hf_cap, c_gtext_);
    hf_state = st_lbl(win, HF18, C_GREEN, 18, 38, 110, LV_TEXT_ALIGN_LEFT);
    hf_ladder = marks_new(win, 22, 96, 240, 14, 10, 12, 2, c_amber, c_track);
    marks_grid(hf_ladder, 18, 1, 13, 0);
    MK(hf_ladder)->each = hf_hot;
    hf_title = hf_c(page, HF24, C_TEXT, 180, 212, 270);
    hf_artist = hf_c(page, HF18, C_DIM, 180, 234, 230);
    hf_key(page, 70, 254, 66, 42, "|<<", false, "prev", false);
    hf_play = lv_obj_get_child(hf_key(page, 147, 254, 66, 42, ">||", true, "playpause", false), 0);
    hf_key(page, 224, 254, 66, 42, ">>|", false, "next", false);
    build_bright_chip(page, 70);
}

static lv_obj_t *hf_in_new;

static void hf_home_render(void)
{
    if (!hf_seg) return;
    bool turning = st_turning();
    st_text(hf_time, s_time_str);
    hf_unread(hf_mail);
    lv_color_t vc = s_muted ? c_gdim() : turning ? C_AMBER : c_gtext();   // muted: dim, not the ghost colour
    hf_seg_num(hf_seg, s_vol, 3, vc);
    st_text(hf_cap, s_muted ? "MUTED" : "VOLUME");
    st_tcol(hf_cap, turning ? C_AMBER : c_gtext());
    st_text(hf_state, s_playing ? LV_SYMBOL_PLAY " PLAY" : *s_track ? LV_SYMBOL_PAUSE " PAUSE" : "");
    st_tcol(hf_state, s_playing ? C_GREEN : c_gdim());
    marks_set(hf_ladder, (18 * s_vol + 50) / 100);
    lv_obj_invalidate(hf_ladder);
    char up[100];
    st_upper(up, sizeof(up), st_track());
    st_text(hf_title, up);
    st_upper(up, sizeof(up), s_artist_str);
    st_text(hf_artist, up);
    st_text(hf_play, s_playing ? "||" : ">");
    if (hf_in_new) {
        if (s_unread) st_textf(hf_in_new, "%d NEW", LV_MIN(s_unread, 99));
        else st_text(hf_in_new, "");
    }
}

// ---------- System ----------
static lv_obj_t *hf_s_head, *hf_s_row[GAUGE_MAX], *hf_s_l[GAUGE_MAX], *hf_s_lad[GAUGE_MAX], *hf_s_v[GAUGE_MAX], *hf_net;

static void hf_system(lv_obj_t *page)
{
    hf_s_head = hf_c(page, HF24, C_DIM, 180, 42, 240);
    lv_obj_set_style_text_letter_space(hf_s_head, 3, 0);
    lv_obj_t *win = hf_window(page, 30, 62, 300, 200);
    for (int k = 0; k < GAUGE_MAX; k++) {
        hf_s_row[k] = plain(win, 296, 30);
        hf_s_l[k] = st_lbl(hf_s_row[k], HF24, C_TEXT, 16, 0, 52, LV_TEXT_ALIGN_LEFT);
        dc_text(hf_s_l[k], c_gdim);
        hf_s_lad[k] = marks_new(hf_s_row[k], 66, 6, 170, 14, 9, 14, 2, c_gtext, c_gtrack);
        marks_grid(hf_s_lad[k], 14, 1, 12, 0);
        hf_s_v[k] = st_lbl(hf_s_row[k], HF24, C_TEXT, 236, 0, 46, LV_TEXT_ALIGN_RIGHT);
        dc_text(hf_s_v[k], c_gtext_);
    }
    hf_net = hf_c(page, HF18, C_DIM, 180, 284, 250);
    build_bright_chip(page, 70);
}

static void hf_system_render(void)
{
    if (!hf_net) return;
    int n = s_gauge_n ? s_gauge_n : 3;
    int y0 = 20 + (GAUGE_MAX - n) * 22;
    for (int k = 0; k < GAUGE_MAX; k++) {
        st_hide(hf_s_row[k], k >= n);
        if (k >= n) continue;
        if (lv_obj_get_y(hf_s_row[k]) != y0 + k * 44) lv_obj_set_y(hf_s_row[k], y0 + k * 44);
        char l[8];
        snprintf(l, sizeof(l), "%.3s", s_gauge_n ? s_gauge_l[k] : (k == 0 ? "CPU" : k == 1 ? "RAM" : "DSK"));
        if (!strcmp(l, "DIS")) strcpy(l, "DSK");
        st_text(hf_s_l[k], l);
        int v = s_gauge_n ? s_gauge_v[k] : 0;
        marks_set(hf_s_lad[k], (14 * v + 50) / 100);
        if (s_gauge_n) st_textf(hf_s_v[k], "%d", v);
        else st_text(hf_s_v[k], "--");
    }
    if (s_fps > 0) st_textf(hf_s_head, "SYSTEM %d FPS", s_fps);
    else st_text(hf_s_head, "SYSTEM");
    char up[64];
    st_upper(up, sizeof(up), *s_net_str ? s_net_str : LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
    st_text(hf_net, up);
}

// ---------- Inbox ----------
static void hf_inbox(lv_obj_t *page)
{
    lv_obj_t *h = hf_c(page, HF24, C_TEXT, 140, 42, 0);   // "INBOX" x 105..175, "99 NEW" from 186
    lv_label_set_text(h, "INBOX");
    lv_obj_set_style_text_letter_space(h, 3, 0);
    hf_in_new = st_lbl(page, HF24, C_MAIL, 186, 42 - lv_font_get_line_height(HF24) / 2, 76, LV_TEXT_ALIGN_LEFT);
    st_inbox_status(page, HF18, 60, 60, 240);
    s_inbox_list = feed_create(page, &s_inbox_empty, "NO MESSAGES YET");
    lv_obj_set_size(s_inbox_list, 292, 246);
    lv_obj_align(s_inbox_list, LV_ALIGN_TOP_MID, 0, 58);
    lv_obj_set_style_pad_row(s_inbox_list, 8, 0);
    lv_obj_set_style_text_font(s_inbox_empty, HF24, 0);
}

static lv_obj_t *hf_feed_item(lv_obj_t *list, const char *title, const char *body, lv_color_t accent)
{
    lv_obj_t *it = lv_obj_create(list);
    lv_obj_remove_style_all(it);
    lv_obj_set_size(it, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(it, C_SURF, 0);
    lv_obj_set_style_bg_opa(it, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(it, 14, 0);
    lv_obj_set_style_border_width(it, 2, 0);
    lv_obj_set_style_border_color(it, C_TRACK, 0);
    lv_obj_set_style_pad_hor(it, 16, 0);
    lv_obj_set_style_pad_ver(it, 8, 0);
    lv_obj_set_flex_flow(it, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(it, LV_OBJ_FLAG_SCROLLABLE);
    char up[96];
    st_upper(up, sizeof(up), title);
    lv_obj_t *t = label(it, HF18, accent, "");
    lv_label_set_text_fmt(t, LV_SYMBOL_ENVELOPE " %s", up);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_t *b = label(it, HF24, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 2 * lv_font_get_line_height(HF24), 0);
    return it;
}

// ---------- approval screen ----------
static lv_obj_t *hf_opt[3], *hf_led[3];

static void hf_overlay(void)
{
    s_ov_project = hf_c(s_ov, HF18, C_CLAUDE, 180, 44, 176);   // x 92..268: the chord at the top of the text
    lv_obj_set_style_text_letter_space(s_ov_project, 1, 0);
    hf_window(s_ov, 30, 58, 300, 176);
    st_ask_body(s_ov, 52, 70, 256, HF18, 4, C_TEXT);
    dc_text(s_ov_tool, c_gtext_);
    dc_text(s_ov_detail, c_gtext_);
    static const char *nm[3] = {"ALLOW", "TERM", "DENY"};
    for (int k = 0; k < 3; k++) {
        int x = 66 + k * 79;   // 72 px keys: the outer bottom corners stay 12 px off the bezel
        hf_opt[k] = hf_key(s_ov, x, 262, 72, 40, nm[k], false, NULL, false);
        lv_obj_add_event_cb(hf_opt[k], st_choice_cb, LV_EVENT_CLICKED, (void *)(intptr_t)CHOICE_AT[k]);
        hf_led[k] = st_box(s_ov, x + 32, 248, 8, 8, C_TRACK, 4);
    }
    lv_obj_t *hint = hf_c(s_ov, HF18, C_DIM, 180, 314, 0);
    lv_label_set_text(hint, "LED = CHOICE · TAP");
    st_ask_queue(s_ov, HF18, 326);
}

static void hf_overlay_render(void)
{
    if (!s_ask_count || !hf_opt[0]) return;
    char up[80];
    st_upper(up, sizeof(up), s_asks[0].project);
    st_textf(s_ov_project, "CLAUDE " LV_SYMBOL_RIGHT " %s", up);
    for (int k = 0; k < 3; k++) {
        int c = CHOICE_AT[k];
        bool focus = ASK_FOCUS;
        st_hide(hf_opt[k], focus && k != 1);
        st_hide(hf_led[k], focus && k != 1);
        bool on = focus || c == s_choice;
        st_bgcol(hf_led[k], on ? (focus ? C_ACCENT : st_choice_col(c)) : C_TRACK);
        st_bgcol(hf_opt[k], on ? C_TEXT : C_SURF2);
        lv_obj_t *l = lv_obj_get_child(hf_opt[k], 0);
        st_tcol(l, on ? C_BG : C_TEXT);
        if (k == 1) st_text(l, focus ? "FOCUS" : "TERM");
    }
}

// ---------- game face ----------
static lv_obj_t *hf_g_name, *hf_g_mail, *hf_g_seg, *hf_g_lad[GAME_BARS], *hf_g_info, *hf_g_title, *hf_g_vlad, *hf_g_vol,
    *hf_g_keys[3], *hf_g_play;

static void hf_game(void)
{
    // The top of the circle is short: name and unread count share x 100..260 at y 40.
    hf_g_name = hf_c(s_game, HF24, C_TEXT, 180, 40, 160);
    lv_obj_align(hf_g_name, LV_ALIGN_TOP_LEFT, 100, 40 - lv_font_get_line_height(HF24) / 2);
    dc_text(hf_g_name, c_gamehi);
    hf_g_mail = hf_c(s_game, HF24, C_MAIL, 238, 40, 0);
    lv_obj_t *win = hf_window(s_game, 36, 58, 288, 132);
    hf_g_seg = seg_new(win, 14, 14, 3, 34, 62, 9, c_gtrack);
    static const char *names[GAME_BARS] = {"CPU", "GPU", "RAM"};
    for (int k = 0; k < GAME_BARS; k++) {
        lv_obj_t *l = st_lbl(win, HF18, C_TEXT, 150, 12 + k * 20, 0, 0);
        dc_text(l, c_gdim);
        lv_label_set_text(l, names[k]);
        hf_g_lad[k] = marks_new(win, 186, 16 + k * 20, 80, 12, 8, 12, 2, NULL, NULL);
        marks_grid(hf_g_lad[k], 7, 1, 11, 0);
        MK(hf_g_lad[k])->each = hf_glass_load;
    }
    hf_g_info = st_lbl(win, HF18, C_TEXT, 18, 94, 250, LV_TEXT_ALIGN_LEFT);
    dc_text(hf_g_info, c_gdim);
    hf_g_title = hf_c(s_game, HF18, C_TEXT, 180, 210, 270);
    hf_g_vlad = marks_new(s_game, 70, 232, 220, 12, 8, 9, 2, c_amber, c_track);
    marks_grid(hf_g_vlad, 20, 1, 11, 0);
    hf_g_vol = hf_c(s_game, HF24, C_AMBER, 180, 260, 0);
    static const char *kt[3] = {"|<<", ">||", ">>|"}, *kid[3] = {"prev", "playpause", "next"};
    for (int k = 0; k < 3; k++) hf_g_keys[k] = hf_key(s_game, 92 + k * 61, 280, 54, 34, kt[k], k == 1, kid[k], true);
    hf_g_play = lv_obj_get_child(hf_g_keys[1], 0);
}

static void hf_game_render(void)
{
    if (!hf_g_seg) return;
    char up[48];
    st_upper(up, sizeof(up), s_game_name_str);
    st_text(hf_g_name, up);
    hf_unread(hf_g_mail);
    int nw = s_unread ? 112 : 160;   // the name starts at x 100; with mail it ends at 212, the count follows
    if (lv_obj_get_style_width(hf_g_name, 0) != nw) lv_obj_set_width(hf_g_name, nw);
    bool live = s_game_linked;
    int f = s_game_fps_val;
    if (live) hf_seg_num(hf_g_seg, LV_MIN(f, 999), 3, st_fps_col(f));
    else seg_set(hf_g_seg, "---", c_gtrack());
    for (int k = 0; k < GAME_BARS; k++) {
        int v = s_game_load[k];
        marks_set(hf_g_lad[k], live && v > 0 ? (7 * v + 50) / 100 : 0);
    }
    char ms[24];
    st_upper(ms, sizeof(ms), s_game_ms_str);
    if (!live) st_text(hf_g_info, "NO LINK");
    else if (s_game_temp > 0) st_textf(hf_g_info, "FPS %s · GPU %d°", ms, s_game_temp);
    else st_textf(hf_g_info, "FPS %s", ms);
    bool music = st_music();
    st_hide(hf_g_title, !music);
    for (int k = 0; k < 3; k++) st_hide(hf_g_keys[k], !music);
    char t[110];
    st_upper(t, sizeof(t), st_track());
    st_textf(hf_g_title, "%s%s", s_playing ? LV_SYMBOL_PLAY " " : "", t);
    st_text(hf_g_play, s_playing ? "||" : ">");
    marks_set(hf_g_vlad, (20 * s_vol + 50) / 100);
    lv_obj_invalidate(hf_g_vlad);
    int h = s_game_turning ? 12 : 9;
    if (MK(hf_g_vlad)->h != h) {
        MK(hf_g_vlad)->h = (int16_t)h;
        lv_obj_invalidate(hf_g_vlad);
    }
    if (s_muted) st_text(hf_g_vol, "MUTED");
    else st_textf(hf_g_vol, "VOL %d", s_vol);
    st_tcol(hf_g_vol, s_muted ? C_DIM : C_AMBER);
}

// ---------- sleep face ----------
static lv_obj_t *hf_i_seg, *hf_i_vol, *hf_i_mail, *hf_i_state, *hf_i_title, *hf_i_artist;

static void hf_idle(void)
{
    lv_obj_t *win = st_box(s_idle, 30, 92, 300, 120, c_glass(), 14);
    lv_obj_set_style_border_width(win, 2, 0);
    lv_obj_set_style_border_color(win, c_line(), 0);
    hf_i_seg = seg_new(win, 24, 18, 5, 42, 80, 10, NULL);
    SEG(hf_i_seg)->ghost_c = c_gtrack();
    hf_i_vol = hf_c(s_idle, HF24, C_AMBER, 130, 70, 0);
    hf_i_mail = hf_c(s_idle, HF24, C_MAIL, 230, 70, 0);
    hf_i_state = hf_c(s_idle, HF18, C_GREEN, 180, 234, 0);
    hf_i_title = hf_c(s_idle, HF24, C_TEXT, 180, 260, 260);
    hf_i_artist = hf_c(s_idle, HF18, C_DIM, 180, 284, 210);
    st_idle_icon(126);
}

static void hf_idle_render(void)
{
    if (!hf_i_seg) return;
    seg_set(hf_i_seg, s_time_str, c_gtext());
    if (s_muted) st_text(hf_i_vol, "MUTED");
    else st_textf(hf_i_vol, "VOL %d", s_vol);
    hf_unread(hf_i_mail);
    bool music = st_music();
    st_text(hf_i_state, s_playing ? LV_SYMBOL_PLAY " PLAY" : music ? LV_SYMBOL_PAUSE " PAUSE" : "");
    st_tcol(hf_i_state, s_playing ? C_GREEN : C_DIM);
    char up[100];
    st_upper(up, sizeof(up), music ? st_track() : st_idle_line());
    st_text(hf_i_title, up);
    st_upper(up, sizeof(up), music ? s_artist_str : "");
    st_text(hf_i_artist, up);
}

// ---------- kit: Keys, Claude, Battery, Queue, toast (#12) ----------
static void hf_k_head(lv_obj_t *p, const char *title, dcol_fn accent)
{
    lv_obj_t *h = hf_c(p, HF24, C_TEXT, 180, 42, 0);
    lv_label_set_text(h, st_upper_tmp(title));
    lv_obj_set_style_text_letter_space(h, 3, 0);
    lv_obj_update_layout(h);
    lv_obj_t *led = plain(p, 8, 8);   // the LED of a push key
    lv_obj_set_style_radius(led, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(led, LV_OPA_COVER, 0);
    dc_bg(led, accent);
    lv_obj_align_to(led, h, LV_ALIGN_OUT_LEFT_MID, -10, -1);
}
static void hf_k_row(lv_obj_t *r, lv_color_t accent)
{
    lv_obj_set_style_bg_color(r, C_SURF, 0);
    lv_obj_set_style_bg_opa(r, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(r, 14, 0);
    lv_obj_set_style_border_width(r, 2, 0);
    lv_obj_set_style_border_color(r, C_TRACK, 0);
    lv_obj_set_style_pad_hor(r, 16, 0);
}
static void hf_k_key(lv_obj_t *b)   // push key: square, darker bottom edge, moves down when pressed
{
    lv_obj_set_style_radius(b, 10, 0);
    lv_obj_set_style_bg_color(b, C_SURF2, 0);
    lv_obj_set_style_border_side(b, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(b, 4, 0);
    lv_obj_set_style_border_color(b, lv_color_black(), 0);
    lv_obj_set_style_border_opa(b, LV_OPA_40, 0);
    lv_obj_set_style_translate_y(b, 2, LV_STATE_PRESSED);
}
static const st_kit_t hf_kit = {
    .head = hf_k_head, .list_y = 58, .list_w = 292, .list_h = 246, .row_gap = 8, .row_pad = 5, .row = hf_k_row,
    .f1 = HF24, .f2 = HF18, .upper = true, .bar_h = 8, .bar_r = 0, .radius = 14, .key = hf_k_key,
};

#define ST_HIFI {.name = "Hi-Fi", .blurb = "80s stereo: 7-segment digits, push keys", \
    .home = hf_home, .home_render = hf_home_render, .system = hf_system, .system_render = hf_system_render, \
    .inbox = hf_inbox, .feed_item = hf_feed_item, .overlay = hf_overlay, .overlay_render = hf_overlay_render, \
    .game = hf_game, .game_render = hf_game_render, .idle = hf_idle, .idle_render = hf_idle_render, .kit = &hf_kit}
