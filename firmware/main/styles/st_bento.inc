// Bento (v4): the circle is cut into flat coloured tiles; a tile is a touch target. On the approval
// screen a tap selects a tile and a second tap confirms. Nunito.

#define BT_LBL (&st_bt_lbl_14)
#define BT_TTL (&st_bt_title_18)

static lv_obj_t *bt_tile(lv_obj_t *p, int x, int y, int w, int h, lv_color_t c, int r)
{
    return st_box(p, x, y, w, h, c, r);
}

static lv_obj_t *bt_at(lv_obj_t *p, const lv_font_t *f, lv_color_t c, int x, int y, int w)
{
    return st_lbl(p, f, c, x, y, w, LV_TEXT_ALIGN_LEFT);
}

// "▶ playing · artist": state in green, the artist takes the rest of the line.
static lv_obj_t *bt_state_row(lv_obj_t *p, int x, int y, int w, lv_obj_t **state, lv_obj_t **artist)
{
    lv_obj_t *row = plain(p, w, lv_font_get_line_height(BT_LBL));
    lv_obj_set_pos(row, x, y);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    *state = label(row, BT_LBL, C_GREEN, "");
    *artist = label(row, BT_LBL, C_DIM, "");
    lv_label_set_long_mode(*artist, LV_LABEL_LONG_DOT);
    lv_obj_set_height(*artist, lv_font_get_line_height(BT_LBL));   // one line: "…" instead of wrapping away
    lv_obj_set_flex_grow(*artist, 1);
    return row;
}

static void bt_state_render(lv_obj_t *state, lv_obj_t *artist)
{
    st_text(state, st_state(false));
    st_tcol(state, s_playing ? C_GREEN : C_DIM);
    if (*s_artist_str && *st_state(false)) st_textf(artist, " · %s", s_artist_str);
    else st_text(artist, s_artist_str);
}

static lv_obj_t *bt_key(lv_obj_t *p, int x, int y, int w, int h, int r, bool main, const char *sym, const char *id, bool game)
{
    lv_obj_t *b = st_key(p, x, y, w, h, r, main ? C_TEXT : C_SURF2, main ? C_BG : C_TEXT, BT_TTL, sym, id, game);
    return b;
}

// ---------- Home ----------
static lv_obj_t *bt_in_count_pill, *bt_in_count;
static lv_obj_t *bt_vol_tile, *bt_vol, *bt_vol_cap, *bt_art_tile, *bt_time, *bt_mail_pill, *bt_mail, *bt_title, *bt_hstate,
    *bt_hartist, *bt_play;

static void bt_home(lv_obj_t *page)
{
    bt_vol_tile = bt_tile(page, 46, 58, 131, 102, C_AMBER, 18);
    lv_obj_add_flag(bt_vol_tile, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(bt_vol_tile, btn_event_cb, LV_EVENT_CLICKED, (void *)"mute");
    bt_vol = bt_at(bt_vol_tile, &st_bt_num_48, C_TEXT, 22, 8, 0);
    dc_text(bt_vol, c_onvol);
    bt_vol_cap = bt_at(bt_vol_tile, BT_LBL, C_TEXT, 24, 74, 100);
    dc_text(bt_vol_cap, c_onvol);
    lv_obj_set_style_text_letter_space(bt_vol_cap, 2, 0);
    lv_obj_set_style_text_opa(bt_vol_cap, LV_OPA_80, 0);

    bt_art_tile = st_art(page, 183, 58, 131, 102, false);
    lv_obj_set_style_radius(bt_art_tile, 18, 0);
    lv_obj_set_style_clip_corner(bt_art_tile, true, 0);
    bt_time = bt_at(bt_art_tile, BT_LBL, C_ONART, 14, 76, 0);
    lv_obj_set_style_text_color(bt_time, C_TEXT, 0);
    bt_mail_pill = bt_tile(bt_art_tile, 72, 10, 50, 24, C_MAIL, 12);
    bt_mail = label(bt_mail_pill, BT_LBL, C_TEXT, "");
    dc_text(bt_mail, c_onmail);
    lv_obj_center(bt_mail);

    lv_obj_t *tt = bt_tile(page, 18, 166, 324, 66, C_SURF, 18);
    bt_title = bt_at(tt, BT_TTL, C_TEXT, 30, 9, 264);
    bt_state_row(tt, 30, 37, 264, &bt_hstate, &bt_hartist);
    static const char *sym[3] = {LV_SYMBOL_PREV, LV_SYMBOL_PAUSE, LV_SYMBOL_NEXT}, *id[3] = {"prev", "playpause", "next"};
    for (int k = 0; k < 3; k++) {
        lv_obj_t *b = bt_key(page, 46 + k * 90, 238, 84, 62, 18, k == 1, sym[k], id[k], false);
        if (k == 1) bt_play = lv_obj_get_child(b, 0);
    }
    build_bright_chip(page, 70);
}

static void bt_home_render(void)
{
    if (!bt_vol) return;
    bool turning = st_turning();
    int w = turning ? 268 : 131;
    if (lv_obj_get_width(bt_vol_tile) != w) {
        lv_obj_set_width(bt_vol_tile, w);
        lv_obj_set_style_text_font(bt_vol, turning ? &st_bt_num_68 : &st_bt_num_48, 0);
        lv_obj_set_pos(bt_vol, turning ? 92 : 22, turning ? 2 : 8);
        lv_obj_set_x(bt_vol_cap, turning ? 98 : 24);
    }
    st_hide(bt_art_tile, turning);
    st_textf(bt_vol, "%d", s_vol);
    st_text(bt_vol_cap, s_muted ? "MUTED" : "VOLUME");
    st_bgcol(bt_vol_tile, s_muted ? C_SURF2 : C_AMBER);
    st_text(bt_time, s_time_str);
    // On the cover the clock is light; with no cover it follows the theme.
    st_tcol(bt_time, s_art_img && !lv_obj_has_flag(s_art_img, LV_OBJ_FLAG_HIDDEN) ? C_ONART : C_TEXT);
    char b[16];
    st_unread(b, sizeof(b));
    st_text(bt_mail, b);
    st_hide(bt_mail_pill, !s_unread);
    st_text(bt_title, st_track());
    bt_state_render(bt_hstate, bt_hartist);
    st_text(bt_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (bt_in_count) {
        st_textf(bt_in_count, "%d", LV_MIN(s_unread, 99));
        st_hide(bt_in_count_pill, !s_unread);
    }
}

// ---------- System ----------
static lv_obj_t *bt_s_tile[GAUGE_MAX], *bt_s_fill[GAUGE_MAX], *bt_s_l[GAUGE_MAX], *bt_s_v[GAUGE_MAX], *bt_s_pct[GAUGE_MAX],
    *bt_net;

static void bt_system(lv_obj_t *page)
{
    for (int k = 0; k < GAUGE_MAX; k++) {
        bt_s_tile[k] = bt_tile(page, 0, 0, 127, 112, C_SURF, 18);
        lv_obj_set_style_clip_corner(bt_s_tile[k], true, 0);
        bt_s_fill[k] = bt_tile(bt_s_tile[k], 0, 112, 127, 0, C_SURF2, 0);
        bt_s_l[k] = bt_at(bt_s_tile[k], BT_LBL, C_DIM, 18, 14, 100);
        lv_obj_set_style_text_letter_space(bt_s_l[k], 1, 0);
        bt_s_v[k] = bt_at(bt_s_tile[k], &st_bt_num_48, C_TEXT, 16, 40, 0);
        bt_s_pct[k] = label(bt_s_tile[k], BT_TTL, C_DIM, "%");
    }
    lv_obj_t *nt = bt_tile(page, 90, 296, 180, 30, C_SURF, 12);
    bt_net = label(nt, BT_LBL, C_DIM, "");
    lv_label_set_long_mode(bt_net, LV_LABEL_LONG_DOT);
    lv_obj_set_size(bt_net, 168, lv_font_get_line_height(BT_LBL));   // one line (game: "13.3 ms · 71°C · 9.1 GB")
    lv_obj_set_style_text_align(bt_net, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(bt_net);
    build_bright_chip(page, 70);
}

static void bt_system_render(void)
{
    if (!bt_net) return;
    // Tiles: the gauges, then frame rate while a game reports one.
    int n = s_gauge_n ? s_gauge_n : 3;
    if (n > 3) n = 3;
    int tiles = n + (s_fps > 0);
    for (int k = 0; k < GAUGE_MAX; k++) {
        st_hide(bt_s_tile[k], k >= tiles);
        if (k >= tiles) continue;
        int x = k % 2 ? 183 : 50, y = k < 2 ? 58 : 176;
        if (tiles == 3 && k == 2) x = 116;   // odd one out sits in the middle
        if (lv_obj_get_x(bt_s_tile[k]) != x || lv_obj_get_y(bt_s_tile[k]) != y) lv_obj_set_pos(bt_s_tile[k], x, y);
        bool fps = k == n;
        int v = fps ? LV_MIN(s_fps, 999) : s_gauge_n ? s_gauge_v[k] : 0;
        int fill = fps ? LV_MIN(v * 100 / 144, 100) : v;
        int h = 112 * fill / 100;
        if (lv_obj_get_height(bt_s_fill[k]) != h) {
            lv_obj_set_height(bt_s_fill[k], h);
            lv_obj_set_y(bt_s_fill[k], 112 - h);
        }
        if (fps) st_text(bt_s_l[k], "FPS");
        else if (s_fps > 0 && k == 1 && s_game_temp > 0) st_textf(bt_s_l[k], "%s · %d°", s_gauge_l[k], s_game_temp);
        else st_text(bt_s_l[k], s_gauge_n ? s_gauge_l[k] : (k == 0 ? "CPU" : k == 1 ? "RAM" : "DISK"));
        if (s_gauge_n || fps) st_textf(bt_s_v[k], "%d", v);
        else st_text(bt_s_v[k], "--");
        st_hide(bt_s_pct[k], fps || !s_gauge_n);
        lv_obj_align_to(bt_s_pct[k], bt_s_v[k], LV_ALIGN_OUT_RIGHT_BOTTOM, 2, -14);
    }
    st_text(bt_net, *s_net_str ? s_net_str : LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
}

// ---------- Inbox ----------

static void bt_inbox(lv_obj_t *page)
{
    lv_obj_t *h = bt_tile(page, 98, 30, 164, 42, C_SURF, 21);
    lv_obj_set_flex_flow(h, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(h, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(h, 8, 0);
    label(h, BT_TTL, C_TEXT, "Inbox");
    bt_in_count_pill = plain(h, LV_SIZE_CONTENT, 22);
    lv_obj_set_style_bg_color(bt_in_count_pill, C_MAIL, 0);
    lv_obj_set_style_bg_opa(bt_in_count_pill, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(bt_in_count_pill, 11, 0);
    lv_obj_set_style_pad_hor(bt_in_count_pill, 8, 0);
    bt_in_count = label(bt_in_count_pill, BT_LBL, C_TEXT, "");
    dc_text(bt_in_count, c_onmail);
    lv_obj_center(bt_in_count);
    st_inbox_status(page, BT_LBL, 60, 76, 240);
    s_inbox_list = feed_create(page, &s_inbox_empty, "No messages yet");
    lv_obj_set_size(s_inbox_list, 296, 226);
    lv_obj_align(s_inbox_list, LV_ALIGN_TOP_MID, 0, 76);
    lv_obj_set_style_pad_row(s_inbox_list, 6, 0);
    lv_obj_set_style_text_font(s_inbox_empty, BT_LBL, 0);
}

static lv_obj_t *bt_feed_item(lv_obj_t *list, const char *title, const char *body, lv_color_t accent)
{
    lv_obj_t *it = lv_obj_create(list);
    lv_obj_remove_style_all(it);
    lv_obj_set_size(it, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(it, C_SURF, 0);
    lv_obj_set_style_bg_opa(it, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(it, 18, 0);
    lv_obj_set_style_clip_corner(it, true, 0);
    lv_obj_set_style_border_side(it, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_width(it, 8, 0);
    lv_obj_set_style_border_color(it, accent, 0);
    lv_obj_set_style_pad_left(it, 16, 0);
    lv_obj_set_style_pad_right(it, 16, 0);
    lv_obj_set_style_pad_ver(it, 10, 0);
    lv_obj_set_style_pad_row(it, 2, 0);
    lv_obj_set_flex_flow(it, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(it, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *t = label(it, BT_LBL, C_DIM, title);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_t *b = label(it, BT_TTL, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 2 * lv_font_get_line_height(BT_TTL), 0);
    return it;
}

// ---------- approval screen ----------
static lv_obj_t *bt_opt[3], *bt_opt_ic[3], *bt_opt_l[3];

static void bt_overlay(void)
{
    lv_obj_t *pill = bt_tile(s_ov, 70, 30, 220, 44, C_CLAUDE, 22);
    s_ov_project = label(pill, BT_LBL, C_TEXT, "");
    dc_text(s_ov_project, c_onclaude);
    lv_label_set_long_mode(s_ov_project, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_ov_project, 196, lv_font_get_line_height(BT_LBL));   // one line inside the pill
    lv_obj_set_style_text_align(s_ov_project, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(s_ov_project);
    bt_tile(s_ov, 22, 80, 316, 150, C_SURF, 18);
    st_ask_body(s_ov, 46, 90, 268, BT_LBL, 4, C_TEXT);
    static const int xs[3] = {48, 144, 224}, ws[3] = {90, 74, 90};
    for (int k = 0; k < 3; k++) {
        bt_opt[k] = bt_tile(s_ov, xs[k], 236, ws[k], 58, C_SURF, 18);
        lv_obj_set_style_border_width(bt_opt[k], 2, 0);
        lv_obj_add_flag(bt_opt[k], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(bt_opt[k], 3);
        lv_obj_add_event_cb(bt_opt[k], st_choice_cb, LV_EVENT_CLICKED, (void *)(intptr_t)CHOICE_AT[k]);
        bt_opt_ic[k] = label(bt_opt[k], BT_TTL, C_TEXT, "");
        lv_obj_align(bt_opt_ic[k], LV_ALIGN_TOP_MID, 0, 7);
        bt_opt_l[k] = label(bt_opt[k], BT_LBL, C_TEXT, "");
        lv_obj_align(bt_opt_l[k], LV_ALIGN_BOTTOM_MID, 0, -7);
    }
    lv_obj_t *hint = st_lblc(s_ov, BT_LBL, C_DIM, 0, 302, 200);
    lv_label_set_text(hint, "tap · tap again");
    st_ask_queue(s_ov, BT_LBL, 322);
}

static void bt_overlay_render(void)
{
    if (!s_ask_count || !bt_opt[0]) return;
    st_textf(s_ov_project, "Claude asks · %s", s_asks[0].project);
    static const char *ic[3] = {LV_SYMBOL_OK, ">_", LV_SYMBOL_CLOSE}, *nm[3] = {"Allow", "Term", "Deny"};
    for (int k = 0; k < 3; k++) {
        int c = CHOICE_AT[k];
        bool focus = ASK_FOCUS;
        st_hide(bt_opt[k], focus && k != 1);
        lv_color_t col = focus ? C_ACCENT : st_choice_col(c);
        bool on = focus || c == s_choice;
        st_bgcol(bt_opt[k], on ? col : C_SURF);
        lv_obj_set_style_border_color(bt_opt[k], col, 0);
        lv_obj_set_style_border_opa(bt_opt[k], on ? LV_OPA_TRANSP : LV_OPA_COVER, 0);
        lv_color_t fg = on ? on_col(col) : col;
        st_tcol(bt_opt_ic[k], fg);
        st_tcol(bt_opt_l[k], fg);
        st_text(bt_opt_ic[k], focus ? LV_SYMBOL_EYE_OPEN : ic[k]);
        st_text(bt_opt_l[k], focus ? "Focus" : on ? "tap again" : nm[k]);
    }
}

// ---------- game face ----------
static lv_obj_t *bt_g_fps_tile, *bt_g_fps, *bt_g_ms, *bt_g_val[GAME_BARS], *bt_g_strip, *bt_g_track, *bt_g_title, *bt_g_state,
    *bt_g_vol_tile, *bt_g_vol, *bt_g_vbar, *bt_g_keys[3], *bt_g_play;

static void bt_game(void)
{
    bt_g_fps_tile = bt_tile(s_game, 46, 52, 152, 116, C_GREEN, 18);   // "999" ends near x 185
    bt_g_fps = bt_at(bt_g_fps_tile, &st_bt_num_68, C_TEXT, 18, 8, 0);
    bt_g_ms = bt_at(bt_g_fps_tile, BT_LBL, C_TEXT, 20, 86, 122);
    static const char *names[GAME_BARS] = {"CPU", "GPU", "RAM"};
    for (int k = 0; k < GAME_BARS; k++) {
        lv_obj_t *t = bt_tile(s_game, 202, 58 + k * 38, 108, 34, C_SURF, 10);
        lv_label_set_text(bt_at(t, BT_LBL, C_DIM, 10, 8, 0), names[k]);
        bt_g_val[k] = bt_at(t, BT_LBL, C_TEXT, 46, 8, 60);   // "100·105°" fits
    }
    bt_g_strip = st_lblc(s_game, BT_LBL, C_TEXT, 0, 174, 260);
    dc_text(bt_g_strip, c_gamehi);
    lv_obj_set_style_text_letter_space(bt_g_strip, 1, 0);
    bt_g_track = bt_tile(s_game, 26, 196, 308, 54, C_SURF, 18);
    bt_g_title = bt_at(bt_g_track, BT_TTL, C_TEXT, 24, 6, 262);
    bt_g_state = bt_at(bt_g_track, BT_LBL, C_GREEN, 24, 30, 200);
    bt_g_vol_tile = bt_tile(s_game, 56, 256, 104, 50, C_AMBER, 18);
    bt_g_vol = bt_at(bt_g_vol_tile, BT_TTL, C_TEXT, 16, 13, 0);
    dc_text(bt_g_vol, c_onvol);
    bt_g_vbar = st_bar(bt_g_vol_tile, 110, 21, 118, 8, C_AMBER, C_TEXT, 4);
    dc(bt_g_vbar, LV_STYLE_BG_COLOR, LV_PART_INDICATOR, c_onvol);
    lv_obj_set_style_bg_opa(bt_g_vbar, LV_OPA_30, LV_PART_MAIN);
    lv_obj_set_style_bg_color(bt_g_vbar, lv_color_black(), LV_PART_MAIN);
    static const char *sym[3] = {LV_SYMBOL_PREV, LV_SYMBOL_PAUSE, LV_SYMBOL_NEXT}, *id[3] = {"prev", "playpause", "next"};
    for (int k = 0; k < 3; k++) bt_g_keys[k] = bt_key(s_game, 166 + k * 46, 256, 40, 50, 12, k == 1, sym[k], id[k], true);
    bt_g_play = lv_obj_get_child(bt_g_keys[1], 0);
    s_game_hint = st_lblc(s_game, BT_LBL, C_DIM, 0, 314, 160);
    lv_label_set_text(s_game_hint, LV_SYMBOL_DOWN " pages");
}

static void bt_game_render(void)
{
    if (!bt_g_fps) return;
    bool live = s_game_linked;
    int f = s_game_fps_val;
    lv_color_t fc = live ? st_fps_col(f) : C_SURF2;
    st_bgcol(bt_g_fps_tile, fc);
    st_tcol(bt_g_fps, on_col(fc));
    st_tcol(bt_g_ms, on_col(fc));
    if (live) st_textf(bt_g_fps, "%d", f);
    else st_text(bt_g_fps, "--");
    if (live) st_textf(bt_g_ms, "FPS · %s", s_game_ms_str);
    else st_text(bt_g_ms, "no link");
    char b[48], up[40];
    for (int k = 0; k < GAME_BARS; k++) {
        if (k == 1 && s_game_linked && s_game_load[1] >= 0 && s_game_temp > 0)
            st_textf(bt_g_val[k], "%d·%d°", s_game_load[1], s_game_temp);   // the tile is narrow
        else {
            st_load(b, sizeof(b), k, true);
            st_text(bt_g_val[k], b);
        }
    }
    st_upper(up, sizeof(up), s_game_name_str);
    if (s_unread) st_textf(bt_g_strip, "%s · " LV_SYMBOL_ENVELOPE " %d", up, LV_MIN(s_unread, 99));
    else st_text(bt_g_strip, up);
    bool music = st_music();
    st_hide(bt_g_track, !music);
    st_text(bt_g_title, st_track());
    st_text(bt_g_state, st_state(false));
    st_tcol(bt_g_state, s_playing ? C_GREEN : C_DIM);
    bool wide = s_game_turning || !music;
    int w = wide ? 248 : 104;
    if (lv_obj_get_width(bt_g_vol_tile) != w) lv_obj_set_width(bt_g_vol_tile, w);
    st_hide(bt_g_vbar, !wide);
    for (int k = 0; k < 3; k++) st_hide(bt_g_keys[k], wide);
    st_bar_set(bt_g_vbar, s_vol);
    if (s_muted) st_text(bt_g_vol, "MUTED");
    else st_textf(bt_g_vol, "VOL %d", s_vol);
    st_bgcol(bt_g_vol_tile, s_muted ? C_SURF2 : C_AMBER);
    st_text(bt_g_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
}

// ---------- sleep face ----------
static lv_obj_t *bt_i_clock, *bt_i_title, *bt_i_state, *bt_i_vol, *bt_i_mail_tile, *bt_i_mail;

static void bt_idle(void)
{
    lv_obj_t *ct = bt_tile(s_idle, 46, 62, 268, 124, C_SURF, 18);
    bt_i_clock = label(ct, &st_bt_num_88, C_TEXT, "");
    lv_obj_align(bt_i_clock, LV_ALIGN_CENTER, 0, 0);
    lv_obj_t *tt = bt_tile(s_idle, 22, 192, 316, 66, C_SURF, 18);
    bt_i_title = bt_at(tt, BT_TTL, C_TEXT, 26, 9, 264);
    bt_i_state = bt_at(tt, BT_LBL, C_GREEN, 26, 37, 264);
    lv_obj_t *vt = bt_tile(s_idle, 70, 264, 106, 40, C_AMBER, 14);
    bt_i_vol = label(vt, BT_TTL, on_col(C_AMBER), "");
    lv_obj_center(bt_i_vol);
    bt_i_mail_tile = bt_tile(s_idle, 184, 264, 106, 40, C_MAIL, 14);
    bt_i_mail = label(bt_i_mail_tile, BT_TTL, on_col(C_MAIL), "");
    lv_obj_center(bt_i_mail);
    st_idle_icon(96);
}

static void bt_idle_render(void)
{
    if (!bt_i_clock) return;
    st_text(bt_i_clock, s_time_str);
    bool music = st_music();
    st_text(bt_i_title, music ? st_track() : st_idle_line());
    if (music && *s_artist_str) st_textf(bt_i_state, "%s · %s", st_state(false), s_artist_str);
    else st_text(bt_i_state, music ? st_state(false) : "");
    st_tcol(bt_i_state, s_playing ? C_GREEN : C_DIM);
    if (s_muted) st_text(bt_i_vol, "MUTED");
    else st_textf(bt_i_vol, "VOL %d", s_vol);
    char b[16];
    st_unread(b, sizeof(b));
    st_text(bt_i_mail, b);
    st_hide(bt_i_mail_tile, !s_unread);
    lv_obj_t *vt = lv_obj_get_parent(bt_i_vol);
    int x = s_unread ? 70 : 127;   // alone, the volume tile sits in the middle
    if (lv_obj_get_x(vt) != x) lv_obj_set_x(vt, x);
}

// ---------- kit: Keys, Claude, Battery, Queue, toast (#12) ----------
static void bt_k_head(lv_obj_t *p, const char *title, dcol_fn accent)
{
    lv_obj_t *h = bt_tile(p, 98, 30, 164, 42, C_SURF, 21);
    lv_obj_set_flex_flow(h, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(h, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(h, 8, 0);
    lv_obj_t *dot = plain(h, 12, 12);
    lv_obj_set_style_radius(dot, 6, 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    dc_bg(dot, accent);
    label(h, BT_TTL, C_TEXT, title);
}
static void bt_k_row(lv_obj_t *r, lv_color_t accent)   // tile with the accent down its left edge
{
    lv_obj_set_style_bg_color(r, C_SURF, 0);
    lv_obj_set_style_bg_opa(r, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(r, 18, 0);
    lv_obj_set_style_clip_corner(r, true, 0);
    lv_obj_set_style_border_side(r, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_width(r, 8, 0);
    lv_obj_set_style_border_color(r, accent, 0);
    lv_obj_set_style_pad_hor(r, 14, 0);
}
static void bt_k_key(lv_obj_t *b) { lv_obj_set_style_radius(b, 22, 0); }   // flat tile
static const st_kit_t bt_kit = {
    .head = bt_k_head, .list_y = 76, .list_w = 296, .list_h = 226, .row_gap = 6, .row_pad = 8, .row = bt_k_row,
    .f1 = BT_TTL, .f2 = BT_LBL, .upper = false, .bar_h = 8, .bar_r = 4, .radius = 18, .key = bt_k_key,
};

#define ST_BENTO {.name = "Bento", .blurb = "flat colour tiles, every tile a button", \
    .home = bt_home, .home_render = bt_home_render, .system = bt_system, .system_render = bt_system_render, \
    .inbox = bt_inbox, .feed_item = bt_feed_item, .overlay = bt_overlay, .overlay_render = bt_overlay_render, \
    .game = bt_game, .game_render = bt_game_render, .idle = bt_idle, .idle_render = bt_idle_render, .kit = &bt_kit}
