// ---------- pages: the page table and the page kit (#13) ----------
// Included into ui.c after menu.inc: uses its statics directly.
//
// PAGES[] is the only place that knows the swipe pages. A new page is an id in ui.c's enum (its tile
// column) plus an entry here; ui.c makes its tile, swipe directions, page events, "goto", knob handling,
// page-name flash, sleep face line and host message routing from it, and menu.inc gives it a bubble.
// Its look comes from the style in use (7 styles x every theme) as long as it is built with the kp_*
// blocks below: they draw the header, rows, fonts, bars and focus ring in the style's language, with
// fixed-width one-line labels ("…" when longer) so nothing runs past the round bezel.
// Walkthrough: docs/ADDING-A-PAGE.md.

// ---------- page kit ----------
// A list page: the style's page header (title + accent mark) over a scrolling list of rows. The knob
// moves the highlight (the default when a page has no knob handler), a tap on a row with a `tap` id sends
// {"t":"btn","page":<page>,"id":<tap>} to the host.
// Kit functions a build without any kp page leaves unused: no warning for those.
#define KP_API static __attribute__((unused))

typedef struct {
    lv_obj_t *list, *empty;
    int focus;
    const char *empty_text;
} kp_list_t;
static kp_list_t s_kpl[PAGE_COUNT];

typedef struct {
    const char *title;   // main line (one line, "…" when longer)
    const char *sub;     // second line, NULL/"" = none (upper-case in the styles that do that)
    const char *value;   // short text on the right of the main line ("72%", "3 m"), NULL = none
    int bar;             // 0-100: a value bar under the text; -1 = none
    dcol_fn color;       // row mark, value and bar (a palette role: c_green, c_red...); NULL = page accent
    const char *tap;     // tap sends this id; NULL = not a button
} kp_row_t;

// Header + list on `page` for page `pg`. Returns the list (rows go in with kp_list_add).
KP_API lv_obj_t *kp_list_page(lv_obj_t *page, int pg, const char *empty_text)
{
    kp_list_t *k = &s_kpl[pg];
    k->focus = -1;
    k->empty_text = empty_text;
    if (KIT) {
        k->list = kit_page(page, PAGES[pg].title, PAGES[pg].accent, &k->empty, empty_text);
        if (KIT->ring_r) {   // a ring around the list (Orbit, Tuner): its bottom corners stay inside it
            float r = KIT->ring_r - 8, hw = KIT->list_w / 2.0f;
            int bottom = LCD_V_RES / 2 + (int)sqrtf(r * r - hw * hw);
            if (KIT->list_y + KIT->list_h > bottom) lv_obj_set_height(k->list, bottom - KIT->list_y);
        } else {   // the knob's outline on the last row keeps its bottom corners inside the round panel (as the Output sheet)
            int half = KIT->list_w / 2 - 1, r = LCD_H_RES / 2;
            int bottom = LCD_V_RES / 2 + (int)sqrtf((float)(r * r - half * half)) - 2;
            if (KIT->list_y + KIT->list_h > bottom + 1) lv_obj_set_height(k->list, bottom - KIT->list_y + 1);
        }
    } else {   // Halo: dot + title, the feed list under it
        lv_obj_t *status;
        page_header(page, PAGES[pg].title, PAGES[pg].accent(), &status);
        k->list = feed_create(page, &k->empty, empty_text);
        lv_obj_set_flex_align(k->list, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);   // empty text centred
    }
    return k->list;
}

// Drops every row (before filling the list again from a host message).
KP_API void kp_list_clear(int pg)
{
    kp_list_t *k = &s_kpl[pg];
    lv_obj_clean(k->list);
    k->empty = NULL;
}

static void kp_tap_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    send_btn(PAGES[s_page].name, (const char *)lv_event_get_user_data(e));
}
static void kp_tap_free_cb(lv_event_t *e) { lv_free(lv_event_get_user_data(e)); }

KP_API lv_obj_t *kp_list_add(int pg, const kp_row_t *r)
{
    kp_list_t *k = &s_kpl[pg];
    if (k->empty) {
        lv_obj_delete(k->empty);
        k->empty = NULL;
    }
    lv_color_t col = (r->color ? r->color : PAGES[pg].accent)();
    bool tap = r->tap && *r->tap;
    const lv_font_t *f1 = row_f1(), *f2 = row_f2();
    lv_obj_t *row;
    int w;
    if (KIT) {
        row = kit_row(k->list, col, tap);
        lv_obj_set_height(row, LV_SIZE_CONTENT);
        w = kit_inner(k->list, row);
    } else {   // Halo: a rounded card, as the Battery rows
        row = tap ? lv_button_create(k->list) : lv_obj_create(k->list);
        lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_style_bg_color(row, C_SURF, 0);
        lv_obj_set_style_bg_color(row, lv_color_lighten(C_SURF, 30), LV_STATE_PRESSED);
        lv_obj_set_style_radius(row, 12, 0);
        lv_obj_set_style_border_width(row, 0, 0);
        lv_obj_set_style_shadow_width(row, 0, 0);
        lv_obj_set_style_pad_all(row, 8, 0);
        lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
        w = 256 - 2 * 7 - 2 * 8;   // feed_create's list, its padding, the card's
    }
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(row, 4, 0);

    lv_obj_t *top = plain(row, w, lv_font_get_line_height(f1));
    int vw = 0;
    if (r->value && *r->value) {
        lv_point_t sz, ts;
        lv_text_get_size(&sz, r->value, f1, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
        lv_text_get_size(&ts, r->title ? r->title : "", f1, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
        // The title keeps at least 3/5 of the row; a value next to a short title may use the rest.
        vw = LV_MIN(sz.x, LV_MAX(w * 2 / 5, w - ts.x - 10));
        lv_obj_t *v = label(top, f1, col, r->value);
        lv_label_set_long_mode(v, LV_LABEL_LONG_DOT);
        lv_obj_set_size(v, vw, lv_font_get_line_height(f1));
        lv_obj_align(v, LV_ALIGN_RIGHT_MID, 0, 0);
        vw += 10;
    }
    lv_obj_t *t = label(top, f1, C_TEXT, r->title ? r->title : "");
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_size(t, w - vw, lv_font_get_line_height(f1));
    lv_obj_align(t, LV_ALIGN_LEFT_MID, 0, 0);
    if (r->sub && *r->sub) {
        lv_obj_t *s = label(row, f2, C_DIM, "");
        kit_sub(s, r->sub);
        lv_label_set_long_mode(s, LV_LABEL_LONG_DOT);
        lv_obj_set_size(s, w, lv_font_get_line_height(f2));
    }
    if (r->bar >= 0) kit_bar(row, w, LV_CLAMP(0, r->bar, 100), col);
    if (tap) {
        size_t n = strlen(r->tap) + 1;
        char *id = lv_malloc(n);
        memcpy(id, r->tap, n);
        lv_obj_add_event_cb(row, kp_tap_cb, LV_EVENT_CLICKED, id);
        lv_obj_add_event_cb(row, kp_tap_free_cb, LV_EVENT_DELETE, id);
    }
    return row;
}

// After the rows: the empty text when there are none, the highlight kept on the same row.
KP_API void kp_list_end(int pg)
{
    kp_list_t *k = &s_kpl[pg];
    int n = (int)lv_obj_get_child_count(k->list);
    if (!n) {
        k->empty = label(k->list, row_f2(), C_DIM, k->empty_text);
        k->focus = -1;
        return;
    }
    if (k->focus >= n) k->focus = n - 1;
    if (k->focus >= 0) focus_mark(lv_obj_get_child(k->list, k->focus), true);
}

// Default knob of a page: moves the highlight of its kp list.
static bool kp_list_knob(int steps)
{
    kp_list_t *k = &s_kpl[s_page];
    if (k->list && !k->empty) list_focus_move(k->list, &k->focus, steps);
    return true;
}

// ---------- the built-in pages ----------
static void knob_volume(int steps);
static void pg_theme_leave(void)
{
    if (!s_pv_open) theme_cancel(true);   // swiped away without Apply
}
static void pg_theme_enter(void)
{
    s_th_focus = theme_active_entry();
    s_sty_focus = s_style;
    theme_page_refresh();
    style_tab_refresh();
    if (!s_th.hint_done) {
        s_th.hint_done = 1;
        theme_store_save();
    }
}
static bool pg_theme_knob(int steps)
{
    if (s_th_mode) style_focus_step(steps);
    else theme_focus_step(steps);
    return true;
}

static void pg_home_build(lv_obj_t *page)
{
    if (ST->home) ST->home(page);
    else build_home(page);
}
static bool pg_home_knob(int steps)
{
    knob_volume(steps);
    return true;
}

static void pg_system_build(lv_obj_t *page)
{
    if (ST->system) ST->system(page);
    else build_system(page);
}
static bool pg_system_knob(int steps)   // backlight; no tick at the ends
{
    display_set_brightness(display_get_brightness() + steps * 5);
    lv_label_set_text_fmt(s_bright_lbl, LV_SYMBOL_EYE_OPEN "  %d%%", display_get_brightness());
    lv_obj_remove_flag(s_bright_lbl, LV_OBJ_FLAG_HIDDEN);
    lv_timer_reset(s_bright_timer);
    lv_timer_resume(s_bright_timer);
    if (ST->system_render) ST->system_render();   // Tuner's scale follows the backlight
    return display_get_brightness() > 0 && display_get_brightness() < 100;
}

static void pg_inbox_build(lv_obj_t *page)
{
    if (ST->inbox) ST->inbox(page);
    else build_inbox(page);
}
static bool pg_inbox_knob(int steps)
{
    if (!s_inbox_empty) list_focus_move(s_inbox_list, &s_inbox_focus, steps);
    return true;
}

static bool pg_claude_knob(int steps)
{
    if (!s_claude_empty) {
        list_focus_move(s_claude_list, &s_sess_focus, steps);
        ctx_render();
    }
    return true;
}

static bool pg_bt_knob(int steps)
{
    if (!s_bt_empty) list_focus_move(s_bt_list, &s_bt_focus, steps);
    return true;
}

#ifdef KP_DEMO_PAGE
// ---------- demo page: acceptance test of the framework (sim only, tools/sim/newpage.sh) ----------
// Everything a new page needs: its enum id in ui.c, this code and its PAGES[] entry. Host message:
// {"t":"demo","items":[{"n":"name","s":"second line","v":"72%","p":72,"id":"tap id"}, ...]}
#define DEMO_MAX 8
static int s_demo_n;
static char s_demo_first[32];

static void pg_demo_build(lv_obj_t *page) { kp_list_page(page, PG_DEMO, "Nothing to do"); }

static void pg_demo_msg(const cJSON *m)
{
    kp_list_clear(PG_DEMO);
    s_demo_n = 0;
    const cJSON *it;
    cJSON_ArrayForEach(it, cJSON_GetObjectItem(m, "items"))
    {
        if (s_demo_n == DEMO_MAX) break;
        int p = json_has(it, "p") ? json_int(it, "p", 0) : -1;
        kp_row_t r = {.title = json_str(it, "n", "?"), .sub = json_str(it, "s", NULL), .value = json_str(it, "v", NULL),
                      .bar = p, .color = p < 0 ? NULL : p <= 15 ? c_red : NULL, .tap = json_str(it, "id", NULL)};
        kp_list_add(PG_DEMO, &r);
        if (!s_demo_n++) snprintf(s_demo_first, sizeof(s_demo_first), "%s", r.title);
    }
    kp_list_end(PG_DEMO);
    menu_refresh();
    idle_refresh();
}

static void pg_demo_live(char *b, size_t n)
{
    if (s_demo_n) snprintf(b, n, "%d · %s", s_demo_n, s_demo_first);
    else snprintf(b, n, "Nothing to do");
}
static void pg_demo_badge(char *b, size_t n, lv_color_t *col)
{
    if (s_demo_n) snprintf(b, n, "%d", s_demo_n);
}
static void pg_demo_idle(char *b, size_t n)
{
    if (s_demo_n) snprintf(b, n, "%d task%s", s_demo_n, s_demo_n == 1 ? "" : "s");
    else snprintf(b, n, "Nothing to do");
}
#endif

// FNV-1a over strings: the ports rebuild their lists only when this hash of the content changes.
KP_API uint32_t kp_fnv(uint32_t h, const char *s)
{
    for (; s && *s; s++) h = (h ^ (uint8_t)*s) * 16777619u;
    return (h ^ 0xff) * 16777619u;
}

#ifdef CONFIG_KP_PORT_JOG
#include "ports/jog.inc"
#endif
#ifdef CONFIG_KP_PORT_HA
#include "ports/ha.inc"
#endif
#ifdef CONFIG_KP_PORT_PRINTER
#include "ports/printer.inc"
#endif

// ---------- the table ----------
static const page_def_t PAGES[PAGE_COUNT] = {
    [PG_THEME] = {.name = "theme", .title = "Theme", .accent = c_accent, .build = build_theme,
                  .knob = pg_theme_knob, .enter = pg_theme_enter, .leave = pg_theme_leave},
    [PG_HOME] = {.name = "home", .title = "Home", .accent = c_amber, .build = pg_home_build, .knob = pg_home_knob},
    [PG_SYSTEM] = {.name = "system", .title = "System", .accent = c_teal, .build = pg_system_build, .knob = pg_system_knob},
    [PG_INBOX] = {.name = "inbox", .title = "Inbox", .accent = c_mail, .build = pg_inbox_build, .knob = pg_inbox_knob,
                  .enter = unread_changed},
    [PG_CLAUDE] = {.name = "claude", .title = "Claude", .accent = c_claude, .build = build_claude, .knob = pg_claude_knob},
    [PG_BT] = {.name = "bt", .title = "Battery", .accent = c_green, .build = build_bt, .knob = pg_bt_knob},
#ifdef CONFIG_KP_PORT_JOG
    [PG_JOG] = {.name = "jog", .title = "Jog", .accent = c_accent, .build = pg_jog_build, .knob = pg_jog_knob,
                .enter = pg_jog_enter, .leave = pg_jog_leave, .menu_sym = LV_SYMBOL_UP LV_SYMBOL_DOWN,
                .menu_live = pg_jog_live, .idle_line = pg_jog_idle},
#endif
#ifdef CONFIG_KP_PORT_HA
    [PG_HA] = {.name = "ha", .title = "Smart home", .accent = c_amber, .build = pg_ha_build, .knob = pg_ha_knob,
               .leave = pg_ha_leave, .menu_draw = pg_ha_draw, .menu_live = pg_ha_live, .idle_line = pg_ha_idle,
               .msg = "ha", .on_msg = pg_ha_msg},
#endif
#ifdef CONFIG_KP_PORT_PRINTER
    [PG_PRINTER] = {.name = "printer", .title = "Printer", .accent = c_blue, .build = pg_printer_build, .knob = pg_printer_knob,
                    .leave = pg_printer_leave, .menu_draw = pg_printer_draw, .menu_live = pg_printer_live,
                    .menu_badge = pg_printer_badge, .idle_line = pg_printer_idle, .msg = "printer", .on_msg = pg_printer_msg},
#endif
#ifdef KP_DEMO_PAGE
    [PG_DEMO] = {.name = "demo", .title = "Tasks", .accent = c_teal, .build = pg_demo_build,
                 .menu_sym = LV_SYMBOL_OK, .menu_live = pg_demo_live, .menu_badge = pg_demo_badge,
                 .idle_line = pg_demo_idle, .msg = "demo", .on_msg = pg_demo_msg},
#endif
};
