// Tuner (v2): turning the knob turns the scale round the edge; the pointer at the top stays put and
// its pill says what is measured (VOL / LIGHT / MSG). Space Grotesk; curved text with lv_arclabel.

#include <math.h>

#define TN16 (&st_tn_txt_16)
#define TN14 (&st_tn_lbl_14)

// ---------- rotating scale ----------
// Ticks every `tick` units, major (longer, may carry a number) every `major`. The unit `value` sits
// under the pointer at the top; one unit is `deg` degrees. Colours are set by the render functions
// (the sleep face draws on the dark twin palette).
typedef struct {
    float value, deg;
    int16_t lo, hi, tick, major, show, label_min, label_max, r_out;
    bool hours;                // labels "21", "22"… from minutes
    lv_color_t on, dim, line;  // ticks up to the value, the rest, the inner circle
    bool split;                // colour ticks <= value with `on`
} scale_t;
#define SCL(o) ((scale_t *)lv_obj_get_user_data(o))

static void scale_draw_cb(lv_event_t *e)
{
    lv_obj_t *o = lv_event_get_target(e);
    scale_t *s = SCL(o);
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t c;
    lv_obj_get_coords(o, &c);
    int cx = (c.x1 + c.x2) / 2, cy = (c.y1 + c.y2) / 2;

    lv_draw_arc_dsc_t ad;
    lv_draw_arc_dsc_init(&ad);
    ad.center.x = cx;
    ad.center.y = cy;
    ad.radius = s->r_out - 20;
    ad.width = 1;
    ad.start_angle = 0;
    ad.end_angle = 360;
    ad.color = s->line;
    lv_draw_arc(layer, &ad);

    lv_draw_line_dsc_t ld;
    lv_draw_line_dsc_init(&ld);
    lv_draw_label_dsc_t td;
    lv_draw_label_dsc_init(&td);
    td.font = TN14;
    td.color = s->dim;
    td.align = LV_TEXT_ALIGN_CENTER;
    int first = s->lo + ((int)ceilf((s->value - s->show - s->lo) / s->tick)) * s->tick;
    if (first < s->lo) first = s->lo;
    for (int u = first; u <= s->hi && u <= s->value + s->show; u += s->tick) {
        float d = u - s->value, a = (-90.0f + d * s->deg) * 3.14159265f / 180.0f;
        bool major = u % s->major == 0;
        float ca = cosf(a), sa = sinf(a);
        int r0 = s->r_out - (major ? 14 : 7), r1 = s->r_out - 2;
        ld.p1.x = cx + (int)lroundf(r0 * ca);
        ld.p1.y = cy + (int)lroundf(r0 * sa);
        ld.p2.x = cx + (int)lroundf(r1 * ca);
        ld.p2.y = cy + (int)lroundf(r1 * sa);
        ld.width = major ? 3 : 1;
        ld.color = s->split && u <= s->value ? s->on : s->dim;
        lv_draw_line(layer, &ld);
        float ad_ = fabsf(d);
        if (major && ad_ > s->label_min && ad_ <= s->label_max) {
            char b[16];
            if (s->hours) snprintf(b, sizeof(b), "%02d", (u / 60) % 24);
            else snprintf(b, sizeof(b), "%d", u);
            int tx = cx + (int)lroundf((s->r_out - 30) * ca), ty = cy + (int)lroundf((s->r_out - 30) * sa);
            lv_area_t ta = {tx - 16, ty - 9, tx + 16, ty + 9};
            td.text = b;
            td.text_local = 1;
            lv_draw_label(layer, &td, &ta);
        }
    }
}

static void scale_free_cb(lv_event_t *e) { lv_free(lv_obj_get_user_data(lv_event_get_target(e))); }

static lv_obj_t *scale_new(lv_obj_t *p)
{
    scale_t *s = lv_malloc_zeroed(sizeof(scale_t));
    LV_ASSERT_MALLOC(s);
    s->lo = 0;
    s->hi = 100;
    s->tick = 2;
    s->major = 10;
    s->show = 50;
    s->label_min = 12;
    s->label_max = 30;
    s->deg = 2.4f;
    s->r_out = 176;
    s->split = true;
    lv_obj_t *o = plain(p, 360, 360);
    lv_obj_set_pos(o, 0, 0);
    lv_obj_set_user_data(o, s);
    lv_obj_add_event_cb(o, scale_draw_cb, LV_EVENT_DRAW_MAIN, NULL);
    lv_obj_add_event_cb(o, scale_free_cb, LV_EVENT_DELETE, NULL);
    return o;
}

static void scale_set(lv_obj_t *o, float v, lv_color_t on, lv_color_t dim, lv_color_t line)
{
    scale_t *s = SCL(o);
    if (s->value == v && lv_color_eq(s->on, on) && lv_color_eq(s->dim, dim) && lv_color_eq(s->line, line)) return;
    s->value = v;
    s->on = on;
    s->dim = dim;
    s->line = line;
    lv_obj_invalidate(o);
}

// Pointer at the top: a pill saying what is measured, and a notch under it.
static lv_obj_t *tn_pointer(lv_obj_t *p, lv_obj_t **lbl, lv_obj_t **notch)
{
    lv_obj_t *pill = st_box(p, 132, 14, 96, 30, C_AMBER, 15);
    lv_obj_set_style_border_width(pill, 3, 0);
    lv_obj_set_style_border_color(pill, C_BG, 0);
    lv_obj_align(pill, LV_ALIGN_TOP_MID, 0, 11);
    *lbl = label(pill, TN16, C_TEXT, "");
    lv_obj_center(*lbl);
    *notch = st_box(p, 174, 42, 12, 12, C_AMBER, 2);
    lv_obj_set_style_transform_rotation(*notch, 450, 0);
    lv_obj_set_style_transform_pivot_x(*notch, 6, 0);
    lv_obj_set_style_transform_pivot_y(*notch, 6, 0);
    lv_obj_move_to_index(*notch, lv_obj_get_index(pill));   // behind the pill
    return pill;
}

static void tn_pointer_set(lv_obj_t *pill, lv_obj_t *lbl, lv_obj_t *notch, lv_color_t col, const char *text)
{
    st_bgcol(pill, col);
    st_bgcol(notch, col);
    st_tcol(lbl, on_col(col));
    st_text(lbl, text);
}

static lv_obj_t *tn_c(lv_obj_t *p, const lv_font_t *f, lv_color_t c, int cx, int cy, int w)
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

// Text on the lower edge, reading left to right.
static lv_obj_t *tn_curved_bottom(lv_obj_t *p, lv_color_t c, int r)
{
    lv_obj_t *a = lv_arclabel_create(p);
    lv_obj_set_size(a, 360, 360);
    lv_obj_set_pos(a, 0, 0);
    lv_obj_set_style_text_font(a, TN14, 0);
    lv_obj_set_style_text_color(a, c, 0);
    lv_obj_set_style_text_letter_space(a, 2, 0);
    lv_arclabel_set_radius(a, r);
    lv_arclabel_set_angle_start(a, 20);   // counter-clockwise: from 160° down to 20°, left to right
    lv_arclabel_set_angle_size(a, 140);
    lv_arclabel_set_dir(a, LV_ARCLABEL_DIR_COUNTER_CLOCKWISE);
    lv_arclabel_set_text_vertical_align(a, LV_ARCLABEL_TEXT_ALIGN_CENTER);
    lv_arclabel_set_text_horizontal_align(a, LV_ARCLABEL_TEXT_ALIGN_CENTER);
    lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE);
    return a;
}

// Arc labels have no text getter: the last text is kept in user_data (redraws are full-circle).
static void tn_arc_free_cb(lv_event_t *e) { lv_free(lv_obj_get_user_data(lv_event_get_target(e))); }
static void tn_arc_text(lv_obj_t *a, const char *t)
{
    char *prev = lv_obj_get_user_data(a);
    if (prev && strcmp(prev, t) == 0) return;
    if (!prev) lv_obj_add_event_cb(a, tn_arc_free_cb, LV_EVENT_DELETE, NULL);
    lv_free(prev);
    lv_obj_set_user_data(a, lv_strdup(t));
    lv_arclabel_set_text(a, t);
}

static lv_obj_t *tn_key(lv_obj_t *p, int cx, int cy, bool main, const char *sym, const char *id)
{
    return st_key(p, cx - 25, cy - 21, 50, 42, 12, main ? C_TEXT : C_SURF2, main ? C_BG : C_TEXT, TN16, sym, id, false);
}

// ---------- Home ----------
static lv_obj_t *tn_scale, *tn_pill, *tn_pill_l, *tn_notch, *tn_art, *tn_hole, *tn_big, *tn_big_cap, *tn_mail_pill, *tn_mail,
    *tn_time, *tn_title, *tn_sub, *tn_play;

static void tn_home(lv_obj_t *page)
{
    tn_scale = scale_new(page);
    tn_pill = tn_pointer(page, &tn_pill_l, &tn_notch);
    tn_art = st_art(page, 124, 80, 112, 112, true);
    lv_obj_set_style_border_width(tn_art, 4, 0);
    lv_obj_set_style_border_color(tn_art, C_SURF, 0);
    tn_hole = st_box(tn_art, 0, 0, 14, 14, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_center(tn_hole);
    tn_big = tn_c(page, &st_tn_num_88, C_AMBER, 180, 130, 0);
    tn_big_cap = tn_c(page, TN14, C_DIM, 180, 176, 0);
    lv_obj_set_style_text_letter_space(tn_big_cap, 3, 0);
    lv_label_set_text(tn_big_cap, "VOLUME");
    tn_mail_pill = st_box(page, 226, 74, 50, 26, C_MAIL, 13);
    tn_mail = label(tn_mail_pill, TN14, C_TEXT, "");
    dc_text(tn_mail, c_onmail);
    lv_obj_center(tn_mail);
    tn_time = tn_c(page, TN14, C_DIM, 94, 112, 0);
    tn_title = tn_c(page, TN16, C_TEXT, 180, 216, 210);
    tn_sub = tn_c(page, TN14, C_DIM, 180, 238, 220);
    tn_key(page, 122, 274, false, LV_SYMBOL_PREV, "prev");
    tn_play = lv_obj_get_child(tn_key(page, 180, 274, true, LV_SYMBOL_PAUSE, "playpause"), 0);
    tn_key(page, 238, 274, false, LV_SYMBOL_NEXT, "next");
    st_tap(page, 124, 80, 112, 112, "mute");
    build_bright_chip(page, 70);
}

static lv_obj_t *tn_in_new;

static void tn_home_render(void)
{
    if (!tn_scale) return;
    bool turning = st_turning();
    scale_set(tn_scale, s_vol, s_muted ? C_DIM : C_AMBER, C_DIM, c_line());
    char b[24];
    if (s_muted) snprintf(b, sizeof(b), "MUTED");
    else snprintf(b, sizeof(b), "VOL %d", s_vol);
    tn_pointer_set(tn_pill, tn_pill_l, tn_notch, s_muted ? C_DIM : C_AMBER, b);
    lv_opa_t art_opa = turning ? LV_OPA_30 : LV_OPA_COVER;
    if (lv_obj_get_style_opa(tn_art, 0) != art_opa) lv_obj_set_style_opa(tn_art, art_opa, 0);
    st_hide(tn_big, !turning);
    st_hide(tn_big_cap, !turning);
    st_textf(tn_big, "%d", s_vol);
    st_hide(tn_mail_pill, turning || !s_unread);
    st_textf(tn_mail, LV_SYMBOL_ENVELOPE " %d", LV_MIN(s_unread, 99));
    st_hide(tn_time, turning);
    st_text(tn_time, s_time_str);
    st_text(tn_title, st_track());
    if (*s_artist_str && *st_state(false)) st_textf(tn_sub, "%s · %s", st_state(false), s_artist_str);
    else st_text(tn_sub, *st_state(false) ? st_state(false) : s_artist_str);
    st_text(tn_play, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (tn_in_new) {
        if (s_unread) st_textf(tn_in_new, "%d new", s_unread);
        else st_text(tn_in_new, "");
    }
}

// ---------- System ----------
static lv_obj_t *tn_s_scale, *tn_s_pill, *tn_s_pill_l, *tn_s_notch, *tn_s_cell[GAUGE_MAX], *tn_s_l[GAUGE_MAX], *tn_s_v[GAUGE_MAX],
    *tn_s_pct[GAUGE_MAX], *tn_s_bar[GAUGE_MAX], *tn_net;

static void tn_system(lv_obj_t *page)
{
    tn_s_scale = scale_new(page);
    tn_s_pill = tn_pointer(page, &tn_s_pill_l, &tn_s_notch);
    lv_obj_set_width(tn_s_pill, 128);
    lv_obj_align(tn_s_pill, LV_ALIGN_TOP_MID, 0, 11);
    for (int k = 0; k < GAUGE_MAX; k++) {
        tn_s_cell[k] = plain(page, 100, 74);
        tn_s_l[k] = st_lbl(tn_s_cell[k], TN14, C_DIM, 0, 0, 100, LV_TEXT_ALIGN_LEFT);
        // Number and a small "%" in a row ("100%" in the big font is wider than the cell).
        lv_obj_t *row = plain(tn_s_cell[k], LV_SIZE_CONTENT, LV_SIZE_CONTENT);
        lv_obj_set_pos(row, 0, 18);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END, LV_FLEX_ALIGN_END);
        lv_obj_set_style_pad_column(row, 1, 0);
        tn_s_v[k] = label(row, &st_tn_num_44, C_TEXT, "");
        tn_s_pct[k] = label(row, TN16, C_DIM, "%");
        lv_obj_set_style_pad_bottom(tn_s_pct[k], 7, 0);
        tn_s_bar[k] = st_bar(tn_s_cell[k], 0, 68, 76, 4, C_TRACK, C_TEXT, 0);
    }
    tn_net = tn_c(page, TN14, C_DIM, 180, 276, 200);
    build_bright_chip(page, -60);   // the pointer pill shows the backlight here
}

static void tn_system_render(void)
{
    if (!tn_net) return;
    int br = display_get_brightness();
    scale_set(tn_s_scale, br, C_TEXT, C_DIM, c_line());
    char b[24];
    snprintf(b, sizeof(b), LV_SYMBOL_EYE_OPEN " LIGHT %d", br);
    tn_pointer_set(tn_s_pill, tn_s_pill_l, tn_s_notch, C_TEXT, b);
    int n = s_gauge_n ? s_gauge_n : 3;
    int cells = n + (s_fps > 0 && n < GAUGE_MAX);
    for (int k = 0; k < GAUGE_MAX; k++) {
        st_hide(tn_s_cell[k], k >= cells);
        if (k >= cells) continue;
        int x = k % 2 ? 196 : 84, y = k < 2 ? 92 : 176;
        if (cells == 3 && k == 2) x = 140;
        if (lv_obj_get_x(tn_s_cell[k]) != x || lv_obj_get_y(tn_s_cell[k]) != y) lv_obj_set_pos(tn_s_cell[k], x, y);
        bool fps = k == n;
        int v = fps ? s_fps : s_gauge_n ? s_gauge_v[k] : 0;
        if (fps) st_text(tn_s_l[k], "FPS");
        else if (s_fps > 0 && k == 1 && s_game_temp > 0) st_textf(tn_s_l[k], "%s · %d°", s_gauge_l[k], s_game_temp);
        else st_text(tn_s_l[k], s_gauge_n ? s_gauge_l[k] : (k == 0 ? "CPU" : k == 1 ? "RAM" : "DISK"));
        if (s_gauge_n || fps) st_textf(tn_s_v[k], "%d", v);
        else st_text(tn_s_v[k], "--");
        st_hide(tn_s_pct[k], fps || !s_gauge_n);
        st_bar_set(tn_s_bar[k], fps ? LV_MIN(v * 100 / 144, 100) : v);
    }
    st_text(tn_net, *s_net_str ? s_net_str : LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
}

// ---------- Inbox ----------
static void tn_inbox(lv_obj_t *page)
{
    lv_obj_t *ring = st_box(page, 24, 24, 312, 312, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_opa(ring, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(ring, 1, 0);
    dc(ring, LV_STYLE_BORDER_COLOR, 0, c_line);
    lv_obj_t *pl, *nt;
    lv_obj_t *pill = tn_pointer(page, &pl, &nt);
    tn_pointer_set(pill, pl, nt, C_MAIL, "INBOX");
    dc_text(pl, c_onmail);
    tn_in_new = tn_c(page, TN14, C_MAIL, 180, 68, 120);   // the pill names the page; this counts new ones
    st_inbox_status(page, TN14, 60, 80, 240);
    s_inbox_list = feed_create(page, &s_inbox_empty, "No messages yet");
    lv_obj_set_size(s_inbox_list, 262, 214);
    lv_obj_align(s_inbox_list, LV_ALIGN_TOP_MID, 0, 86);
    lv_obj_set_style_pad_row(s_inbox_list, 8, 0);
    lv_obj_set_style_text_font(s_inbox_empty, TN14, 0);
}

static lv_obj_t *tn_feed_item(lv_obj_t *list, const char *title, const char *body, lv_color_t accent)
{
    lv_obj_t *it = lv_obj_create(list);
    lv_obj_remove_style_all(it);
    lv_obj_set_size(it, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_border_side(it, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_width(it, 4, 0);
    lv_obj_set_style_border_color(it, accent, 0);
    lv_obj_set_style_pad_left(it, 12, 0);
    lv_obj_set_style_pad_ver(it, 4, 0);
    lv_obj_set_style_pad_row(it, 2, 0);
    lv_obj_set_flex_flow(it, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(it, LV_OBJ_FLAG_SCROLLABLE);
    char up[96];
    st_upper(up, sizeof(up), title);
    lv_obj_t *t = label(it, TN14, C_DIM, up);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_set_style_text_letter_space(t, 1, 0);
    lv_obj_t *b = label(it, TN16, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 2 * lv_font_get_line_height(TN16), 0);
    return it;
}

// ---------- approval screen ----------
// The three options sit on the top edge and turn with the knob; the chosen one is under the pointer.
static lv_obj_t *tn_ask_pill, *tn_ask_notch, *tn_opt[3], *tn_act, *tn_act_l;

static void tn_act_cb(lv_event_t *e)
{
    if (!s_ask_count || esp_timer_get_time() - s_ov_shown_us < 300000) return;
    ov_answer();
}

static void tn_overlay(void)
{
    lv_obj_t *ring = st_box(s_ov, 44, 44, 272, 272, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_opa(ring, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(ring, 1, 0);
    dc(ring, LV_STYLE_BORDER_COLOR, 0, c_line);
    for (int k = 0; k < 3; k++) {
        lv_obj_t *a = lv_arclabel_create(s_ov);
        lv_obj_set_size(a, 360, 360);
        lv_obj_set_pos(a, 0, 0);
        lv_obj_set_style_text_font(a, TN16, 0);
        lv_obj_set_style_text_letter_space(a, 2, 0);
        lv_arclabel_set_radius(a, 152);
        lv_arclabel_set_angle_size(a, 60);
        lv_arclabel_set_dir(a, LV_ARCLABEL_DIR_CLOCKWISE);
        lv_arclabel_set_text_vertical_align(a, LV_ARCLABEL_TEXT_ALIGN_CENTER);
        lv_arclabel_set_text_horizontal_align(a, LV_ARCLABEL_TEXT_ALIGN_CENTER);
        lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE);
        tn_opt[k] = a;
    }
    lv_obj_t *pl;
    tn_ask_pill = tn_pointer(s_ov, &pl, &tn_ask_notch);
    lv_obj_set_size(tn_ask_pill, 112, 30);
    lv_obj_align(tn_ask_pill, LV_ALIGN_TOP_MID, 0, 11);
    lv_obj_add_flag(pl, LV_OBJ_FLAG_HIDDEN);
    // x 100..260 at y 76: clear of the option names curving down the top edge on both sides.
    s_ov_project = tn_c(s_ov, TN14, C_CLAUDE, 180, 76, 160);
    st_ask_body(s_ov, 82, 90, 196, TN14, 4, C_TEXT);
    tn_act = st_box(s_ov, 106, 254, 148, 40, C_GREEN, 12);
    lv_obj_add_flag(tn_act, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_ext_click_area(tn_act, 6);
    lv_obj_add_event_cb(tn_act, tn_act_cb, LV_EVENT_CLICKED, NULL);
    tn_act_l = label(tn_act, TN16, C_TEXT, "");
    lv_obj_center(tn_act_l);
    lv_obj_t *hint = tn_c(s_ov, TN14, C_DIM, 180, 310, 0);
    lv_label_set_text(hint, "turn to choose");
    st_ask_queue(s_ov, TN14, 320);
}

static void tn_overlay_render(void)
{
    if (!s_ask_count || !tn_act) return;
    st_textf(s_ov_project, "Claude asks · %s", s_asks[0].project);
    bool focus = ASK_FOCUS;
    int sel = focus ? 1 : choice_pos();
    lv_color_t sc = focus ? C_ACCENT : st_choice_col(CHOICE_AT[sel]);
    st_bgcol(tn_ask_pill, sc);
    st_bgcol(tn_ask_notch, sc);
    for (int k = 0; k < 3; k++) {
        int c = CHOICE_AT[k];
        bool on = k == sel;
        st_hide(tn_opt[k], focus && k != 1);
        int mid = -90 + (k - sel) * 50;
        lv_arclabel_set_angle_start(tn_opt[k], mid - 30);
        lv_color_t col = on ? on_col(sc) : st_choice_col(c);
        if (!lv_color_eq(lv_obj_get_style_text_color(tn_opt[k], 0), col)) lv_obj_set_style_text_color(tn_opt[k], col, 0);
        tn_arc_text(tn_opt[k], focus ? "FOCUS" : st_choice_name(c, true));
    }
    lv_obj_move_foreground(tn_opt[sel]);   // over the pill
    st_bgcol(tn_act, sc);
    st_tcol(tn_act_l, on_col(sc));
    if (focus) st_text(tn_act_l, "tap to Focus");
    else st_textf(tn_act_l, "%s tap to %s", CHOICE_AT[sel] == 1 ? LV_SYMBOL_OK : CHOICE_AT[sel] == 0 ? LV_SYMBOL_CLOSE : ">_",
                  st_choice_name(CHOICE_AT[sel], false));
}

// ---------- game face ----------
static lv_obj_t *tn_g_scale, *tn_g_pill, *tn_g_pill_l, *tn_g_notch, *tn_g_fps, *tn_g_ms, *tn_g_val[GAME_BARS], *tn_g_title,
    *tn_g_mail_pill, *tn_g_mail, *tn_g_name;

static void tn_game(void)
{
    tn_g_scale = scale_new(s_game);
    tn_g_pill = tn_pointer(s_game, &tn_g_pill_l, &tn_g_notch);
    tn_g_fps = tn_c(s_game, &st_tn_num_88, C_GREEN, 180, 112, 0);
    tn_g_ms = tn_c(s_game, TN14, C_DIM, 180, 162, 0);
    lv_obj_set_style_text_letter_space(tn_g_ms, 1, 0);
    static const char *names[GAME_BARS] = {"CPU", "GPU", "RAM"};
    for (int k = 0; k < GAME_BARS; k++) {
        lv_obj_t *l = tn_c(s_game, TN14, C_DIM, 107 + k * 74, 192, 70);
        lv_label_set_text(l, names[k]);
        tn_g_val[k] = tn_c(s_game, TN16, C_TEXT, 107 + k * 74, 212, 74);
    }
    tn_g_title = tn_c(s_game, TN14, C_TEXT, 180, 248, 220);
    tn_g_mail_pill = st_box(s_game, 146, 266, 68, 30, C_MAIL, 10);
    tn_g_mail = label(tn_g_mail_pill, TN14, C_TEXT, "");
    dc_text(tn_g_mail, c_onmail);
    lv_obj_center(tn_g_mail);
    tn_g_name = tn_curved_bottom(s_game, C_TEXT, 160);
    dc_text(tn_g_name, c_gamehi);
}

static void tn_game_render(void)
{
    if (!tn_g_fps) return;
    scale_set(tn_g_scale, s_vol, s_muted ? C_DIM : C_AMBER, C_DIM, c_line());
    char b[128];
    if (s_muted) snprintf(b, sizeof(b), "MUTED");
    else snprintf(b, sizeof(b), "VOL %d", s_vol);
    tn_pointer_set(tn_g_pill, tn_g_pill_l, tn_g_notch, s_muted ? C_DIM : C_AMBER, b);
    bool live = s_game_linked;
    int f = s_game_fps_val;
    if (live) st_textf(tn_g_fps, "%d", f);
    else st_text(tn_g_fps, "--");
    st_tcol(tn_g_fps, live ? st_fps_col(f) : C_DIM);
    if (live) st_textf(tn_g_ms, "FPS · %s", s_game_ms_str);
    else st_text(tn_g_ms, "no link");
    for (int k = 0; k < GAME_BARS; k++) {
        st_load(b, sizeof(b), k, false);
        st_text(tn_g_val[k], b);
    }
    bool music = st_music();
    st_hide(tn_g_title, !music);
    st_textf(tn_g_title, "%s%s", s_playing ? LV_SYMBOL_PLAY " " : "", st_track());
    st_hide(tn_g_mail_pill, !s_unread);
    st_textf(tn_g_mail, LV_SYMBOL_ENVELOPE " %d", LV_MIN(s_unread, 99));
    snprintf(b, sizeof(b), "%s · " LV_SYMBOL_DOWN " PAGES", s_game_name_str);
    tn_arc_text(tn_g_name, b);
}

// ---------- sleep face: an hour scale turns past the pointer ----------
static lv_obj_t *tn_i_scale, *tn_i_clock, *tn_i_state, *tn_i_title, *tn_i_artist, *tn_i_bottom;

static void tn_idle(void)
{
    tn_i_scale = scale_new(s_idle);
    scale_t *s = SCL(tn_i_scale);
    s->lo = 0;
    s->hi = 48 * 60;
    s->tick = 15;
    s->major = 60;
    s->show = 192;
    s->label_min = -1;
    s->label_max = 192;
    s->deg = 40.0f / 60.0f;
    s->hours = true;
    s->split = false;
    s->r_out = 176;
    lv_obj_t *notch = st_box(s_idle, 174, 4, 12, 12, C_TEXT, 2);
    lv_obj_set_style_transform_rotation(notch, 450, 0);
    lv_obj_set_style_transform_pivot_x(notch, 6, 0);
    lv_obj_set_style_transform_pivot_y(notch, 6, 0);
    tn_i_clock = tn_c(s_idle, &st_tn_num_88, C_TEXT, 180, 166, 0);
    tn_i_state = tn_c(s_idle, TN14, C_GREEN, 180, 214, 260);   // usage / battery line: "…" when longer
    tn_i_title = tn_c(s_idle, TN16, C_TEXT, 180, 242, 230);
    tn_i_artist = tn_c(s_idle, TN14, C_DIM, 180, 264, 190);
    tn_i_bottom = tn_curved_bottom(s_idle, C_AMBER, 160);
    st_idle_icon(60);
}

static void tn_idle_render(void)
{
    if (!tn_i_scale) return;
    int h = 0, m = 0;
    float v = 0;
    if (sscanf(s_time_str, "%d:%d", &h, &m) == 2) v = 24 * 60 + h * 60 + m;   // middle copy of two days
    scale_set(tn_i_scale, v, C_DIM, C_DIM, mixc(C_TEXT, C_BG, 72));
    st_text(tn_i_clock, s_time_str);
    bool music = st_music();
    st_text(tn_i_state, music ? st_state(false) : st_idle_line());
    st_tcol(tn_i_state, s_playing ? C_GREEN : C_DIM);
    st_text(tn_i_title, music ? st_track() : "");
    st_text(tn_i_artist, music ? s_artist_str : "");
    char b[40];
    if (s_unread) snprintf(b, sizeof(b), "VOL %d  ·  " LV_SYMBOL_ENVELOPE " %d NEW", s_vol, LV_MIN(s_unread, 99));
    else if (s_muted) snprintf(b, sizeof(b), "MUTED");
    else snprintf(b, sizeof(b), "VOL %d", s_vol);
    tn_arc_text(tn_i_bottom, b);
}

// ---------- kit: Keys, Claude, Battery, Queue, toast (#12) ----------
static void tn_k_head(lv_obj_t *p, const char *title, dcol_fn accent)
{
    lv_obj_t *ring = st_box(p, 24, 24, 312, 312, C_BG, LV_RADIUS_CIRCLE);
    lv_obj_set_style_bg_opa(ring, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(ring, 1, 0);
    dc(ring, LV_STYLE_BORDER_COLOR, 0, c_line);
    lv_obj_t *pl, *nt;
    lv_obj_t *pill = tn_pointer(p, &pl, &nt);
    tn_pointer_set(pill, pl, nt, accent(), st_upper_tmp(title));
    dc_bg(pill, accent);
    dc_bg(nt, accent);
    dc_text(pl, st_on_of(accent));
}
static void tn_k_row(lv_obj_t *r, lv_color_t accent)   // accent rule down the left, as the Inbox
{
    lv_obj_set_style_border_side(r, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_width(r, 4, 0);
    lv_obj_set_style_border_color(r, accent, 0);
    lv_obj_set_style_radius(r, 0, 0);
    lv_obj_set_style_pad_left(r, 12, 0);
    lv_obj_set_style_pad_right(r, 4, 0);
}
static void tn_k_key(lv_obj_t *b)   // dial: thin ring
{
    lv_obj_set_style_bg_opa(b, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(b, C_SURF2, LV_STATE_PRESSED);
    lv_obj_set_style_border_width(b, 2, 0);
    lv_obj_set_style_border_color(b, C_TRACK, 0);
}
static const st_kit_t tn_kit = {
    .head = tn_k_head, .list_y = 86, .list_w = 262, .list_h = 214, .row_gap = 8, .row_pad = 4, .row = tn_k_row,
    .f1 = TN16, .f2 = TN14, .upper = true, .bar_h = 4, .bar_r = 2, .radius = 16, .ring_r = 156, .key = tn_k_key,
};

#define ST_TUNER {.name = "Tuner", .blurb = "a scale turns under a fixed pointer", \
    .home = tn_home, .home_render = tn_home_render, .system = tn_system, .system_render = tn_system_render, \
    .inbox = tn_inbox, .feed_item = tn_feed_item, .overlay = tn_overlay, .overlay_render = tn_overlay_render, \
    .game = tn_game, .game_render = tn_game_render, .idle = tn_idle, .idle_render = tn_idle_render, .kit = &tn_kit}
