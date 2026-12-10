// Headline (v3, "Manşet"): no rings. Huge condensed numbers, horizontal rules, word keys,
// a full-width volume bar and full-width approval rows. Barlow / Barlow Condensed.

#define HL_LBL (&st_hl_lbl_14)
#define HL_SUB (&st_hl_sub_15)
#define HL_TXT (&st_hl_txt_18)

// Outlined word key (PREV / PAUSE / NEXT).
static lv_obj_t *hl_key(lv_obj_t *p, int x, int y, int w, int h, const char *text, const char *id, bool game)
{
    lv_obj_t *b = st_key(p, x, y, w, h, 0, C_BG, C_TEXT, HL_LBL, text, id, game);
    lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(b, C_SURF2, LV_STATE_PRESSED);
    lv_obj_set_style_border_width(b, 2, 0);
    dc(b, LV_STYLE_BORDER_COLOR, 0, c_line);
    lv_obj_set_style_text_letter_space(lv_obj_get_child(b, 0), 1, 0);
    return b;
}

static lv_obj_t *hl_head(lv_obj_t *p, const char *text, int x, int y)
{
    lv_obj_t *l = st_lbl(p, HL_LBL, C_TEXT, x, y, 0, 0);
    lv_label_set_text(l, text);
    lv_obj_set_style_text_letter_space(l, 2, 0);
    return l;
}

// ---------- Home ----------
static lv_obj_t *hl_inbox_new;
static lv_obj_t *hl_mail, *hl_time, *hl_art, *hl_turn_hint, *hl_vol, *hl_vol_unit, *hl_state, *hl_bar, *hl_title,
    *hl_artist, *hl_play;

static void hl_home(lv_obj_t *page)
{
    st_rule(page, 66, 0, 360);
    st_rule(page, 228, 0, 360);
    st_rule(page, 278, 0, 360);
    hl_head(page, "HOME", 74, 42);
    hl_mail = st_lbl(page, HL_LBL, C_MAIL, 150, 42, 70, LV_TEXT_ALIGN_LEFT);
    hl_time = st_lbl(page, HL_LBL, C_DIM, 240, 42, 0, 0);
    hl_art = st_art(page, 214, 78, 98, 98, false);
    hl_turn_hint = st_lbl(page, HL_SUB, C_DIM, 214, 100, 0, 0);
    lv_label_set_text(hl_turn_hint, "turn to\nset volume");
    hl_vol = st_lbl(page, &st_hl_num_128, C_TEXT, 50, 70, 0, 0);
    lv_obj_set_style_text_letter_space(hl_vol, -3, 0);
    hl_vol_unit = st_lbl(page, HL_LBL, C_DIM, 54, 190, 150, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_letter_space(hl_vol_unit, 2, 0);
    hl_state = st_lbl(page, HL_LBL, C_GREEN, 214, 188, 110, LV_TEXT_ALIGN_LEFT);
    hl_bar = st_bar(page, 20, 210, 320, 8, C_TRACK, C_AMBER, 0);
    hl_title = st_lbl(page, HL_TXT, C_TEXT, 50, 233, 260, LV_TEXT_ALIGN_LEFT);
    hl_artist = st_lbl(page, HL_SUB, C_DIM, 56, 255, 230, LV_TEXT_ALIGN_LEFT);
    hl_key(page, 74, 284, 66, 34, "PREV", "prev", false);
    hl_play = lv_obj_get_child(hl_key(page, 146, 284, 66, 34, "PAUSE", "playpause", false), 0);
    hl_key(page, 218, 284, 66, 34, "NEXT", "next", false);
    st_tap(page, 40, 70, 170, 140, "mute");   // the big number mutes, as Halo's centre does
    build_bright_chip(page, 70);
}

static void hl_home_render(void)
{
    if (!hl_vol) return;
    bool turning = st_turning();
    char b[24];
    st_unread(b, sizeof(b));
    st_text(hl_mail, b);
    st_text(hl_time, s_time_str);
    st_textf(hl_vol, "%d", s_vol);
    st_tcol(hl_vol, s_muted ? C_DIM : turning ? C_AMBER : C_TEXT);
    st_text(hl_vol_unit, s_muted ? "MUTED" : "VOL %");
    st_hide(hl_art, turning);
    st_hide(hl_turn_hint, !turning);
    st_text(hl_state, st_state(true));
    st_tcol(hl_state, s_playing ? C_GREEN : C_DIM);
    st_bar_set(hl_bar, s_vol);
    if (lv_obj_get_height(hl_bar) != (turning ? 12 : 8)) lv_obj_set_height(hl_bar, turning ? 12 : 8);
    lv_color_t ind = s_muted ? C_DIM : C_AMBER;
    if (!lv_color_eq(lv_obj_get_style_bg_color(hl_bar, LV_PART_INDICATOR), ind))
        lv_obj_set_style_bg_color(hl_bar, ind, LV_PART_INDICATOR);
    st_text(hl_title, st_track());
    st_text(hl_artist, s_artist_str);
    st_text(hl_play, s_playing ? "PAUSE" : "PLAY");
    if (hl_inbox_new) {
        if (s_unread) st_textf(hl_inbox_new, "%d NEW", s_unread);
        else st_text(hl_inbox_new, "");
    }
}

// ---------- System ----------
static lv_obj_t *hl_sys_head, *hl_row[GAUGE_MAX], *hl_row_l[GAUGE_MAX], *hl_row_v[GAUGE_MAX], *hl_row_bar[GAUGE_MAX],
    *hl_net, *hl_row_rule[GAUGE_MAX], *hl_top_rule;

static void hl_system(lv_obj_t *page)
{
    hl_sys_head = hl_head(page, "SYSTEM", 74, 42);
    lv_obj_set_width(hl_sys_head, 220);
    lv_label_set_long_mode(hl_sys_head, LV_LABEL_LONG_DOT);
    st_rule(page, 66, 0, 360);
    hl_top_rule = st_rule(page, 66, 0, 360);   // sits on the first row's top edge when fewer than 3 rows
    for (int k = 0; k < GAUGE_MAX; k++) {
        hl_row[k] = plain(page, 360, 64);
        hl_row_l[k] = st_lbl(hl_row[k], HL_LBL, C_DIM, 40, 10, 150, LV_TEXT_ALIGN_LEFT);
        lv_obj_set_style_text_letter_space(hl_row_l[k], 2, 0);
        hl_row_v[k] = st_lbl(hl_row[k], &st_hl_num_60, C_TEXT, 204, 4, 116, LV_TEXT_ALIGN_RIGHT);
        hl_row_bar[k] = st_bar(hl_row[k], 40, 34, 150, 6, C_TRACK, C_TEXT, 0);
        hl_row_rule[k] = st_rule(hl_row[k], 54, 0, 360);
    }
    hl_net = st_lblc(page, HL_SUB, C_DIM, 0, 298, 210);
    build_bright_chip(page, 70);
}

static void hl_system_render(void)
{
    if (!hl_net) return;
    int n = s_gauge_n ? s_gauge_n : 3;
    // Rows tile the space under the header rule edge to edge (equal height, a rule under each), so the
    // block never floats. 3 rows: 64 px each from the header rule; fewer rows centre; four close up so
    // their corners stay off the bezel.
    int pitch = n >= GAUGE_MAX ? 52 : 64;
    int y0 = n >= 3 ? (n == 3 ? 68 : 76) : 68 + (3 - n) * 32;
    if (lv_obj_get_y(hl_top_rule) != y0 - 2) lv_obj_set_y(hl_top_rule, y0 - 2);
    for (int k = 0; k < GAUGE_MAX; k++) {
        st_hide(hl_row[k], k >= n);
        if (k >= n) continue;
        if (lv_obj_get_y(hl_row[k]) != y0 + k * pitch) lv_obj_set_y(hl_row[k], y0 + k * pitch);
        lv_obj_set_height(hl_row[k], pitch);
        lv_obj_set_y(hl_row_rule[k], pitch - 2);
        lv_obj_set_y(hl_row_v[k], (pitch - 43) / 2);
        lv_obj_set_y(hl_row_l[k], pitch / 2 - 22);
        lv_obj_set_y(hl_row_bar[k], pitch / 2 + 6);
        char up[16];
        st_upper(up, sizeof(up), s_gauge_n ? s_gauge_l[k] : (k == 0 ? "cpu" : k == 1 ? "ram" : "disk"));
        if (k == 1 && s_fps > 0 && s_game_temp > 0) st_textf(hl_row_l[k], "%s · %d°C", up, s_game_temp);
        else st_text(hl_row_l[k], up);
        if (s_gauge_n) st_textf(hl_row_v[k], "%d", s_gauge_v[k]);
        else st_text(hl_row_v[k], "--");
        st_bar_set(hl_row_bar[k], s_gauge_n ? s_gauge_v[k] : 0);
    }
    if (s_fps > 0) st_textf(hl_sys_head, "SYSTEM · %d FPS", s_fps);
    else st_text(hl_sys_head, "SYSTEM");
    st_text(hl_net, *s_net_str ? s_net_str : LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
}

// ---------- Inbox ----------

static void hl_inbox(lv_obj_t *page)
{
    hl_head(page, "INBOX", 74, 42);
    hl_inbox_new = st_lbl(page, HL_LBL, C_MAIL, 140, 42, 120, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_letter_space(hl_inbox_new, 2, 0);
    st_rule(page, 66, 0, 360);
    st_inbox_status(page, HL_LBL, 74, 70, 220);
    s_inbox_list = feed_create(page, &s_inbox_empty, "No messages yet");
    lv_obj_set_size(s_inbox_list, 290, 236);
    lv_obj_align(s_inbox_list, LV_ALIGN_TOP_MID, 0, 70);
    lv_obj_set_style_pad_row(s_inbox_list, 0, 0);
    lv_obj_set_style_text_font(s_inbox_empty, HL_SUB, 0);
}

static lv_obj_t *hl_feed_item(lv_obj_t *list, const char *title, const char *body, lv_color_t accent)
{
    // Row under a rule; inside it the accent bar runs down the left of source + message.
    lv_obj_t *it = lv_obj_create(list);
    lv_obj_remove_style_all(it);
    lv_obj_set_size(it, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_pad_ver(it, 8, 0);
    lv_obj_set_style_border_side(it, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(it, 2, 0);
    lv_obj_set_style_border_color(it, C_TRACK, 0);
    lv_obj_remove_flag(it, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *col = lv_obj_create(it);
    lv_obj_remove_style_all(col);
    lv_obj_set_size(col, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_side(col, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_width(col, 6, 0);
    lv_obj_set_style_border_color(col, accent, 0);
    lv_obj_set_style_pad_left(col, 12, 0);
    lv_obj_set_style_pad_row(col, 2, 0);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(col, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(col, LV_OBJ_FLAG_CLICKABLE);
    char up[96];
    st_upper(up, sizeof(up), title);
    lv_obj_t *t = label(col, HL_LBL, C_DIM, up);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_set_style_text_letter_space(t, 1, 0);
    lv_obj_t *b = label(col, &st_hl_title_26, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 2 * lv_font_get_line_height(&st_hl_title_26), 0);
    return it;
}

// ---------- approval screen ----------
static lv_obj_t *hl_ask_title, *hl_opt[3], *hl_opt_l[3];

static void hl_overlay(void)
{
    lv_obj_t *band = st_box(s_ov, 0, 30, 360, 44, C_CLAUDE, 0);
    hl_ask_title = label(band, HL_TXT, C_TEXT, "CLAUDE ASKS");
    dc_text(hl_ask_title, c_onclaude);
    lv_obj_set_style_text_letter_space(hl_ask_title, 3, 0);
    lv_obj_align(hl_ask_title, LV_ALIGN_CENTER, 0, 2);
    s_ov_project = st_lbl(s_ov, HL_LBL, C_DIM, 50, 80, 262, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_letter_space(s_ov_project, 2, 0);
    st_ask_body(s_ov, 46, 100, 270, HL_SUB, 3, C_TEXT);
    for (int k = 0; k < 3; k++) {
        int y = 222 + k * 32;
        st_rule(s_ov, y, 0, 360);
        hl_opt[k] = st_box(s_ov, 0, y + 2, 360, 30, C_BG, 0);
        lv_obj_add_flag(hl_opt[k], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_add_event_cb(hl_opt[k], st_choice_cb, LV_EVENT_CLICKED, (void *)(intptr_t)CHOICE_AT[k]);
        hl_opt_l[k] = label(hl_opt[k], HL_TXT, C_TEXT, "");
        lv_obj_set_style_text_letter_space(hl_opt_l[k], 3, 0);
        lv_obj_align(hl_opt_l[k], LV_ALIGN_LEFT_MID, 84, 1);
    }
    st_rule(s_ov, 318, 0, 360);
    st_ask_queue(s_ov, HL_LBL, 322);
}

static void hl_overlay_render(void)
{
    if (!s_ask_count || !hl_opt[0]) return;
    char up[80];
    st_upper(up, sizeof(up), s_asks[0].project);
    st_textf(s_ov_project, "PROJECT · %s", up);
    st_text(hl_ask_title, ASK_FOCUS ? "CLAUDE ASKS YOU" : "CLAUDE ASKS");
    for (int k = 0; k < 3; k++) {
        int c = CHOICE_AT[k];
        bool on = ASK_FOCUS ? k == 0 : c == s_choice;
        st_hide(hl_opt[k], ASK_FOCUS && k > 0);
        lv_color_t col = ASK_FOCUS ? C_ACCENT : st_choice_col(c);
        st_bgcol(hl_opt[k], on ? col : C_BG);
        st_tcol(hl_opt_l[k], on ? on_col(col) : col);
        st_textf(hl_opt_l[k], "%s%s", ASK_FOCUS ? "FOCUS" : st_choice_name(c, true), on ? "  · TAP" : "");
    }
}

// ---------- game face ----------
static lv_obj_t *hl_g_name, *hl_g_mail, *hl_g_fps, *hl_g_word, *hl_g_ms, *hl_g_val[GAME_BARS], *hl_g_title, *hl_g_state,
    *hl_g_bar, *hl_g_vol, *hl_g_keys[3], *hl_g_play;

static void hl_game(void)
{
    st_box(s_game, 0, 182, 360, 178, C_SURF, 0);
    st_box(s_game, 0, 181, 360, 3, C_GAME, 0);
    hl_g_name = st_lbl(s_game, HL_LBL, C_TEXT, 92, 40, 116, LV_TEXT_ALIGN_LEFT);
    dc_text(hl_g_name, c_gamehi);
    lv_obj_set_style_text_letter_space(hl_g_name, 2, 0);
    hl_g_mail = st_lbl(s_game, HL_LBL, C_MAIL, 214, 40, 70, LV_TEXT_ALIGN_LEFT);
    hl_g_fps = st_lbl(s_game, &st_hl_num_96, C_GREEN, 58, 66, 0, 0);
    lv_obj_set_style_text_letter_space(hl_g_fps, -2, 0);
    // The column starts right of a three-digit frame rate ("999" ends near x 180).
    hl_g_word = st_lbl(s_game, HL_LBL, C_GREEN, 190, 68, 110, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_letter_space(hl_g_word, 1, 0);
    hl_g_ms = st_lbl(s_game, HL_SUB, C_DIM, 190, 86, 110, LV_TEXT_ALIGN_LEFT);
    static const char *names[GAME_BARS] = {"CPU", "GPU", "RAM"};
    for (int k = 0; k < GAME_BARS; k++) {
        lv_obj_t *l = st_lbl(s_game, HL_LBL, C_DIM, 190, 112 + k * 20, 0, 0);
        lv_label_set_text(l, names[k]);
        hl_g_val[k] = st_lbl(s_game, HL_LBL, C_TEXT, 228, 112 + k * 20, 92, LV_TEXT_ALIGN_LEFT);
    }
    hl_g_title = st_lbl(s_game, HL_TXT, C_TEXT, 46, 192, 268, LV_TEXT_ALIGN_LEFT);
    hl_g_state = st_lbl(s_game, HL_LBL, C_GREEN, 46, 216, 240, LV_TEXT_ALIGN_LEFT);
    hl_g_bar = st_bar(s_game, 20, 242, 320, 8, C_TRACK, C_AMBER, 0);
    hl_g_vol = st_lbl(s_game, HL_LBL, C_AMBER, 46, 262, 200, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_letter_space(hl_g_vol, 2, 0);
    static const char *kt[3] = {"PREV", "PAUSE", "NEXT"}, *kid[3] = {"prev", "playpause", "next"};
    for (int k = 0; k < 3; k++) hl_g_keys[k] = hl_key(s_game, 76 + k * 72, 286, 64, 32, kt[k], kid[k], true);
    hl_g_play = lv_obj_get_child(hl_g_keys[1], 0);
    s_game_hint = st_lblc(s_game, HL_LBL, C_DIM, 0, 324, 160);
    lv_label_set_text(s_game_hint, LV_SYMBOL_DOWN " PAGES");
}

static void hl_game_render(void)
{
    if (!hl_g_fps) return;
    char b[40];
    st_upper(b, sizeof(b), s_game_name_str);
    st_text(hl_g_name, b);
    st_unread(b, sizeof(b));
    st_text(hl_g_mail, b);
    bool live = s_game_linked;
    int f = s_game_fps_val;
    lv_color_t fc = live ? st_fps_col(f) : C_DIM;
    if (live) st_textf(hl_g_fps, "%d", f);
    else st_text(hl_g_fps, "--");
    st_tcol(hl_g_fps, fc);
    if (live) st_textf(hl_g_word, "FPS · %s", st_fps_word(f));
    else st_text(hl_g_word, "NO LINK");
    st_tcol(hl_g_word, fc);
    st_text(hl_g_ms, live ? s_game_ms_str : "");
    for (int k = 0; k < GAME_BARS; k++) {
        st_load(b, sizeof(b), k, true);
        st_text(hl_g_val[k], b);
    }
    bool music = st_music();
    st_hide(hl_g_title, !music);
    st_hide(hl_g_state, !music);
    for (int k = 0; k < 3; k++) st_hide(hl_g_keys[k], !music);
    st_text(hl_g_title, st_track());
    st_text(hl_g_state, st_state(true));
    st_tcol(hl_g_state, s_playing ? C_GREEN : C_DIM);
    st_text(hl_g_play, s_playing ? "PAUSE" : "PLAY");
    st_bar_set(hl_g_bar, s_vol);
    int h = s_game_turning ? 14 : 8;
    if (lv_obj_get_height(hl_g_bar) != h) lv_obj_set_height(hl_g_bar, h);
    if (s_muted) st_text(hl_g_vol, "MUTED");
    else st_textf(hl_g_vol, "VOL %d", s_vol);
    st_tcol(hl_g_vol, s_muted ? C_DIM : C_AMBER);
}

// ---------- sleep face (palette is the dark twin while these run) ----------
static lv_obj_t *hl_i_vol, *hl_i_mail, *hl_i_clock, *hl_i_title, *hl_i_state;

static void hl_idle(void)
{
    lv_color_t line = mixc(C_TEXT, C_BG, 72);
    st_box(s_idle, 0, 110, 360, 2, line, 0);
    st_box(s_idle, 0, 240, 360, 2, line, 0);
    hl_i_vol = st_lbl(s_idle, HL_LBL, C_AMBER, 70, 84, 120, LV_TEXT_ALIGN_LEFT);
    lv_obj_set_style_text_letter_space(hl_i_vol, 2, 0);
    hl_i_mail = st_lbl(s_idle, HL_LBL, C_MAIL, 220, 84, 80, LV_TEXT_ALIGN_LEFT);
    hl_i_clock = st_lblc(s_idle, &st_hl_num_128, C_TEXT, 0, 124, 320);
    lv_obj_set_style_text_letter_space(hl_i_clock, -3, 0);
    hl_i_title = st_lblc(s_idle, HL_TXT, C_TEXT, 0, 250, 252);
    hl_i_state = st_lblc(s_idle, HL_SUB, C_GREEN, 0, 274, 220);
    st_idle_icon(130);
}

static void hl_idle_render(void)
{
    if (!hl_i_clock) return;
    char b[24];
    if (s_muted) st_text(hl_i_vol, "MUTED");
    else st_textf(hl_i_vol, "VOL %d", s_vol);
    st_unread(b, sizeof(b));
    st_text(hl_i_mail, b);
    st_text(hl_i_clock, s_time_str);
    bool music = st_music();
    st_text(hl_i_title, music ? st_track() : st_idle_line());
    if (music && *s_artist_str) st_textf(hl_i_state, "%s · %s", st_state(true), s_artist_str);
    else st_text(hl_i_state, music ? st_state(true) : "");
    st_tcol(hl_i_state, s_playing ? C_GREEN : C_DIM);
}

// ---------- kit: Keys, Claude, Battery, Queue, toast (#12) ----------
static void hl_k_head(lv_obj_t *p, const char *title, dcol_fn accent)
{
    hl_head(p, st_upper_tmp(title), 74, 42);
    st_rule(p, 66, 0, 360);
}
static void hl_k_row(lv_obj_t *r, lv_color_t accent)   // rows under rules, as the Inbox
{
    lv_obj_set_style_border_side(r, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(r, 2, 0);
    lv_obj_set_style_border_color(r, C_TRACK, 0);
    lv_obj_set_style_pad_hor(r, 18, 0);   // text clear of the bezel at the list's corners (as the Inbox)
}
static void hl_k_key(lv_obj_t *b)   // outlined square word key
{
    lv_obj_set_style_radius(b, 0, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(b, C_SURF2, LV_STATE_PRESSED);
    lv_obj_set_style_border_width(b, 2, 0);
    lv_obj_set_style_border_color(b, C_TRACK, 0);
}
static const st_kit_t hl_kit = {
    .head = hl_k_head, .list_y = 70, .list_w = 290, .list_h = 236, .row_gap = 0, .row_pad = 6, .row = hl_k_row,
    .f1 = HL_TXT, .f2 = HL_LBL, .upper = true, .bar_h = 6, .bar_r = 0, .radius = 0, .key = hl_k_key,
};

#define ST_HEADLINE {.name = "Headline", .blurb = "big condensed numbers, rules, word keys", \
    .home = hl_home, .home_render = hl_home_render, .system = hl_system, .system_render = hl_system_render, \
    .inbox = hl_inbox, .feed_item = hl_feed_item, .overlay = hl_overlay, .overlay_render = hl_overlay_render, \
    .game = hl_game, .game_render = hl_game_render, .idle = hl_idle, .idle_render = hl_idle_render, .kit = &hl_kit}
