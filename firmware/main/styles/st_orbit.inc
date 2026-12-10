// Orbit (v6): every value is a planet on an orbit. The volume planet travels the outer orbit, System
// is four nested orbits, the approval options are planets. Montserrat (the fonts Halo already has).

#define OB14 (&kp_font_14)
#define OB16 (&kp_font_16)

static lv_obj_t *ob_c(lv_obj_t *p, const lv_font_t *f, lv_color_t c, int cx, int cy, int w)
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

// Planet: a disc with a label, ringed in the colour behind it so it cuts its orbit.
static lv_obj_t *ob_planet(lv_obj_t *p, int d, lv_color_t bg, lv_color_t fg, const lv_font_t *f)
{
    lv_obj_t *o = st_box(p, 0, 0, d, d, bg, LV_RADIUS_CIRCLE);
    lv_obj_set_style_border_width(o, 3, 0);
    lv_obj_set_style_border_color(o, C_BG, 0);
    if (f) {
        lv_obj_t *l = label(o, f, fg, "");
        lv_obj_center(l);
    }
    return o;
}
static lv_obj_t *ob_planet_lbl(lv_obj_t *pl) { return lv_obj_get_child(pl, 0); }

// Centre of a planet at `deg` (0 = right, clockwise) on radius r around (cx, cy).
static void ob_place(lv_obj_t *pl, int deg, int r, int cx, int cy)
{
    int d = lv_obj_get_style_width(pl, LV_PART_MAIN);   // the set size: get_width() is 0 until the first layout
    int x = cx + r * lv_trigo_cos((int16_t)deg) / LV_TRIGO_SIN_MAX - d / 2;
    int y = cy + r * lv_trigo_sin((int16_t)deg) / LV_TRIGO_SIN_MAX - d / 2;
    if (lv_obj_get_x(pl) != x || lv_obj_get_y(pl) != y) lv_obj_set_pos(pl, x, y);
}

static void ob_size(lv_obj_t *pl, int d)
{
    if (lv_obj_get_width(pl) != d) lv_obj_set_size(pl, d, d);
}

// Thin orbit line (full circle) of radius r.
static lv_obj_t *ob_orbit(lv_obj_t *p, int r)
{
    lv_obj_t *o = st_box(p, 180 - r, 180 - r, 2 * r, 2 * r, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(o, 2, 0);
    dc(o, LV_STYLE_BORDER_COLOR, 0, c_line);
    return o;
}

// Volume orbit: open at the bottom like Halo's ring, the lit part in amber. Its planet rides the
// middle of the line (r 146) and stays 12 px off the bezel (44 px, 48 px while turning).
#define OB_VOL_R 146
static lv_obj_t *ob_vol_arc(lv_obj_t *p)
{
    lv_obj_t *a = ring(p, 2 * OB_VOL_R + 4, 4, C_AMBER, 135, 405);
    lv_obj_set_style_arc_width(a, 2, LV_PART_MAIN);
    dc(a, LV_STYLE_ARC_COLOR, LV_PART_MAIN, c_line);
    return a;
}

static void ob_vol_render(lv_obj_t *arc, lv_obj_t *pl, bool turning)
{
    if (lv_arc_get_value(arc) != s_vol) lv_arc_set_value(arc, s_vol);
    lv_color_t vc = s_muted ? C_DIM : C_AMBER;
    if (!lv_color_eq(lv_obj_get_style_arc_color(arc, LV_PART_INDICATOR), vc)) lv_obj_set_style_arc_color(arc, vc, LV_PART_INDICATOR);
    ob_size(pl, turning ? 48 : 44);
    ob_place(pl, 135 + 270 * s_vol / 100, OB_VOL_R, 180, 180);
    st_bgcol(pl, vc);
    lv_obj_t *l = ob_planet_lbl(pl);
    st_tcol(l, on_col(vc));
    lv_obj_set_style_text_font(l, turning ? &kp_font_20 : OB16, 0);
    if (s_muted) st_text(l, LV_SYMBOL_MUTE);
    else st_textf(l, "%d", s_vol);
}

static lv_obj_t *ob_key(lv_obj_t *p, int cx, int cy, int d, bool main, const char *sym, const char *id, bool game)
{
    return st_key(p, cx - d / 2, cy - d / 2, d, d, LV_RADIUS_CIRCLE, main ? C_TEXT : C_SURF2, main ? C_BG : C_TEXT, OB16, sym, id,
                  game);
}

// ---------- Home ----------
static lv_obj_t *ob_arc, *ob_vol_pl, *ob_art, *ob_turn, *ob_turn_l, *ob_mail_pl, *ob_title, *ob_sub, *ob_play;

static void ob_home(lv_obj_t *page)
{
    ob_arc = ob_vol_arc(page);
    ob_art = st_art(page, 110, 70, 140, 140, true);
    ob_turn = st_box(page, 110, 70, 140, 140, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_opa(ob_turn, LV_OPA_60, 0);
    ob_turn_l = label(ob_turn, &lv_font_montserrat_48, C_AMBER, "");
    lv_obj_center(ob_turn_l);
    ob_mail_pl = ob_planet(page, 40, C_MAIL, C_TEXT, OB14);   // "✉9" needs ~26 px inside the border
    dc_text(ob_planet_lbl(ob_mail_pl), c_onmail);
    ob_place(ob_mail_pl, -30, 70, 180, 140);
    ob_vol_pl = ob_planet(page, 44, C_AMBER, C_TEXT, OB16);
    ob_title = ob_c(page, OB16, C_TEXT, 180, 230, 220);
    ob_sub = ob_c(page, OB14, C_DIM, 180, 251, 230);
    // Side keys 38 px at x 109..147 / 213..251: 8 px clear of the volume planet at 0 and 100.
    ob_key(page, 128, 286, 38, false, LV_SYMBOL_PREV, "prev", false);
    ob_play = lv_obj_get_child(ob_key(page, 180, 286, 50, true, LV_SYMBOL_PAUSE, "playpause", false), 0);
    ob_key(page, 232, 286, 38, false, LV_SYMBOL_NEXT, "next", false);
    st_tap(page, 110, 70, 140, 140, "mute");
    build_bright_chip(page, 70);
}

static lv_obj_t *ob_in_head, *ob_in_pl[6];

static void ob_home_render(void)
{
    if (!ob_arc) return;
    bool turning = st_turning();
    ob_vol_render(ob_arc, ob_vol_pl, turning);
    st_hide(ob_turn, !turning);
    st_textf(ob_turn_l, "%d", s_vol);
    st_hide(ob_mail_pl, !s_unread || turning);
    st_textf(ob_planet_lbl(ob_mail_pl), LV_SYMBOL_ENVELOPE "%d", LV_MIN(s_unread, 9));
    st_text(ob_title, st_track());
    if (*s_artist_str && *st_state(false)) st_textf(ob_sub, "%s · %s", st_state(false), s_artist_str);
    else st_text(ob_sub, *st_state(false) ? st_state(false) : s_artist_str);
    st_text(ob_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (ob_in_head) {   // Inbox: one planet per unread message (up to six)
        if (s_unread) st_textf(ob_in_head, "Inbox · %d new", s_unread);
        else st_text(ob_in_head, "Inbox");
        for (int i = 0; i < 6; i++) st_hide(ob_in_pl[i], i >= s_unread);
        st_textf(ob_planet_lbl(ob_in_pl[0]), "%d", LV_MIN(s_unread, 99));
    }
}

// ---------- System: nested orbits ----------
static lv_obj_t *ob_s_orbit[GAUGE_MAX], *ob_s_arc[GAUGE_MAX], *ob_s_pl[GAUGE_MAX], *ob_s_tag[GAUGE_MAX], *ob_s_head, *ob_s_sub,
    *ob_net;

static void ob_system(lv_obj_t *page)
{
    for (int k = 0; k < GAUGE_MAX; k++) {
        int r = 150 - k * 26;
        ob_s_orbit[k] = ob_orbit(page, r);
        ob_s_arc[k] = ring(page, 2 * r + 2, 4, C_TEXT, 270, 630);
        lv_obj_set_style_arc_opa(ob_s_arc[k], LV_OPA_TRANSP, LV_PART_MAIN);
        lv_obj_set_style_arc_opa(ob_s_arc[k], LV_OPA_70, LV_PART_INDICATOR);
        lv_obj_set_style_arc_rounded(ob_s_arc[k], false, LV_PART_INDICATOR);
        ob_s_pl[k] = ob_planet(page, 18, C_TEXT, C_TEXT, NULL);
    }
    for (int k = 0; k < GAUGE_MAX; k++) {   // tags over every orbit line
        int r = 150 - k * 26;
        ob_s_tag[k] = st_box(page, 0, 0, LV_SIZE_CONTENT, 22, C_TEXT, 11);   // as wide as "DISK 100"
        lv_obj_set_style_pad_hor(ob_s_tag[k], 7, 0);
        lv_obj_align(ob_s_tag[k], LV_ALIGN_TOP_MID, 0, 180 - r - 11);
        lv_obj_set_style_border_width(ob_s_tag[k], 3, 0);
        lv_obj_set_style_border_color(ob_s_tag[k], C_BG, 0);
        lv_obj_t *l = label(ob_s_tag[k], OB14, C_BG, "");
        lv_obj_center(l);
    }
    ob_s_head = ob_c(page, OB14, C_DIM, 180, 162, 0);
    lv_obj_set_style_text_letter_space(ob_s_head, 2, 0);
    ob_s_sub = ob_c(page, OB14, C_TEXT, 180, 182, 130);
    ob_net = ob_c(page, OB14, C_DIM, 180, 204, 176);
    build_bright_chip(page, 70);
}

static void ob_system_render(void)
{
    if (!ob_net) return;
    int n = s_gauge_n ? s_gauge_n : 3;
    for (int k = 0; k < GAUGE_MAX; k++) {
        bool on = k < n;
        st_hide(ob_s_orbit[k], !on);
        st_hide(ob_s_arc[k], !on);
        st_hide(ob_s_pl[k], !on);
        st_hide(ob_s_tag[k], !on);
        if (!on) continue;
        int v = s_gauge_n ? s_gauge_v[k] : 0;
        if (lv_arc_get_value(ob_s_arc[k]) != v) lv_arc_set_value(ob_s_arc[k], v);
        ob_place(ob_s_pl[k], -90 + 360 * v / 100, 150 - k * 26, 180, 180);
        lv_obj_t *l = ob_planet_lbl(ob_s_tag[k]);
        char t[8];
        snprintf(t, sizeof(t), "%.4s", s_gauge_n ? s_gauge_l[k] : (k == 0 ? "CPU" : k == 1 ? "RAM" : "DISK"));
        if (s_gauge_n) st_textf(l, "%s %d", t, v);
        else st_textf(l, "%s --", t);
    }
    st_text(ob_s_head, "SYSTEM");
    if (s_fps > 0 && s_game_temp > 0) st_textf(ob_s_sub, "%d FPS · %d°C", s_fps, s_game_temp);
    else if (s_fps > 0) st_textf(ob_s_sub, "%d FPS", s_fps);
    else st_text(ob_s_sub, "");
    st_text(ob_net, *s_net_str ? s_net_str : LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
}

// ---------- Inbox ----------
static void ob_inbox(lv_obj_t *page)
{
    ob_orbit(page, 150);
    for (int i = 5; i >= 0; i--) {   // newest on top of the orbit, the rest trail clockwise
        ob_in_pl[i] = ob_planet(page, i ? 26 : 36, i ? C_SURF2 : C_MAIL, C_TEXT, i ? NULL : OB14);   // r 150 + 18 = bezel margin
        ob_place(ob_in_pl[i], -90 + i * 26, 150, 180, 180);
    }
    dc_text(ob_planet_lbl(ob_in_pl[0]), c_onmail);
    ob_in_head = ob_c(page, OB16, C_TEXT, 180, 82, 200);
    st_inbox_status(page, OB14, 60, 96, 240);
    s_inbox_list = feed_create(page, &s_inbox_empty, "No messages yet");
    lv_obj_set_size(s_inbox_list, 250, 196);
    lv_obj_align(s_inbox_list, LV_ALIGN_TOP_MID, 0, 98);
    lv_obj_set_style_pad_row(s_inbox_list, 8, 0);
    if (s_inbox_empty) {
        lv_obj_set_width(s_inbox_empty, lv_pct(100));
        lv_obj_set_style_text_align(s_inbox_empty, LV_TEXT_ALIGN_CENTER, 0);
    }
}

static lv_obj_t *ob_feed_item(lv_obj_t *list, const char *title, const char *body, lv_color_t accent)
{
    lv_obj_t *it = lv_obj_create(list);
    lv_obj_remove_style_all(it);
    lv_obj_set_size(it, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_pad_ver(it, 6, 0);
    lv_obj_set_style_pad_hor(it, 4, 0);
    lv_obj_set_style_pad_row(it, 2, 0);
    lv_obj_set_style_border_side(it, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(it, 1, 0);
    lv_obj_set_style_border_color(it, C_TRACK, 0);
    lv_obj_set_flex_flow(it, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(it, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *t = label(it, OB14, pal_light(&s_pal) ? lv_color_mix(C_TEXT, accent, 140) : accent, title);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_t *b = label(it, OB16, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 2 * lv_font_get_line_height(OB16), 0);
    return it;
}

// ---------- approval screen: the options are planets ----------
static lv_obj_t *ob_opt[3];

static void ob_overlay(void)
{
    ob_orbit(s_ov, 150);
    s_ov_project = ob_c(s_ov, OB14, C_CLAUDE, 180, 48, 180);   // x 90..270: the chord at y 40
    st_ask_body(s_ov, 62, 64, 236, OB14, 3, C_TEXT);
    static const int ang[3] = {150, 90, 30};
    for (int k = 0; k < 3; k++) {
        ob_opt[k] = ob_planet(s_ov, 58, C_SURF, C_TEXT, OB14);
        lv_obj_add_flag(ob_opt[k], LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(ob_opt[k], 6);
        lv_obj_add_event_cb(ob_opt[k], st_choice_cb, LV_EVENT_CLICKED, (void *)(intptr_t)CHOICE_AT[k]);
        ob_place(ob_opt[k], ang[k], 122, 180, 180);
    }
    st_ask_queue(s_ov, OB14, 204);   // under "swipe for more", between Allow and Deny (the top row is the header)
}

static void ob_overlay_render(void)
{
    if (!s_ask_count || !ob_opt[0]) return;
    st_textf(s_ov_project, "Claude asks · %s", s_asks[0].project);
    static const int ang[3] = {150, 90, 30};
    static const char *nm[3] = {"Allow", "Term", "Deny"};
    for (int k = 0; k < 3; k++) {
        int c = CHOICE_AT[k];
        bool focus = ASK_FOCUS;
        st_hide(ob_opt[k], focus && k != 1);
        bool on = focus || c == s_choice;
        lv_color_t col = focus ? C_ACCENT : st_choice_col(c);
        ob_size(ob_opt[k], on ? 70 : 58);
        ob_place(ob_opt[k], ang[k], 122, 180, 180);
        st_bgcol(ob_opt[k], on ? col : C_SURF);
        lv_obj_set_style_border_color(ob_opt[k], on ? C_TEXT : col, 0);
        lv_obj_t *l = ob_planet_lbl(ob_opt[k]);
        lv_obj_set_style_text_font(l, on ? OB16 : OB14, 0);
        st_tcol(l, on ? on_col(col) : col);
        st_text(l, focus ? "Focus" : nm[k]);
    }
}

// ---------- game face ----------
static lv_obj_t *ob_g_arc, *ob_g_vol_pl, *ob_g_fps_pl, *ob_g_ms, *ob_g_load[GAME_BARS], *ob_g_name, *ob_g_mail, *ob_g_title,
    *ob_g_keys[3], *ob_g_play;

static void ob_game(void)
{
    ob_g_arc = ob_vol_arc(s_game);
    lv_obj_t *dash = marks_new(s_game, 0, 0, 360, 360, 3, 3, 1, c_line, c_line);
    marks_ring(dash, 48, 180, 180, 104, 0, 360);
    marks_set(dash, 48);
    ob_g_fps_pl = ob_planet(s_game, 108, C_GREEN, C_TEXT, &lv_font_montserrat_48);
    lv_obj_set_style_border_width(ob_g_fps_pl, 0, 0);
    lv_obj_set_pos(ob_g_fps_pl, 126, 74);
    ob_g_ms = ob_c(s_game, OB14, C_DIM, 180, 200, 0);
    static const int ang[GAME_BARS] = {215, 325, 180};   // round the frame rate; mail mirrors RAM
    for (int k = 0; k < GAME_BARS; k++) {
        ob_g_load[k] = ob_planet(s_game, 36, C_SURF2, C_TEXT, OB14);
        dc(ob_g_load[k], LV_STYLE_BORDER_COLOR, 0, c_gametop);
        ob_place(ob_g_load[k], ang[k], 104, 180, 180);
    }
    ob_g_mail = ob_planet(s_game, 38, C_MAIL, C_TEXT, OB14);
    dc(ob_g_mail, LV_STYLE_BORDER_COLOR, 0, c_gametop);
    dc_text(ob_planet_lbl(ob_g_mail), c_onmail);
    ob_place(ob_g_mail, 0, 98, 180, 180);   // a little inside: the volume planet passes outside it
    ob_g_vol_pl = ob_planet(s_game, 44, C_AMBER, C_TEXT, OB16);
    dc(ob_g_vol_pl, LV_STYLE_BORDER_COLOR, 0, c_gametop);
    ob_g_title = ob_c(s_game, OB14, C_TEXT, 180, 252, 166);
    static const char *sym[3] = {LV_SYMBOL_PREV, LV_SYMBOL_PAUSE, LV_SYMBOL_NEXT}, *id[3] = {"prev", "playpause", "next"};
    static const int cx[3] = {134, 180, 226}, d[3] = {36, 42, 36};
    for (int k = 0; k < 3; k++) ob_g_keys[k] = ob_key(s_game, cx[k], 288, d[k], k == 1, sym[k], id[k], true);
    ob_g_play = lv_obj_get_child(ob_g_keys[1], 0);
    ob_g_name = ob_c(s_game, OB14, C_TEXT, 180, 324, 170);
    dc_text(ob_g_name, c_gamehi);
}

static void ob_game_render(void)
{
    if (!ob_g_arc) return;
    ob_vol_render(ob_g_arc, ob_g_vol_pl, s_game_turning);
    bool live = s_game_linked;
    int f = s_game_fps_val;
    lv_color_t fc = live ? st_fps_col(f) : C_SURF2;
    st_bgcol(ob_g_fps_pl, fc);
    lv_obj_t *fl = ob_planet_lbl(ob_g_fps_pl);
    st_tcol(fl, on_col(fc));
    if (live) st_textf(fl, "%d", f);
    else st_text(fl, "--");
    if (live) st_textf(ob_g_ms, "FPS · %s", s_game_ms_str);
    else st_text(ob_g_ms, "no link");
    for (int k = 0; k < GAME_BARS; k++) {
        int v = s_game_load[k];
        if (live && v >= 0) st_textf(ob_planet_lbl(ob_g_load[k]), "%d", v);
        else st_text(ob_planet_lbl(ob_g_load[k]), "--");
    }
    st_hide(ob_g_mail, !s_unread);
    st_textf(ob_planet_lbl(ob_g_mail), LV_SYMBOL_ENVELOPE "%d", LV_MIN(s_unread, 9));
    bool music = st_music();
    st_hide(ob_g_title, !music);
    for (int k = 0; k < 3; k++) st_hide(ob_g_keys[k], !music);
    st_textf(ob_g_title, "%s%s", s_playing ? LV_SYMBOL_PLAY " " : "", st_track());
    st_text(ob_g_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (live && s_game_temp > 0) st_textf(ob_g_name, "%s · GPU %d°", s_game_name_str, s_game_temp);
    else st_text(ob_g_name, s_game_name_str);
}

// ---------- sleep face: minute and hour planets ----------
static lv_obj_t *ob_i_min, *ob_i_hour, *ob_i_clock, *ob_i_state, *ob_i_title, *ob_i_artist, *ob_i_vol, *ob_i_mail;

static void ob_idle(void)
{
    lv_color_t line = mixc(C_TEXT, C_BG, 72);
    lv_obj_t *o = st_box(s_idle, 30, 30, 300, 300, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_opa(o, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(o, 2, 0);
    lv_obj_set_style_border_color(o, line, 0);
    lv_obj_t *dash = marks_new(s_idle, 0, 0, 360, 360, 2, 2, 1, NULL, NULL);
    MK(dash)->on_c = line;
    marks_ring(dash, 56, 180, 180, 118, 0, 360);
    marks_set(dash, 56);
    ob_i_min = ob_planet(s_idle, 26, C_TEXT, C_TEXT, NULL);
    ob_i_hour = ob_planet(s_idle, 18, C_DIM, C_TEXT, NULL);
    ob_i_clock = ob_c(s_idle, &st_ob_num_76, C_TEXT, 180, 150, 0);
    ob_i_state = ob_c(s_idle, OB14, C_GREEN, 180, 196, 240);   // usage / battery line: "…" when longer
    ob_i_title = ob_c(s_idle, OB16, C_TEXT, 180, 220, 200);
    ob_i_artist = ob_c(s_idle, OB14, C_DIM, 180, 241, 170);
    ob_i_vol = ob_c(s_idle, OB14, C_AMBER, 144, 276, 0);
    ob_i_mail = ob_c(s_idle, OB14, C_MAIL, 216, 276, 0);
    st_idle_icon(40);
}

static void ob_idle_render(void)
{
    if (!ob_i_clock) return;
    int h = 0, m = 0;
    sscanf(s_time_str, "%d:%d", &h, &m);
    ob_place(ob_i_min, -90 + 6 * m, 150, 180, 180);
    ob_place(ob_i_hour, -90 + 30 * (h % 12) + m / 2, 118, 180, 180);
    st_text(ob_i_clock, s_time_str);
    bool music = st_music();
    st_text(ob_i_state, music ? st_state(false) : st_idle_line());
    st_tcol(ob_i_state, s_playing ? C_GREEN : C_DIM);
    st_text(ob_i_title, music ? st_track() : "");
    st_text(ob_i_artist, music ? s_artist_str : "");
    if (s_muted) st_text(ob_i_vol, "MUTED");
    else st_textf(ob_i_vol, "VOL %d", s_vol);
    if (s_unread) st_textf(ob_i_mail, LV_SYMBOL_ENVELOPE " %d", LV_MIN(s_unread, 99));
    else st_text(ob_i_mail, "");
    lv_obj_align(ob_i_vol, LV_ALIGN_CENTER, s_unread ? -36 : 0, 96);
}

// ---------- kit: Keys, Claude, Battery, Queue, toast (#12) ----------
static void ob_k_head(lv_obj_t *p, const char *title, dcol_fn accent)
{
    ob_orbit(p, 150);
    lv_obj_t *pl = ob_planet(p, 26, accent(), C_TEXT, NULL);   // the page's planet at the top of its orbit
    dc_bg(pl, accent);
    ob_place(pl, -90, 150, 180, 180);
    lv_obj_t *h = ob_c(p, OB16, C_TEXT, 180, 82, 200);
    lv_label_set_text(h, title);
}
static void ob_k_row(lv_obj_t *r, lv_color_t accent)
{
    lv_obj_set_style_border_side(r, LV_BORDER_SIDE_BOTTOM, 0);
    lv_obj_set_style_border_width(r, 1, 0);
    lv_obj_set_style_border_color(r, C_TRACK, 0);
    lv_obj_set_style_pad_hor(r, 4, 0);
}
static void ob_k_key(lv_obj_t *b)   // planet: cut out of its orbit by a ring in the background colour
{
    lv_obj_set_style_bg_color(b, C_SURF2, 0);
    lv_obj_set_style_border_width(b, 3, 0);
    lv_obj_set_style_border_color(b, C_BG, 0);
}
static const st_kit_t ob_kit = {
    .head = ob_k_head, .list_y = 98, .list_w = 250, .list_h = 196, .row_gap = 6, .row_pad = 5, .row = ob_k_row,
    .f1 = OB16, .f2 = OB14, .upper = false, .bar_h = 4, .bar_r = 2, .radius = 18, .ring_r = 150, .key = ob_k_key,
};

#define ST_ORBIT {.name = "Orbit", .blurb = "values are planets on orbits", \
    .home = ob_home, .home_render = ob_home_render, .system = ob_system, .system_render = ob_system_render, \
    .inbox = ob_inbox, .feed_item = ob_feed_item, .overlay = ob_overlay, .overlay_render = ob_overlay_render, \
    .game = ob_game, .game_render = ob_game_render, .idle = ob_idle, .idle_render = ob_idle_render, .kit = &ob_kit}
