// Dot Matrix (v1): everything is made of dots. The cover is a halftone band on top, volume a two-row
// dot meter, System dot columns. Doto (round dot digits, numbers only) + Space Mono.

#define DM16 (&st_dm_txt_16)
#define DM14 (&st_dm_txt_14)

// Label centred on (cx, cy); w > 0: one line of that width, "…" when longer.
static lv_obj_t *dm_at(lv_obj_t *p, const lv_font_t *f, lv_color_t c, int cx, int cy, int w)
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

// Round button: filled (main) or a ring of dots.
static lv_obj_t *dm_btn(lv_obj_t *p, int cx, int cy, int d, bool main, const char *sym, const char *id, bool game)
{
    lv_obj_t *b = st_key(p, cx - d / 2, cy - d / 2, d, d, LV_RADIUS_CIRCLE, main ? C_TEXT : C_BG, main ? C_BG : C_TEXT, DM16,
                         sym, id, game);
    if (!main) {
        lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
        lv_obj_t *ring = marks_new(b, 0, 0, d, d, 4, 4, 2, c_text, c_text);
        marks_ring(ring, 16, d / 2, d / 2, d / 2 - 2, 0, 360);
        marks_set(ring, 16);
        lv_obj_move_to_index(ring, 0);
    }
    return b;
}

static lv_obj_t *dm_pill(lv_obj_t *p, int cx, int cy, int w, int h, lv_obj_t **lbl)
{
    lv_obj_t *t = st_box(p, cx - w / 2, cy - h / 2, w, h, C_MAIL, h / 2);
    *lbl = label(t, DM14, C_TEXT, "");
    dc_text(*lbl, c_onmail);
    lv_obj_center(*lbl);
    return t;
}

// Volume meter: two rows of dots, lit from the left.
static lv_obj_t *dm_meter(lv_obj_t *p, int y, int n, int size, dcol_fn on)
{
    int gap = 10, w = (n - 1) * gap + size;
    lv_obj_t *m = marks_new(p, 180 - w / 2, y - size / 2, w, gap + size, size, size, LV_RADIUS_CIRCLE, on, c_track);
    // Columns light together: mark order is top/bottom of column 0, then column 1...
    for (int i = 0; i < n; i++) {
        marks_add(m, i * gap, 0);
        marks_add(m, i * gap, gap);
    }
    return m;
}
static void dm_meter_set(lv_obj_t *m, int v)
{
    int n = MK(m)->n / 2;
    marks_set(m, 2 * ((n * v + 50) / 100));
}

// Halftone + fade mask laid over the cover band: an A8 image drawn in the background colour.
static lv_draw_buf_t *s_dm_mask;
static lv_obj_t *dm_halftone(lv_obj_t *p, int w, int h, int fade)
{
    if (!s_dm_mask) {
        s_dm_mask = lv_draw_buf_create(w, h, LV_COLOR_FORMAT_A8, LV_STRIDE_AUTO);
        LV_ASSERT_MALLOC(s_dm_mask);
        for (int y = 0; y < h; y++) {
            uint8_t *row = s_dm_mask->data + y * s_dm_mask->header.stride;
            int f = y < h - fade ? 0 : 255 * (y - (h - fade)) / fade;   // fade to the background
            for (int x = 0; x < w; x++) {
                int dx = x % 6 * 2 - 5, dy = y % 6 * 2 - 5;   // distance from the cell centre, doubled
                int hole = dx * dx + dy * dy <= 30 ? 0 : 255;  // dot radius ~2.7 px of a 6 px cell
                row[x] = (uint8_t)LV_MAX(hole, f);
            }
        }
    }
    lv_obj_t *img = lv_image_create(p);
    lv_image_set_src(img, s_dm_mask);
    lv_obj_set_pos(img, 0, 0);
    lv_obj_set_style_image_recolor_opa(img, LV_OPA_COVER, 0);
    dc(img, LV_STYLE_IMAGE_RECOLOR, 0, c_bg);
    lv_obj_remove_flag(img, LV_OBJ_FLAG_CLICKABLE);
    return img;
}

// ---------- Home ----------
static lv_obj_t *dm_band, *dm_time, *dm_mail_pill, *dm_mail, *dm_vol, *dm_vol_cap, *dm_state, *dm_meter_o, *dm_title,
    *dm_artist, *dm_play;

static bool dm_has_art(void) { return s_art_img && !lv_obj_has_flag(s_art_img, LV_OBJ_FLAG_HIDDEN); }

static void dm_home(lv_obj_t *page)
{
    dm_band = st_art(page, 0, 0, 360, 140, false);
    lv_obj_set_style_bg_opa(dm_band, LV_OPA_TRANSP, 0);
    dm_halftone(dm_band, 360, 140, 82);
    dm_time = dm_at(page, DM16, C_DIM, 150, 44, 0);
    lv_obj_set_style_pad_hor(dm_time, 6, 0);   // over the cover it gets a backing (see dm_home_render)
    lv_obj_set_style_radius(dm_time, 10, 0);
    dc_bg(dm_time, c_bg);
    dm_mail_pill = dm_pill(page, 235, 43, 50, 26, &dm_mail);
    dm_vol = dm_at(page, &st_dm_num_84, C_TEXT, 122, 158, 0);
    dm_vol_cap = dm_at(page, DM16, C_DIM, 232, 140, 0);
    lv_obj_set_style_text_letter_space(dm_vol_cap, 2, 0);
    dm_state = dm_at(page, DM14, C_GREEN, 240, 164, 110);
    dm_meter_o = dm_meter(page, 206, 24, 7, c_vol);
    dm_title = dm_at(page, DM16, C_TEXT, 180, 242, 236);
    dm_artist = dm_at(page, DM14, C_DIM, 180, 264, 210);
    dm_btn(page, 122, 302, 46, false, LV_SYMBOL_PREV, "prev", false);
    dm_play = lv_obj_get_child(dm_btn(page, 180, 302, 52, true, LV_SYMBOL_PAUSE, "playpause", false), 0);
    dm_btn(page, 238, 302, 46, false, LV_SYMBOL_NEXT, "next", false);
    st_tap(page, 60, 110, 130, 90, "mute");
    build_bright_chip(page, 70);
}

static lv_obj_t *dm_in_count_pill, *dm_in_count;

static void dm_home_render(void)
{
    if (!dm_vol) return;
    bool turning = st_turning(), art = dm_has_art();
    st_text(dm_time, s_time_str);
    // Over the halftone the clock sits on a backing in the background colour: light text on a light
    // palette's band (or dark text on a dark one) is unreadable without it.
    st_tcol(dm_time, art ? C_TEXT : C_DIM);
    lv_opa_t to = art ? LV_OPA_70 : LV_OPA_TRANSP;
    if (lv_obj_get_style_bg_opa(dm_time, 0) != to) lv_obj_set_style_bg_opa(dm_time, to, 0);
    st_textf(dm_mail, LV_SYMBOL_ENVELOPE "%d", LV_MIN(s_unread, 99));
    st_hide(dm_mail_pill, !s_unread);
    st_textf(dm_vol, "%d", s_vol);
    st_tcol(dm_vol, s_muted ? C_DIM : turning ? C_AMBER : C_TEXT);
    st_text(dm_vol_cap, s_muted ? "MUTE" : "VOL");
    st_tcol(dm_vol_cap, turning ? C_AMBER : C_DIM);
    st_text(dm_state, st_state(false));
    st_tcol(dm_state, s_playing ? C_GREEN : C_DIM);
    dm_meter_set(dm_meter_o, s_vol);
    lv_obj_invalidate(dm_meter_o);   // muted turns it grey
    st_text(dm_title, st_track());
    st_text(dm_artist, s_artist_str);
    st_text(dm_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (dm_in_count) {
        st_textf(dm_in_count, "%d", LV_MIN(s_unread, 99));
        st_hide(dm_in_count_pill, !s_unread);
    }
}

// ---------- System ----------
static lv_obj_t *dm_s_head, *dm_s_col[GAUGE_MAX], *dm_s_v[GAUGE_MAX], *dm_s_l[GAUGE_MAX], *dm_net;

static void dm_system(lv_obj_t *page)
{
    dm_s_head = dm_at(page, DM14, C_DIM, 180, 46, 220);
    lv_obj_set_style_text_letter_space(dm_s_head, 3, 0);
    for (int k = 0; k < GAUGE_MAX; k++) {
        dm_s_col[k] = marks_new(page, 0, 105, 10, 10 * 13 + 10, 9, 9, LV_RADIUS_CIRCLE, c_text, c_track);
        for (int i = 0; i < 10; i++) marks_add(dm_s_col[k], 0, (9 - i) * 13);   // lit from the bottom
        dm_s_v[k] = dm_at(page, DM16, C_TEXT, 180, 250, 48);
        dm_s_l[k] = dm_at(page, DM14, C_DIM, 180, 272, 48);
    }
    dm_net = dm_at(page, DM14, C_DIM, 180, 302, 230);
    build_bright_chip(page, 70);
}

static void dm_system_render(void)
{
    if (!dm_net) return;
    int n = s_gauge_n ? s_gauge_n : 3;
    for (int k = 0; k < GAUGE_MAX; k++) {
        bool on = k < n;
        st_hide(dm_s_col[k], !on);
        st_hide(dm_s_v[k], !on);
        st_hide(dm_s_l[k], !on);
        if (!on) continue;
        int x = 180 + (2 * k - (n - 1)) * 25;
        if (lv_obj_get_x(dm_s_col[k]) != x - 5) {
            lv_obj_set_x(dm_s_col[k], x - 5);
            lv_obj_align(dm_s_v[k], LV_ALIGN_CENTER, x - 180, 70);
            lv_obj_align(dm_s_l[k], LV_ALIGN_CENTER, x - 180, 92);
        }
        int v = s_gauge_n ? s_gauge_v[k] : 0;
        marks_set(dm_s_col[k], (v + 5) / 10);
        if (s_gauge_n) st_textf(dm_s_v[k], "%d", v);
        else st_text(dm_s_v[k], "--");
        char l[8];
        snprintf(l, sizeof(l), "%.3s", s_gauge_n ? s_gauge_l[k] : (k == 0 ? "CPU" : k == 1 ? "RAM" : "DSK"));
        if (!strcmp(l, "DIS")) strcpy(l, "DSK");
        st_text(dm_s_l[k], l);
    }
    if (s_fps > 0) st_textf(dm_s_head, "SYSTEM · %d FPS", s_fps);
    else st_text(dm_s_head, "SYSTEM");
    st_text(dm_net, *s_net_str ? s_net_str : LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
}

// ---------- Inbox ----------
static void dm_inbox(lv_obj_t *page)
{
    lv_obj_t *h = dm_at(page, DM16, C_TEXT, 166, 52, 0);
    lv_label_set_text(h, "INBOX");
    lv_obj_set_style_text_letter_space(h, 3, 0);
    dm_in_count_pill = dm_pill(page, 238, 52, 34, 24, &dm_in_count);
    st_inbox_status(page, DM14, 60, 70, 240);
    s_inbox_list = feed_create(page, &s_inbox_empty, "No messages yet");
    lv_obj_set_size(s_inbox_list, 268, 232);
    lv_obj_align(s_inbox_list, LV_ALIGN_TOP_MID, 0, 72);
    lv_obj_set_style_pad_row(s_inbox_list, 8, 0);
    lv_obj_set_style_text_font(s_inbox_empty, DM14, 0);
}

static lv_obj_t *dm_feed_item(lv_obj_t *list, const char *title, const char *body, lv_color_t accent)
{
    lv_obj_t *it = lv_obj_create(list);
    lv_obj_remove_style_all(it);
    lv_obj_set_size(it, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_radius(it, 10, 0);
    lv_obj_set_style_border_width(it, 2, 0);
    lv_obj_set_style_border_color(it, C_TRACK, 0);
    lv_obj_set_style_pad_hor(it, 12, 0);
    lv_obj_set_style_pad_ver(it, 8, 0);
    lv_obj_set_style_pad_row(it, 4, 0);
    lv_obj_set_flex_flow(it, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(it, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *row = plain(it, lv_pct(100), lv_font_get_line_height(DM14));
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(row, 8, 0);
    lv_obj_t *dot = plain(row, 9, 9);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(dot, accent, 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    lv_obj_t *t = label(row, DM14, C_DIM, title);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_flex_grow(t, 1);
    lv_obj_t *b = label(it, DM16, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 2 * lv_font_get_line_height(DM16), 0);
    return it;
}

// ---------- approval screen ----------
static lv_obj_t *dm_opt[3], *dm_opt_l[3];

static void dm_overlay(void)
{
    lv_obj_t *ring = marks_new(s_ov, 0, 0, 360, 360, 5, 5, LV_RADIUS_CIRCLE, c_claude, c_claude);
    marks_ring(ring, 60, 180, 180, 172, 0, 360);
    marks_set(ring, 60);
    lv_obj_t *h = dm_at(s_ov, DM16, C_CLAUDE, 180, 50, 0);
    lv_label_set_text(h, "CLAUDE ASKS");
    lv_obj_set_style_text_letter_space(h, 2, 0);
    s_ov_project = dm_at(s_ov, DM14, C_DIM, 180, 74, 220);
    st_ask_body(s_ov, 50, 88, 262, DM14, 3, C_TEXT);
    for (int k = 0; k < 3; k++) {
        dm_opt[k] = st_box(s_ov, 46 + k * 92, 238, 84, 44, C_BG, 22);
        lv_obj_set_style_border_width(dm_opt[k], 2, 0);
        lv_obj_add_flag(dm_opt[k], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(dm_opt[k], 4);
        lv_obj_add_event_cb(dm_opt[k], st_choice_cb, LV_EVENT_CLICKED, (void *)(intptr_t)CHOICE_AT[k]);
        dm_opt_l[k] = label(dm_opt[k], k == 1 ? DM14 : DM16, C_TEXT, "");
        lv_obj_center(dm_opt_l[k]);
    }
    lv_obj_t *hint = dm_at(s_ov, DM14, C_DIM, 180, 300, 0);
    lv_label_set_text(hint, "tap = confirm");
    st_ask_queue(s_ov, DM14, 314);
}

static void dm_overlay_render(void)
{
    if (!s_ask_count || !dm_opt[0]) return;
    st_text(s_ov_project, s_asks[0].project);
    for (int k = 0; k < 3; k++) {
        int c = CHOICE_AT[k];
        bool focus = ASK_FOCUS;
        st_hide(dm_opt[k], focus && k != 1);
        lv_color_t col = focus ? C_ACCENT : st_choice_col(c);
        bool on = focus || c == s_choice;
        st_bgcol(dm_opt[k], on ? col : C_BG);
        lv_obj_set_style_border_color(dm_opt[k], col, 0);
        st_tcol(dm_opt_l[k], on ? on_col(col) : col);
        st_text(dm_opt_l[k], focus ? "FOCUS" : st_choice_name(c, true));
    }
}

// ---------- game face ----------
static lv_obj_t *dm_g_name, *dm_g_mail_pill, *dm_g_mail, *dm_g_fps, *dm_g_ms, *dm_g_load_l[GAME_BARS], *dm_g_load[GAME_BARS],
    *dm_g_temp, *dm_g_title, *dm_g_artist, *dm_g_btn[3], *dm_g_play, *dm_g_meter, *dm_g_vol;

static void dm_game(void)
{
    st_box(s_game, 0, 182, 360, 178, C_SURF, 0);
    lv_obj_t *rule = marks_new(s_game, 2, 180, 356, 3, 3, 3, 1, c_game, c_game);
    marks_grid(rule, 45, 1, 8, 0);
    marks_set(rule, 45);
    dm_g_name = dm_at(s_game, DM14, C_TEXT, 148, 40, 104);   // the top row is short: x 96..200 at y 35
    dc_text(dm_g_name, c_gamehi);
    dm_g_mail_pill = dm_pill(s_game, 238, 40, 48, 24, &dm_g_mail);
    dm_g_fps = dm_at(s_game, &st_dm_num_84, C_GREEN, 134, 90, 0);   // "999" stays off the bezel and the FPS column
    lv_obj_set_style_text_letter_space(dm_g_fps, -4, 0);
    lv_obj_t *fl = st_lbl(s_game, DM14, C_DIM, 220, 66, 0, 0);
    lv_label_set_text(fl, "FPS");
    dm_g_ms = st_lbl(s_game, DM14, C_DIM, 220, 86, 88, LV_TEXT_ALIGN_LEFT);
    static const char *names[GAME_BARS] = {"CPU", "GPU", "RAM"};
    for (int k = 0; k < GAME_BARS; k++) {
        int y = 132 + k * 17;
        dm_g_load_l[k] = st_lbl(s_game, DM14, C_DIM, 74, y - 9, 86, LV_TEXT_ALIGN_LEFT);
        lv_label_set_text(dm_g_load_l[k], names[k]);
        dm_g_load[k] = marks_new(s_game, 166, y - 3, 98, 7, 6, 6, LV_RADIUS_CIRCLE, c_text, c_track);
        marks_grid(dm_g_load[k], 10, 1, 10, 0);
    }
    dm_g_temp = st_lbl(s_game, DM14, C_DIM, 272, 132 + 17 - 9, 40, LV_TEXT_ALIGN_LEFT);
    dm_g_title = dm_at(s_game, DM14, C_TEXT, 180, 204, 236);
    lv_obj_set_style_text_font(dm_g_title, DM16, 0);
    dm_g_artist = dm_at(s_game, DM14, C_DIM, 180, 226, 200);
    static const char *sym[3] = {LV_SYMBOL_PREV, LV_SYMBOL_PAUSE, LV_SYMBOL_NEXT}, *id[3] = {"prev", "playpause", "next"};
    static const int cx[3] = {130, 180, 230}, d[3] = {40, 44, 40};
    for (int k = 0; k < 3; k++) dm_g_btn[k] = dm_btn(s_game, cx[k], 258, d[k], k == 1, sym[k], id[k], true);
    dm_g_play = lv_obj_get_child(dm_g_btn[1], 0);
    dm_g_meter = dm_meter(s_game, 290, 20, 6, c_vol);
    dm_g_vol = dm_at(s_game, DM16, C_AMBER, 180, 318, 0);
}

static void dm_game_render(void)
{
    if (!dm_g_fps) return;
    char b[120];
    st_text(dm_g_name, s_game_name_str);
    st_textf(dm_g_mail, LV_SYMBOL_ENVELOPE "%d", LV_MIN(s_unread, 99));
    st_hide(dm_g_mail_pill, !s_unread);
    bool live = s_game_linked;
    int f = s_game_fps_val;
    if (live) st_textf(dm_g_fps, "%d", f);
    else st_text(dm_g_fps, "--");
    st_tcol(dm_g_fps, live ? st_fps_col(f) : C_DIM);
    st_text(dm_g_ms, live ? s_game_ms_str : "no link");
    for (int k = 0; k < GAME_BARS; k++) {
        int v = s_game_load[k];
        bool ok = live && v >= 0;
        if (ok) st_textf(dm_g_load_l[k], "%s %d", k == 0 ? "CPU" : k == 1 ? "GPU" : "RAM", v);
        else st_text(dm_g_load_l[k], k == 0 ? "CPU --" : k == 1 ? "GPU --" : "RAM --");
        marks_set(dm_g_load[k], ok ? (v + 5) / 10 : 0);
    }
    if (live && s_game_temp > 0) st_textf(dm_g_temp, "%d°", s_game_temp);
    else st_text(dm_g_temp, "");
    bool music = st_music();
    st_hide(dm_g_title, !music);
    st_hide(dm_g_artist, !music);
    for (int k = 0; k < 3; k++) st_hide(dm_g_btn[k], !music);
    st_text(dm_g_title, st_track());
    if (*s_artist_str) snprintf(b, sizeof(b), "%s · %s", st_state(false), s_artist_str);
    else snprintf(b, sizeof(b), "%s", st_state(false));
    st_text(dm_g_artist, b);
    st_text(dm_g_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    dm_meter_set(dm_g_meter, s_vol);
    lv_obj_invalidate(dm_g_meter);
    if (s_muted) st_text(dm_g_vol, "MUTED");
    else st_textf(dm_g_vol, "VOL %d", s_vol);
    st_tcol(dm_g_vol, s_muted ? C_DIM : C_AMBER);
}

// ---------- sleep face ----------
static lv_obj_t *dm_i_vol, *dm_i_mail_pill, *dm_i_mail, *dm_i_clock, *dm_i_state, *dm_i_meter, *dm_i_title, *dm_i_artist;

static void dm_idle(void)
{
    dm_i_vol = dm_at(s_idle, DM16, C_AMBER, 136, 76, 0);
    lv_obj_t *t = st_box(s_idle, 214, 62, 52, 26, C_MAIL, 13);
    dm_i_mail_pill = t;
    dm_i_mail = label(t, DM14, on_col(C_MAIL), "");
    lv_obj_center(dm_i_mail);
    dm_i_clock = dm_at(s_idle, &st_dm_num_84, C_TEXT, 180, 160, 0);
    lv_obj_set_style_text_letter_space(dm_i_clock, 3, 0);
    dm_i_state = dm_at(s_idle, DM14, C_GREEN, 180, 222, 240);
    dm_i_meter = dm_meter(s_idle, 250, 18, 5, NULL);
    MK(dm_i_meter)->on_c = C_AMBER;
    MK(dm_i_meter)->off_c = C_TRACK;
    MK(dm_i_meter)->off = NULL;
    dm_i_title = dm_at(s_idle, DM16, C_TEXT, 180, 288, 236);
    dm_i_artist = dm_at(s_idle, DM14, C_DIM, 180, 310, 180);
    st_idle_icon(150);
}

static void dm_idle_render(void)
{
    if (!dm_i_clock) return;
    if (s_muted) st_text(dm_i_vol, "MUTED");
    else st_textf(dm_i_vol, "VOL %d", s_vol);
    st_textf(dm_i_mail, LV_SYMBOL_ENVELOPE "%d", LV_MIN(s_unread, 99));
    st_hide(dm_i_mail_pill, !s_unread);
    st_text(dm_i_clock, s_time_str);
    bool music = st_music();
    st_text(dm_i_state, music ? st_state(false) : st_idle_line());
    st_tcol(dm_i_state, s_playing ? C_GREEN : C_DIM);
    dm_meter_set(dm_i_meter, s_muted ? 0 : s_vol);
    st_text(dm_i_title, music ? st_track() : "");
    st_text(dm_i_artist, music ? s_artist_str : "");
}

// ---------- kit: Keys, Claude, Battery, Queue, toast (#12) ----------
static void dm_k_head(lv_obj_t *p, const char *title, dcol_fn accent)
{
    lv_obj_t *h = dm_at(p, DM16, C_TEXT, 180, 52, 0);
    lv_label_set_text(h, st_upper_tmp(title));
    lv_obj_set_style_text_letter_space(h, 3, 0);
    lv_obj_update_layout(h);
    lv_obj_t *dot = plain(p, 9, 9);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    dc_bg(dot, accent);
    lv_obj_align_to(dot, h, LV_ALIGN_OUT_LEFT_MID, -8, 0);
}
static void dm_k_row(lv_obj_t *r, lv_color_t accent)   // outlined, as the Inbox
{
    lv_obj_set_style_radius(r, 10, 0);
    lv_obj_set_style_border_width(r, 2, 0);
    lv_obj_set_style_border_color(r, C_TRACK, 0);
}
static void dm_k_key(lv_obj_t *b)   // a ring of dots
{
    lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(b, C_SURF2, LV_STATE_PRESSED);
    lv_obj_t *ring = marks_new(b, 0, 0, 68, 68, 4, 4, 2, c_text, c_text);
    lv_obj_add_flag(ring, LV_OBJ_FLAG_IGNORE_LAYOUT);
    lv_obj_align(ring, LV_ALIGN_CENTER, 0, 0);
    marks_ring(ring, 20, 34, 34, 32, 0, 360);
    marks_set(ring, 20);
    lv_obj_move_to_index(ring, 0);
}
static const st_kit_t dm_kit = {
    .head = dm_k_head, .list_y = 72, .list_w = 268, .list_h = 232, .row_gap = 8, .row_pad = 7, .row = dm_k_row,
    .f1 = DM16, .f2 = DM14, .upper = false, .bar_h = 6, .bar_r = 3, .radius = 10, .key = dm_k_key,
};

#define ST_DOTMATRIX {.name = "Dot Matrix", .blurb = "everything drawn in dots", \
    .home = dm_home, .home_render = dm_home_render, .system = dm_system, .system_render = dm_system_render, \
    .inbox = dm_inbox, .feed_item = dm_feed_item, .overlay = dm_overlay, .overlay_render = dm_overlay_render, \
    .game = dm_game, .game_render = dm_game_render, .idle = dm_idle, .idle_render = dm_idle_render, .kit = &dm_kit}
