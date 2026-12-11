// ---------- main menu: Apple Watch style honeycomb (#15) ----------
// Included into ui.c (after the audio sheet): uses its statics directly.
//
// A small honeycomb button at the bottom of every page (where the page dots were) opens the menu; a
// long press on an empty spot opens it too. The menu is a honeycomb of round bubbles: the focused one
// sits in the middle at full size, the others shrink toward the edge (fisheye). Each knob notch moves
// the focus to the next bubble and the honeycomb glides all the way so the focused one is in the middle
// (MN_CY). The knob walks one continuous spiral by position (mn_build_walk): Home, the first ring
// clockwise, then the outer ring clockwise from where the first ended, skipping empty slots, so every
// notch lands on a neighbouring bubble; past the last item it wraps to the first (and back) with a
// stronger haptic. A finger drag pans the honeycomb (the focus follows the bubble nearest the middle);
// on release that bubble glides to the middle. A tap (under ~8 px of movement) on any bubble opens it,
// the ✕ (or the menu button's spot, or 4 s untouched) closes it on the page it came from.
// While the menu is up the knob never touches the volume or the backlight, and a turn within 1 s of
// closing is ignored too. Layout, sizes, badges and behaviour are the same in every style; only the
// bubble drawing, the fonts and the name tag come from the style.
//
// Everything is drawn by one full-screen object (menu_draw_cb): colours are computed from the palette
// at draw time, so a theme change needs no bookkeeping.

enum { MI_HOME, MI_INBOX, MI_CLAUDE, MI_BT, MI_QUEUE, MI_SYSTEM, MI_AUDIO, MI_COLORS, MI_STYLE, MI_SLEEP, MI_FIXED };
// Pages with a menu symbol in PAGES[] (pages.inc, #13) get a bubble each after these, up to MI_EXTRA_MAX.
#define MI_EXTRA_MAX 5
#define MI_MAX (MI_FIXED + MI_EXTRA_MAX)
static int s_mi_n = MI_FIXED;           // bubbles in use
#define MI_N s_mi_n
static int8_t s_mi_pg[MI_MAX];          // the page an extra bubble opens (-1: a built-in item)
static bool mi_extra(int i) { return i >= MI_FIXED; }
static bool mi_neutral(int i) { return i >= MI_COLORS && !mi_extra(i); }   // settings: no colour of their own
static const char *const MI_NAME[MI_FIXED] = {"Home", "Inbox", "Claude", "Battery", "Queue",
                                          "System", "Audio", "Colors", "Style", "Sleep"};
// Axial honeycomb coordinates (q, r), Home in the middle. Slots are stable per item; the knob's walk
// order is derived from the positions (s_mi_walk), not from the enum.
static const int8_t MI_AX[MI_FIXED][2] = {{0, 0}, {1, -1}, {1, 0}, {0, 1}, {-1, 1}, {-1, 0}, {0, -1}, {1, -2}, {2, -1}, {-2, 1}};
// Free slots of the outer ring for the extra bubbles, top side first (the name tag owns the bottom).
static const int8_t MI_AX_EXTRA[MI_EXTRA_MAX][2] = {{-1, -1}, {2, -2}, {0, -2}, {2, 0}, {-2, 0}};
static const char *mi_name(int i) { return mi_extra(i) ? PAGES[s_mi_pg[i]].title : MI_NAME[i]; }

#define MN_CY      150   // middle of the honeycomb (the focused bubble)
#define MN_SPACE   92    // distance between neighbouring bubbles
#define MN_D       70    // bubble size before the fisheye
#define MN_DF      80    // the focused bubble
#define MN_RMAX    142   // fisheye: bubble centres stay within this distance of the middle...
#define MN_RDOWN   50    // ...this much less straight down (the name tag)
#define MN_TAG_Y   252   // name tag (name + live line) top
#define MN_X_Y     316   // ✕ centre (44 px touch target, 24 px inside the edge)
#define MN_X_D     36
#define MN_IDLE_MS 4000  // untouched this long: 1 s dim, then the menu closes
#define MN_DIM_MS  1000
#define MN_GUARD_US 1000000   // knob ignored this long after the menu closed without opening a page

static lv_obj_t *s_menu;            // full-screen drawing + touch
static lv_obj_t *s_mbtn, *s_mbtn_pill, *s_mbtn_lbl, *s_mbtn_dot[3], *s_mbtn_dots;   // the menu button on the pages
static lv_timer_t *s_menu_timer, *s_mbtn_flash_timer;
static int s_mi_focus, s_mi_here;
static uint8_t s_mi_walk[MI_MAX], s_mi_wpos[MI_MAX];   // knob walk: walk index -> item, item -> walk index
static bool s_mn_drag, s_mn_dragged;   // finger panning / the press moved (so no tap on release)
static int32_t s_mn_dx0, s_mn_dy0, s_mn_lx, s_mn_ly;   // press point, last point
#define MN_TAP_PX 8   // focused item, item of the page the menu came from
static float s_mn_px, s_mn_py;      // honeycomb pan (pixels, axial origin = Home)
static float s_mn_from_x, s_mn_from_y;
static int64_t s_menu_closed_us;
static int64_t s_menu_guard_us = MN_GUARD_US;
static int32_t s_mbtn_press_y;

typedef struct { int16_t x, y, d; } mn_pos_t;
static mn_pos_t s_mn_pos[MI_MAX];

static bool menu_open_now(void) { return s_menu && !lv_obj_has_flag(s_menu, LV_OBJ_FLAG_HIDDEN); }
static void menu_refresh(void) { if (menu_open_now()) lv_obj_invalidate(s_menu); }

static void mn_pan_target(int i, float *x, float *y);

static void mn_ax_px(int i, float *x, float *y)
{
    const int8_t *ax = mi_extra(i) ? MI_AX_EXTRA[i - MI_FIXED] : MI_AX[i];
    float q = ax[0], r = ax[1];
    *x = MN_SPACE * (q + r / 2.0f);
    *y = MN_SPACE * 0.866f * r;
}

// Fisheye: distances from the middle are squeezed smoothly (tanh), so far bubbles crowd toward the
// edge and shrink while near ones keep their spacing. Below the middle the edge comes in, to keep clear
// of the name tag; every bubble stays inside the round panel.
// A bubble stays inside the round panel (8 px margin) and above the name tag. d includes the bubble's
// decoration (focus ring, Bento frame, "you are here" ring): see mn_pad.
static void mn_keep_in(float *x, float *y, float d)
{
    if (LV_ABS(*x - LCD_H_RES / 2) < 84 + d / 2 && *y > MN_TAG_Y - 6 - d / 2) *y = MN_TAG_Y - 6 - d / 2;
    float px = *x - LCD_H_RES / 2, py = *y - LCD_V_RES / 2, pd = sqrtf(px * px + py * py), lim = LCD_H_RES / 2 - 8 - d / 2;
    if (pd > lim) { *x = LCD_H_RES / 2 + px * lim / pd; *y = LCD_V_RES / 2 + py * lim / pd; }
}

// Style ids in STYLES[] order.
enum { STY_HALO, STY_HEADLINE, STY_BENTO, STY_DOTMATRIX, STY_HIFI, STY_TUNER, STY_ORBIT };

// Extra size (both sides together) a bubble's drawing takes beyond its d: the focus ring / frame / orbit,
// the "you are here" ring, Bento's rounded squares (corners reach past the circle). Spacing and the
// edge use it, so decorations never run into a neighbour or the bezel.
static float mn_pad(int i, float d)
{
    bool foc = i == s_mi_focus;
    float p = 0;
    switch (s_style) {
    case STY_HALO: case STY_TUNER: p = foc ? 14 : 0; break;
    case STY_BENTO: p = foc ? 10 : d * 0.16f; break;
    case STY_ORBIT: p = foc ? 26 : 0; break;
    default: break;
    }
    if (i == s_mi_here && !foc) p = LV_MAX(p, 10);
    return p;
}

static void menu_layout(void)
{
    float X[MI_MAX], Y[MI_MAX], D[MI_MAX], P[MI_MAX];
    for (int i = 0; i < MI_N; i++) {
        float x, y;
        mn_ax_px(i, &x, &y);
        float dx = x - s_mn_px, dy = y - s_mn_py, dist = sqrtf(dx * dx + dy * dy);
        float ux = dist > 0.5f ? dx / dist : 0, uy = dist > 0.5f ? dy / dist : 0;
        float rm = MN_RMAX - (uy > 0 ? MN_RDOWN * uy * uy : 0);
        float rr = rm * tanhf(dist / rm), q = rr / MN_RMAX;
        float d = MN_D * (1.0f - 0.58f * q * q);
        if (i == s_mi_focus) d = MN_DF;
        X[i] = LCD_H_RES / 2 + ux * rr;
        Y[i] = MN_CY + uy * rr;
        D[i] = d;
        P[i] = mn_pad(i, d);
        mn_keep_in(&X[i], &Y[i], d + P[i]);
    }
    // Squeezed bubbles can still touch: push overlapping pairs apart (the focused one stays put).
    for (int it = 0; it < 40; it++)
        for (int a = 0; a < MI_N; a++)
            for (int b = a + 1; b < MI_N; b++) {
                float ex = X[b] - X[a], ey = Y[b] - Y[a], dd = sqrtf(ex * ex + ey * ey);
                float over = (D[a] + P[a] + D[b] + P[b]) / 2 + 3 - dd;
                if (over <= 0) continue;
                if (dd < 0.5f) { ex = 1; ey = 0; dd = 1; }
                float wa = a == s_mi_focus ? 0 : b == s_mi_focus ? 1 : 0.5f, wb = 1 - wa;
                X[a] -= ex / dd * over * wa; Y[a] -= ey / dd * over * wa;
                X[b] += ex / dd * over * wb; Y[b] += ey / dd * over * wb;
                mn_keep_in(&X[a], &Y[a], D[a] + P[a]);
                mn_keep_in(&X[b], &Y[b], D[b] + P[b]);
            }
    // Pinned between the edge, the name tag and the focused bubble, a pair can still overlap: those
    // bubbles get smaller instead (never below 24 px).
    for (int it = 0; it < 8; it++)
        for (int a = 0; a < MI_N; a++)
            for (int b = a + 1; b < MI_N; b++) {
                float ex = X[b] - X[a], ey = Y[b] - Y[a];
                float over = (D[a] + P[a] + D[b] + P[b]) / 2 + 3 - sqrtf(ex * ex + ey * ey);
                if (over <= 0) continue;
                float wa = a == s_mi_focus ? 0 : b == s_mi_focus ? 1 : 0.5f, wb = 1 - wa;
                D[a] = LV_MAX(24, D[a] - over * wa);
                D[b] = LV_MAX(24, D[b] - over * wb);
                P[a] = mn_pad(a, D[a]);
                P[b] = mn_pad(b, D[b]);
            }
    for (int i = 0; i < MI_N; i++) {
        s_mn_pos[i].x = (int16_t)lroundf(X[i]);
        s_mn_pos[i].y = (int16_t)lroundf(Y[i]);
        s_mn_pos[i].d = (int16_t)lroundf(D[i]);
    }
}

static void mn_pan_target(int i, float *x, float *y)
{
    mn_ax_px(i, x, y);   // all the way: the focused bubble sits in the middle
}

// Knob walk: Home, then each hex ring clockwise (screen angle grows clockwise, y is down). Ring 1 starts
// at Inbox's angle; every further ring starts at the angle where the ring before it ended.
static int mn_hexring(int i)
{
    const int8_t *ax = mi_extra(i) ? MI_AX_EXTRA[i - MI_FIXED] : MI_AX[i];
    return LV_MAX(LV_ABS(ax[0]), LV_MAX(LV_ABS(ax[1]), LV_ABS(ax[0] + ax[1])));
}

static float mn_deg(int i)
{
    float x, y;
    mn_ax_px(i, &x, &y);
    float a = atan2f(y, x) * 57.29578f;
    return a < 0 ? a + 360 : a;
}

static void mn_build_walk(void)
{
    int n = 0;
    s_mi_walk[n++] = MI_HOME;
    float ref = mn_deg(MI_INBOX) - 0.5f;
    for (int ring = 1; ring < 6; ring++) {
        int first = n;
        float off[MI_MAX];
        for (int i = 0; i < MI_N; i++) {
            if (mn_hexring(i) != ring) continue;
            float o = mn_deg(i) - ref;
            while (o < 0) o += 360;
            while (o >= 360) o -= 360;
            int k = n++;   // insertion sort by offset
            while (k > first && off[k - 1] > o) { off[k] = off[k - 1]; s_mi_walk[k] = s_mi_walk[k - 1]; k--; }
            off[k] = o;
            s_mi_walk[k] = (uint8_t)i;
        }
        if (n > first) ref = mn_deg(s_mi_walk[n - 1]) - 0.5f;
    }
    for (int k = 0; k < n; k++) s_mi_wpos[s_mi_walk[k]] = (uint8_t)k;
}

// The item whose bubble is nearest the pan point (the middle of the screen).
static int mn_nearest(void)
{
    int best = 0;
    float bd = 1e9f;
    for (int i = 0; i < MI_N; i++) {
        float x, y;
        mn_ax_px(i, &x, &y);
        float d = (x - s_mn_px) * (x - s_mn_px) + (y - s_mn_py) * (y - s_mn_py);
        if (d < bd) { bd = d; best = i; }
    }
    return best;
}

// ---------- live data ----------
static lv_color_t mi_color(int i)
{
    switch (i) {
    case MI_HOME: case MI_QUEUE: return C_AMBER;
    case MI_INBOX: return C_MAIL;
    case MI_CLAUDE: return C_CLAUDE;
    case MI_BT: return C_GREEN;
    case MI_SYSTEM: return C_TEAL;
    case MI_AUDIO: return C_BLUE;
    default: return mi_extra(i) ? PAGES[s_mi_pg[i]].accent() : C_DIM;
    }
}

static int bt_lowest(void)
{
    int lo = -1;
    for (int i = 0; i < s_bt_n; i++)
        if (lo < 0 || s_bt_pct[i] < s_bt_pct[lo]) lo = i;
    return lo;
}
static bool bt_low(void) { int lo = bt_lowest(); return lo >= 0 && s_bt_pct[lo] <= 15 && !s_bt_chg[lo]; }
static bool claude_waiting(void) { return s_claude_wait[0] || s_ask_count; }

// Badge text ("" = none): a count only for unread messages; Claude waiting "!", a low battery its percent.
static void mi_badge(int i, char *b, size_t n, lv_color_t *col)
{
    b[0] = 0;
    if (i == MI_INBOX && s_unread) {
        snprintf(b, n, s_unread > 99 ? "99+" : "%d", s_unread);
        *col = C_MAIL;
    } else if (i == MI_CLAUDE && claude_waiting()) {
        snprintf(b, n, "!");
        *col = C_AMBER;
    } else if (i == MI_BT && bt_low()) {
        snprintf(b, n, "%d%%", s_bt_pct[bt_lowest()]);
        *col = C_RED;
    } else if (mi_extra(i) && PAGES[s_mi_pg[i]].menu_badge) {
        *col = PAGES[s_mi_pg[i]].accent();
        PAGES[s_mi_pg[i]].menu_badge(b, n, col);
        if (n > 4) b[3] = 0;   // 3 characters at most ("99+"): a wider badge runs into its neighbours and the bezel
    }
}

// Second line of the name tag: what the page has right now. tail (may stay ""): a part that must stay
// readable when the line is cut ("…" goes before it), e.g. the battery percent after a long name.
static void mi_live(int i, char *b, size_t n, char *tail, size_t tn)
{
    b[0] = 0;
    tail[0] = 0;
    switch (i) {
    case MI_HOME:
        if (s_muted) snprintf(b, n, "Muted");
        else if (*s_track) snprintf(b, n, "%d%% · %s", s_vol, s_track);
        else snprintf(b, n, "Volume %d%%", s_vol);
        break;
    case MI_INBOX: s_unread ? snprintf(b, n, "%d new", s_unread) : snprintf(b, n, "No new messages"); break;
    case MI_CLAUDE:
        if (s_ask_count) snprintf(b, n, "Approval waiting");
        else if (s_claude_wait[0]) { snprintf(b, n, "%s", s_claude_wait); snprintf(tail, tn, " waiting"); }
        else if (s_sess_count) snprintf(b, n, "%d session%s", s_sess_count, s_sess_count == 1 ? "" : "s");
        else snprintf(b, n, "No sessions");
        break;
    case MI_BT: {
        int lo = bt_lowest();
        if (lo < 0) snprintf(b, n, "No devices");
        else { snprintf(b, n, "%s", s_bt_short[lo]); snprintf(tail, tn, " %d%%", s_bt_pct[lo]); }
        break;
    }
    case MI_QUEUE: s_queue_n ? snprintf(b, n, "%d up next", s_queue_n) : snprintf(b, n, "Nothing queued"); break;
    case MI_SYSTEM: snprintf(b, n, "CPU %d%%", s_cpu); break;
    case MI_AUDIO: snprintf(b, n, "%s", s_aud_cur >= 0 && s_aud_cur < s_aud_cnt ? s_aud_n[s_aud_cur] : "Output"); break;
    case MI_COLORS: current_desc(b, n); break;
    case MI_STYLE: snprintf(b, n, "%s", ST->name); break;
    case MI_SLEEP: snprintf(b, n, "Clock face"); break;
    default:
        if (mi_extra(i) && PAGES[s_mi_pg[i]].menu_live) PAGES[s_mi_pg[i]].menu_live(b, n);
        break;
    }
}

// Where the menu opens: the page on screen.
static int mi_here(void)
{
    if (s_in_queue) return MI_QUEUE;
    switch (s_page) {
    case PG_THEME: return s_th_mode ? MI_STYLE : MI_COLORS;
    case PG_INBOX: return MI_INBOX;
    case PG_CLAUDE: return MI_CLAUDE;
    case PG_BT: return MI_BT;
    case PG_SYSTEM: return MI_SYSTEM;
    case PG_HOME: return MI_HOME;
    }
    for (int i = MI_FIXED; i < MI_N; i++)
        if (s_mi_pg[i] == s_page) return i;
    return MI_HOME;
}

// ---------- drawing ----------
static void mn_rect(lv_layer_t *L, int x1, int y1, int x2, int y2, int radius, lv_color_t c, lv_opa_t opa)
{
    lv_draw_rect_dsc_t d;
    lv_draw_rect_dsc_init(&d);
    d.radius = radius;
    d.bg_color = c;
    d.bg_opa = opa;
    lv_area_t a = {x1, y1, x2, y2};
    lv_draw_rect(L, &d, &a);
}
static void mn_circle(lv_layer_t *L, int x, int y, int d, lv_color_t c)
{
    mn_rect(L, x - d / 2, y - d / 2, x - d / 2 + d - 1, y - d / 2 + d - 1, LV_RADIUS_CIRCLE, c, LV_OPA_COVER);
}
static void mn_ring(lv_layer_t *L, int x, int y, int d, int w, lv_color_t c)
{
    lv_draw_arc_dsc_t a;
    lv_draw_arc_dsc_init(&a);
    a.center.x = x;
    a.center.y = y;
    a.radius = (uint16_t)(d / 2);
    a.width = w;
    a.start_angle = 0;
    a.end_angle = 360;
    a.color = c;
    lv_draw_arc(L, &a);
}
static void mn_line(lv_layer_t *L, float x1, float y1, float x2, float y2, int w, lv_color_t c)
{
    lv_draw_line_dsc_t l;
    lv_draw_line_dsc_init(&l);
    l.p1.x = (lv_value_precise_t)x1;
    l.p1.y = (lv_value_precise_t)y1;
    l.p2.x = (lv_value_precise_t)x2;
    l.p2.y = (lv_value_precise_t)y2;
    l.width = w;
    l.color = c;
    l.round_start = l.round_end = 1;
    lv_draw_line(L, &l);
}
// Text centred on (x, y); max_w > 0 clips it there (the caller checked it fits, or accepts "…").
static void mn_text(lv_layer_t *L, const lv_font_t *f, lv_color_t c, int x, int y, int max_w, const char *t)
{
    lv_draw_label_dsc_t d;
    lv_draw_label_dsc_init(&d);
    d.font = f;
    d.color = c;
    d.text = t;
    d.align = LV_TEXT_ALIGN_CENTER;
    d.flag = LV_TEXT_FLAG_NONE;
    int h = lv_font_get_line_height(f);
    lv_area_t a = {x - max_w / 2, y - h / 2, x - max_w / 2 + max_w - 1, y - h / 2 + h - 1};
    lv_draw_label(L, &d, &a);
}
static int mn_text_w(const lv_font_t *f, const char *t)
{
    lv_point_t sz;
    lv_text_get_size(&sz, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    return sz.x;
}
// One line that ends in "…" when wider than w (the name tag's live line); tail stays whole after the "…".
static void mn_text_fit(lv_layer_t *L, const lv_font_t *f, lv_color_t c, int x, int y, int w, const char *t, const char *tail)
{
    char b[176];   // t (< 112 bytes) + "…" + tail (< 24)
    snprintf(b, sizeof(b), "%s%s", t, tail);
    if (mn_text_w(f, b) > w) {
        size_t n = strlen(t), tl = strlen(tail);
        if (n > 111) n = 111;
        if (tl > 23) tl = 23;
        while (n > 0) {
            do { n--; } while (n > 0 && ((unsigned char)b[n] & 0xC0) == 0x80);   // whole UTF-8 characters
            memcpy(b + n, "\xE2\x80\xA6", 3);   // …
            memcpy(b + n + 3, tail, tl);
            b[n + 3 + tl] = 0;
            if (mn_text_w(f, b) <= w) break;
        }
    }
    mn_text(L, f, c, x, y, w, b);
}

#ifdef CONFIG_KP_PORT_ICONS
// The KnobOS-style two-layer icon of a bubble (kp_icon.h), or -1.
static int mn_glyph(int i)
{
    switch (i) {
    case MI_HOME: return KP_ICON_HOME;
    case MI_INBOX: return KP_ICON_INBOX;
    case MI_CLAUDE: return KP_ICON_CLAUDE;
    case MI_BT: return KP_ICON_BATT_4;
    case MI_QUEUE: return KP_ICON_QUEUE;
    case MI_SYSTEM: return KP_ICON_SYSTEM;
    case MI_AUDIO: return KP_ICON_VOLUME;
    case MI_COLORS: return KP_ICON_THEME;
    case MI_STYLE: return KP_ICON_STYLE;
    case MI_SLEEP: return KP_ICON_SLEEP;
    default: return mi_extra(i) ? kp_icon_for_page(PAGES[s_mi_pg[i]].name) : -1;
    }
}
#endif

// Icons: the KnobOS two-layer glyphs (CONFIG_KP_PORT_ICONS), else the font's symbols where one fits and
// small drawings for the rest.
static void mn_icon(lv_layer_t *L, int i, int x, int y, int d, lv_color_t c, lv_color_t fill)
{
#ifdef CONFIG_KP_PORT_ICONS
    int g = mn_glyph(i);
    if (g >= 0) {
        // Ink in the accent colour (outlined bubbles): body in the text colour, accent layer in the accent.
        // Ink on a filled bubble: body in the ink, accent layer a softer mix of ink and bubble.
        lv_color_t base = c, acc = mixc(c, fill, 45);
        if (lv_color_eq(c, mi_color(i))) { base = C_TEXT; acc = c; }
        kp_icon_draw(L, (kp_icon_t)g, x, y, d * 70 / 100, base, acc);
        return;
    }
#endif
    if (mi_extra(i) && PAGES[s_mi_pg[i]].menu_draw) {
        PAGES[s_mi_pg[i]].menu_draw(L, x, y, d, c, fill);
        return;
    }
    const char *sym = i == MI_HOME ? LV_SYMBOL_HOME : i == MI_INBOX ? LV_SYMBOL_ENVELOPE : i == MI_BT ? LV_SYMBOL_BATTERY_FULL
                    : i == MI_QUEUE ? LV_SYMBOL_LIST : i == MI_AUDIO ? LV_SYMBOL_VOLUME_MAX
                    : mi_extra(i) ? PAGES[s_mi_pg[i]].menu_sym : NULL;
    if (sym) {
        const lv_font_t *f = d >= 60 ? &kp_font_28 : d >= 44 ? &kp_font_20 : d >= 34 ? &kp_font_16 : &kp_font_14;
        mn_text(L, f, c, x, y, d, sym);
        return;
    }
    float s = d * (d >= 60 ? 0.17f : 0.22f);   // half size of the drawing
    int w = d >= 50 ? 3 : 2;
    switch (i) {
    case MI_CLAUDE:   // six-armed asterisk
        for (int k = 0; k < 3; k++) {
            float a = (float)M_PI / 2 + k * (float)M_PI / 3, cx = cosf(a) * s * 1.1f, cy = sinf(a) * s * 1.1f;
            mn_line(L, x - cx, y - cy, x + cx, y + cy, w, c);
        }
        break;
    case MI_SYSTEM: {   // 3 x 3 grid
        int u = LV_MAX(3, (int)(s * 0.52f)), g = LV_MAX(1, u / 3), t = 3 * u + 2 * g;
        for (int r = 0; r < 3; r++)
            for (int q = 0; q < 3; q++) {
                int x1 = x - t / 2 + q * (u + g), y1 = y - t / 2 + r * (u + g);
                mn_rect(L, x1, y1, x1 + u - 1, y1 + u - 1, 1, c, LV_OPA_COVER);
            }
        break;
    }
    case MI_COLORS: {   // half-filled disc
        int r = (int)(s * 1.05f);
        mn_ring(L, x, y, 2 * r, 2, c);
        lv_draw_arc_dsc_t a;
        lv_draw_arc_dsc_init(&a);
        a.center.x = x;
        a.center.y = y;
        a.radius = (uint16_t)r;
        a.width = r;
        a.start_angle = 90;
        a.end_angle = 270;
        a.color = c;
        lv_draw_arc(L, &a);
        break;
    }
    case MI_STYLE:   // diamond
        mn_line(L, x, y - s, x + s, y, w, c);
        mn_line(L, x + s, y, x, y + s, w, c);
        mn_line(L, x, y + s, x - s, y, w, c);
        mn_line(L, x - s, y, x, y - s, w, c);
        break;
    case MI_SLEEP: {   // crescent
        int r = (int)(s * 1.05f);
        mn_circle(L, x, y, 2 * r, c);
        mn_circle(L, x + r * 2 / 3, y - r / 2, 2 * r - 2, fill);
        break;
    }
    }
}

// How far a badge pill (centre bx, by; w x h) runs past 12 px from the bezel (bezel) and into the
// middle of the other bubbles, where their icon and name are (cover).
static float mn_badge_bezel(int bx, int by, int w, int h)
{
    float out = 0;
    for (int k = -1; k <= 1; k += 2) {   // the pill's two end caps
        float dx = bx + k * (w - h) / 2.0f - LCD_H_RES / 2, dy = by - LCD_V_RES / 2;
        out = LV_MAX(out, sqrtf(dx * dx + dy * dy) + h / 2.0f - (LCD_H_RES / 2 - 12));
    }
    return out;
}
static float mn_badge_cover(int i, int bx, int by, int w, int h)
{
    float cost = 0;
    for (int j = 0; j < MI_N; j++) {
        if (j == i) continue;
        float cx = LV_CLAMP(bx - w / 2, s_mn_pos[j].x, bx + w / 2), cy = LV_CLAMP(by - h / 2, s_mn_pos[j].y, by + h / 2);
        float dx = cx - s_mn_pos[j].x, dy = cy - s_mn_pos[j].y, in = s_mn_pos[j].d * 0.4f - sqrtf(dx * dx + dy * dy);
        if (in > 0) cost += in;
    }
    return cost;
}

static void mn_badge(lv_layer_t *L, int i, int x, int y, int d)
{
    char b[8];
    lv_color_t col = C_RED;
    mi_badge(i, b, sizeof(b), &col);
    if (!b[0]) return;
    const lv_font_t *f = &kp_font_14;
    int h = 20, w = LV_MAX(h, mn_text_w(f, b) + 10);
    // Top right of the bubble; top left when that covers less of a neighbour's icon or name or of the
    // bezel margin. Then pulled toward the bubble's middle until it is 12 px inside the bezel.
    int o = (int)(d * 0.36f), bx = x + o, by = y - o;
    float c = mn_badge_cover(i, bx, by, w, h) + 4 * LV_MAX(0, mn_badge_bezel(bx, by, w, h));
    float cl = mn_badge_cover(i, x - o, by, w, h) + 4 * LV_MAX(0, mn_badge_bezel(x - o, by, w, h));
    if (cl < c) bx = x - o;
    for (int k = 0; k < 8 && mn_badge_bezel(bx, by, w, h) > 0; k++) {
        bx += (x - bx) / 4;
        by += (y - by) / 4;
    }
    mn_rect(L, bx - w / 2 - 2, by - h / 2 - 2, bx - w / 2 + w + 1, by - h / 2 + h + 1, LV_RADIUS_CIRCLE, C_BG, LV_OPA_COVER);
    mn_rect(L, bx - w / 2, by - h / 2, bx - w / 2 + w - 1, by - h / 2 + h - 1, LV_RADIUS_CIRCLE, col, LV_OPA_COVER);
    mn_text(L, f, on_col(col), bx, by, w, b);
}

static const lv_font_t *mn_name_font(void)   // name inside a bubble
{
    switch (s_style) {
    case STY_HEADLINE: return HL_LBL;
    case STY_BENTO: return BT_LBL;
    case STY_DOTMATRIX: return DM14;
    case STY_TUNER: return TN14;
    default: return &kp_font_14;
    }
}
static bool mn_upper(void) { return s_style == STY_HEADLINE || s_style == STY_DOTMATRIX || s_style == STY_TUNER; }
static const char *mn_case(const char *t)
{
    static char b[32];
    if (!mn_upper()) return t;
    st_upper(b, sizeof(b), t);
    return b;
}

// Dotted ring (Dot Matrix): dots of 3 px about 7 px apart.
static void mn_dots(lv_layer_t *L, int x, int y, int d, lv_color_t c)
{
    float r = d / 2.0f - 2;
    int n = LV_MAX(10, (int)(2 * (float)M_PI * r / 7));
    for (int k = 0; k < n; k++) {
        float a = 2 * (float)M_PI * k / n;
        int px = x + (int)lroundf(cosf(a) * r), py = y + (int)lroundf(sinf(a) * r);
        mn_rect(L, px - 1, py - 1, px + 1, py + 1, 1, c, LV_OPA_COVER);
    }
}

// One bubble in the style's language. fill = what the icon drawings cut into (crescent).
static void mn_bubble(lv_layer_t *L, int i, const mn_pos_t *p, bool foc, bool here)
{
    int x = p->x, y = p->y, d = p->d;
    lv_color_t col = mi_color(i), fill = C_SURF, ink = col, text = C_TEXT;
    bool named = d >= 60;    // full name under the icon when the bubble is big enough
    bool text_only = false;  // Headline and Dot Matrix write the name instead of the icon
    if (here && !foc) mn_ring(L, x, y, d + 10, 2, C_DIM);   // "you are here": the page the menu came from
    switch (s_style) {
    case STY_HEADLINE:
        fill = foc ? C_TEXT : mixc(C_TEXT, C_BG, 14);
        if (foc) { ink = C_BG; text = C_BG; }
        mn_circle(L, x, y, d, fill);
        if (!foc) mn_ring(L, x, y, d, 2, mixc(C_TEXT, C_BG, 60));
        text_only = named;
        break;
    case STY_BENTO: {
        bool neutral = mi_neutral(i);
        fill = neutral ? C_SURF2 : col;
        ink = text = neutral ? C_TEXT : on_col(col);
        int rad = d * 3 / 10;
        if (foc) mn_rect(L, x - d / 2 - 5, y - d / 2 - 5, x - d / 2 + d + 4, y - d / 2 + d + 4, rad + 5, C_TEXT, LV_OPA_COVER);
        if (foc) mn_rect(L, x - d / 2 - 2, y - d / 2 - 2, x - d / 2 + d + 1, y - d / 2 + d + 1, rad + 2, C_BG, LV_OPA_COVER);
        mn_rect(L, x - d / 2, y - d / 2, x - d / 2 + d - 1, y - d / 2 + d - 1, rad, fill, LV_OPA_COVER);
        break;
    }
    case STY_DOTMATRIX:
        fill = C_BG;
        mn_circle(L, x, y, d, fill);
        if (foc) {   // halftone fill, the name on a dark plate
            float r = d / 2.0f - 5;
            for (int py = (int)-r; py <= (int)r; py += 5)
                for (int px = (int)-r; px <= (int)r; px += 5)
                    if (px * px + py * py <= r * r) mn_rect(L, x + px - 1, y + py - 1, x + px + 1, y + py + 1, 1, col, LV_OPA_COVER);
            text = C_TEXT;
        } else {
            ink = text = col;
        }
        mn_dots(L, x, y, d, col);
        text_only = named;
        break;
    case STY_HIFI: {   // push button: lit by the page colour when focused
        lv_draw_rect_dsc_t r;
        lv_draw_rect_dsc_init(&r);
        r.radius = LV_RADIUS_CIRCLE;
        r.bg_opa = LV_OPA_COVER;
        r.bg_grad.dir = LV_GRAD_DIR_VER;
        r.bg_grad.stops_count = 2;
        r.bg_grad.stops[0].color = mixc(C_TEXT, C_SURF2, 40);
        r.bg_grad.stops[0].opa = LV_OPA_COVER;
        r.bg_grad.stops[0].frac = 0;
        r.bg_grad.stops[1].color = C_SURF;
        r.bg_grad.stops[1].opa = LV_OPA_COVER;
        r.bg_grad.stops[1].frac = 255;
        r.border_width = 1;
        r.border_color = mixc(C_TEXT, C_BG, 70);
        r.border_opa = LV_OPA_COVER;
        lv_area_t a = {x - d / 2, y - d / 2, x - d / 2 + d - 1, y - d / 2 + d - 1};
        lv_draw_rect(L, &r, &a);
        fill = C_SURF2;
        if (foc) mn_circle(L, x, y - d / 2 + 11, 8, col);   // the button's lamp
        break;
    }
    case STY_TUNER:
        fill = C_BG;
        mn_circle(L, x, y, d, fill);
        mn_ring(L, x, y, d, 2, col);
        if (foc) mn_ring(L, x, y, d + 14, 3, C_TEXT);
        break;
    case STY_ORBIT: {   // planets; the focused one gets an orbit and a moon
        lv_draw_rect_dsc_t r;
        lv_draw_rect_dsc_init(&r);
        r.radius = LV_RADIUS_CIRCLE;
        r.bg_opa = LV_OPA_COVER;
        r.bg_grad.dir = LV_GRAD_DIR_VER;
        r.bg_grad.stops_count = 2;
        r.bg_grad.stops[0].color = mixc(lv_color_white(), col, 50);
        r.bg_grad.stops[0].opa = LV_OPA_COVER;
        r.bg_grad.stops[0].frac = 0;
        r.bg_grad.stops[1].color = mixc(col, C_BG, 150);
        r.bg_grad.stops[1].opa = LV_OPA_COVER;
        r.bg_grad.stops[1].frac = 255;
        lv_area_t a = {x - d / 2, y - d / 2, x - d / 2 + d - 1, y - d / 2 + d - 1};
        lv_draw_rect(L, &r, &a);
        fill = col;
        ink = text = on_col(col);
        if (foc) {
            mn_ring(L, x, y, d + 22, 1, C_TEXT);
            mn_circle(L, x + (d + 22) / 2, y, 9, C_TEXT);
        }
        break;
    }
    default:   // Halo
        fill = foc ? C_SURF2 : C_SURF;
        mn_circle(L, x, y, d, fill);
        mn_ring(L, x, y, d, foc ? 4 : 3, col);
        if (foc) mn_ring(L, x, y, d + 14, 3, C_TEXT);
        break;
    }

    const lv_font_t *nf = mn_name_font();
    const char *name = mn_case(mi_name(i));
    int nw = mn_text_w(nf, name);
    // Room for the name under the icon: the chord at its baseline (the letters' widest low point) inside
    // the ring (Halo's is 3 px, 4 focused; the others' at most 2), less 2 px each side. Bento's rounded
    // squares are wider there.
    int o = d / 5, r = d / 2 - (s_style == STY_HALO ? (foc ? 4 : 3) : 2), ob = LV_MIN(r - 1, o + lv_font_get_line_height(nf) / 2 - nf->base_line);
    int room = (s_style == STY_BENTO ? d - 12 : 2 * (int)sqrtf((float)(r * r - ob * ob))) - 4;
    if (text_only && nw <= d - 16) {
        if (s_style == STY_DOTMATRIX && foc)   // a dark plate over the halftone
            mn_rect(L, x - nw / 2 - 5, y - 9, x - nw / 2 + nw + 4, y + 8, 3, C_BG, LV_OPA_COVER);
        mn_text(L, nf, text, x, y - (s_style == STY_HEADLINE ? 3 : 0), d, name);
        if (s_style == STY_HEADLINE) mn_rect(L, x - 9, y + 9, x + 8, y + 11, 0, foc ? C_BG : col, LV_OPA_COVER);
    } else if (named && nw <= room) {
        mn_icon(L, i, x, y - d * 14 / 100, d * 3 / 4, ink, fill);
        mn_text(L, nf, text, x, y + o, d, name);
    } else {
        mn_icon(L, i, x, y, d, ink, fill);
    }
}

// The focused item's name and what it has now, in the style's language.
static void mn_tag(lv_layer_t *L)
{
    int i = s_mi_focus, y = MN_TAG_Y;
    char live[112], tail[24];
    mi_live(i, live, sizeof(live), tail, sizeof(tail));
    const char *name = mn_case(mi_name(i));
    lv_color_t col = mi_color(i);
    const lv_font_t *f1 = &kp_font_16, *f2 = &kp_font_14;
    lv_color_t c1 = C_TEXT, c2 = C_DIM;
    int w = 200;   // the live line: one line, "…" when longer
    switch (s_style) {
    case STY_HEADLINE:
        f1 = HL_TXT; f2 = HL_LBL;
        mn_rect(L, 112, y - 4, 247, y - 3, 0, C_TEXT, LV_OPA_COVER);
        st_upper(live, sizeof(live), live);
        st_upper(tail, sizeof(tail), tail);
        break;
    case STY_BENTO:
        f1 = BT_TTL; f2 = BT_LBL;
        if (mi_neutral(i)) col = C_SURF2;
        mn_rect(L, 100, y - 3, 259, y + 39, 12, col, LV_OPA_COVER);
        c1 = c2 = on_col(col);
        w = 150;
        break;
    case STY_DOTMATRIX:
        f1 = DM16; f2 = DM14;
        break;
    case STY_HIFI:
        f1 = HF18;
        mn_rect(L, 98, y - 4, 261, y + 40, 6, c_line(), LV_OPA_COVER);   // the Hi-Fi display window
        mn_rect(L, 100, y - 2, 259, y + 38, 5, c_glass(), LV_OPA_COVER);
        c1 = c_gtext();
        c2 = C_GREEN;
        st_upper(live, sizeof(live), live);
        st_upper(tail, sizeof(tail), tail);
        w = 152;
        break;
    case STY_TUNER: {
        f1 = TN16; f2 = TN14;
        int pw = LV_MAX(96, mn_text_w(f1, name) + 32);
        lv_draw_triangle_dsc_t t;
        lv_draw_triangle_dsc_init(&t);
        t.color = col;
        t.p[0].x = 174; t.p[0].y = y - 2;
        t.p[1].x = 186; t.p[1].y = y - 2;
        t.p[2].x = 180; t.p[2].y = y - 9;
        lv_draw_triangle(L, &t);
        mn_rect(L, 180 - pw / 2, y - 2, 180 - pw / 2 + pw - 1, y + 19, LV_RADIUS_CIRCLE, col, LV_OPA_COVER);
        c1 = on_col(col);
        st_upper(live, sizeof(live), live);
        st_upper(tail, sizeof(tail), tail);
        break;
    }
    case STY_ORBIT:
        f1 = OB16; f2 = OB14;
        break;
    }
    int h1 = lv_font_get_line_height(f1);
    mn_text(L, f1, c1, LCD_H_RES / 2, y + 8 + (s_style == STY_TUNER ? 1 : 0), 200, name);
    mn_text_fit(L, f2, c2, LCD_H_RES / 2, y + 8 + h1 / 2 + 2 + lv_font_get_line_height(f2) / 2, w, live, tail);
}

static void mn_scene(lv_layer_t *L)   // background furniture of some styles
{
    if (s_style == STY_TUNER) {   // the Tuner's scale around the edge
        for (int k = 0; k < 60; k++) {
            float a = (float)M_PI * 2 * k / 60;
            int ln = k % 5 ? 6 : 12;
            float cx = cosf(a), cy = sinf(a);
            mn_line(L, 180 + cx * 173, 180 + cy * 173, 180 + cx * (173 - ln), 180 + cy * (173 - ln), 2, k % 5 ? C_TRACK : C_AMBER);
        }
    } else if (s_style == STY_ORBIT) {
        mn_ring(L, 180, MN_CY, 2 * MN_SPACE, 1, C_TRACK);
    }
}

static void menu_draw_cb(lv_event_t *e)
{
    lv_layer_t *L = lv_event_get_layer(e);
    mn_scene(L);
    // Far ones first, so the focused bubble's rings and badges sit on top.
    int order[MI_MAX];
    for (int i = 0; i < MI_N; i++) order[i] = i;
    for (int a = 1; a < MI_N; a++)
        for (int b = a; b > 0 && s_mn_pos[order[b]].d < s_mn_pos[order[b - 1]].d; b--) {
            int t = order[b]; order[b] = order[b - 1]; order[b - 1] = t;
        }
    for (int k = 0; k < MI_N; k++) {
        int i = order[k];
        mn_bubble(L, i, &s_mn_pos[i], i == s_mi_focus, i == s_mi_here);
    }
    for (int k = 0; k < MI_N; k++) mn_badge(L, order[k], s_mn_pos[order[k]].x, s_mn_pos[order[k]].y, s_mn_pos[order[k]].d);   // badges on top
    mn_tag(L);
    // ✕: the same spot as the menu button that opened it
    mn_circle(L, 180, MN_X_Y, MN_X_D, C_SURF2);
    mn_text(L, &kp_font_16, C_TEXT, 180, MN_X_Y, MN_X_D, LV_SYMBOL_CLOSE);
}

// ---------- behaviour ----------
static void menu_pan_cb(void *var, int32_t v)   // v: 0..1024 of the way to the focused bubble
{
    float tx, ty;
    mn_pan_target(s_mi_focus, &tx, &ty);
    s_mn_px = s_mn_from_x + (tx - s_mn_from_x) * v / 1024.0f;
    s_mn_py = s_mn_from_y + (ty - s_mn_from_y) * v / 1024.0f;
    menu_layout();
    lv_obj_invalidate(s_menu);
}

static void menu_touch(void)   // any input: the menu stays, full brightness
{
    lv_anim_delete(s_menu, anim_opa_cb);
    lv_obj_set_style_opa(s_menu, LV_OPA_COVER, 0);
    lv_timer_set_period(s_menu_timer, MN_IDLE_MS);
    lv_timer_reset(s_menu_timer);
    lv_timer_resume(s_menu_timer);
}

static void menu_gone_cb(lv_anim_t *a) { lv_obj_add_flag(s_menu, LV_OBJ_FLAG_HIDDEN); }

static void menu_btn_render(void);

// opened: a page was picked (short knob guard), else closed without a change (1 s guard).
static void menu_hide(bool opened)
{
    if (!menu_open_now()) return;
    lv_timer_pause(s_menu_timer);
    lv_anim_delete(s_menu, NULL);
    lv_obj_remove_flag(s_menu, LV_OBJ_FLAG_CLICKABLE);   // the fade-out takes no taps
    anim_run(s_menu, anim_opa_cb, lv_obj_get_style_opa(s_menu, 0), LV_OPA_TRANSP, 140, lv_anim_path_ease_in, menu_gone_cb);
    s_menu_closed_us = esp_timer_get_time();
    s_menu_guard_us = opened ? 300000 : MN_GUARD_US;
    menu_btn_render();
}

static void menu_close(bool anim)
{
    if (!menu_open_now()) return;
    if (anim) { menu_hide(false); return; }
    lv_timer_pause(s_menu_timer);
    lv_anim_delete(s_menu, NULL);
    lv_obj_add_flag(s_menu, LV_OBJ_FLAG_HIDDEN);
    menu_btn_render();
}

static void menu_timer_cb(lv_timer_t *t)
{
    if (lv_obj_get_style_opa(s_menu, 0) == LV_OPA_COVER) {   // untouched: dim for a second first
        anim_run(s_menu, anim_opa_cb, LV_OPA_COVER, LV_OPA_40, MN_DIM_MS, lv_anim_path_ease_in, NULL);
        lv_timer_set_period(t, MN_DIM_MS);
        return;
    }
    menu_hide(false);
}

static bool menu_can_open(void)
{
    return s_ui_ready && !menu_open_now() && !s_idle_on && !s_ask_count && !s_game_up && !s_pv_open && !aud_open_now();
}

static void menu_open(void)
{
    if (!menu_can_open()) return;
    s_mi_here = s_mi_focus = mi_here();
    mn_pan_target(s_mi_focus, &s_mn_px, &s_mn_py);
    menu_layout();
    lv_anim_delete(s_menu, NULL);
    lv_obj_add_flag(s_menu, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_opa(s_menu, LV_OPA_TRANSP, 0);
    lv_obj_remove_flag(s_menu, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(s_menu);   // over the game band, under toasts and approvals
    if (s_toast) lv_obj_move_foreground(s_toast);
    if (s_ov) lv_obj_move_foreground(s_ov);
    lv_obj_invalidate(s_menu);
    anim_run(s_menu, anim_opa_cb, LV_OPA_TRANSP, LV_OPA_COVER, 160, lv_anim_path_ease_out, NULL);
    lv_timer_set_period(s_menu_timer, MN_IDLE_MS);
    lv_timer_reset(s_menu_timer);
    lv_timer_resume(s_menu_timer);
    menu_btn_render();
    proto_sendf("menu", "\"open\":1");
}

static void menu_glide(void)   // the honeycomb eases so the focused bubble is in the middle
{
    s_mn_from_x = s_mn_px;
    s_mn_from_y = s_mn_py;
    lv_anim_delete(&s_mn_px, NULL);
    anim_run(&s_mn_px, menu_pan_cb, 0, 1024, 170, lv_anim_path_ease_out, NULL);
}

static void menu_focus(int i)
{
    i = LV_CLAMP(0, i, MI_N - 1);
    if (i == s_mi_focus) return;
    s_mi_focus = i;
    menu_glide();
}

// Knob while the menu is up: walks the spiral, wrapping at both ends (HAPTIC_CLICK instead of the tick).
static void menu_knob(int steps)
{
    menu_touch();
    int w = s_mi_wpos[s_mi_focus] + steps;
    bool wrap = w < 0 || w >= MI_N;
    w = ((w % MI_N) + MI_N) % MI_N;
    if (s_mi_walk[w] == s_mi_focus) return;
    menu_focus(s_mi_walk[w]);
    haptic_play(wrap ? HAPTIC_CLICK : HAPTIC_TICK);
}

// Finger drag: the honeycomb follows the finger; the bubble nearest the middle takes the focus and
// gets it on release (glides there).
static void menu_press_cb(lv_event_t *e)
{
    lv_point_t p;
    lv_indev_get_point(lv_indev_active(), &p);
    s_mn_dx0 = s_mn_lx = p.x;
    s_mn_dy0 = s_mn_ly = p.y;
    s_mn_drag = s_mn_dragged = false;
    menu_touch();
}

static void menu_pressing_cb(lv_event_t *e)
{
    lv_point_t p;
    lv_indev_get_point(lv_indev_active(), &p);
    menu_touch();
    if (!s_mn_drag) {
        int dx = p.x - s_mn_dx0, dy = p.y - s_mn_dy0;
        if (dx * dx + dy * dy < MN_TAP_PX * MN_TAP_PX) return;
        s_mn_drag = s_mn_dragged = true;
        lv_anim_delete(&s_mn_px, NULL);
        s_mn_lx = s_mn_dx0;   // no jump: the movement so far counts
        s_mn_ly = s_mn_dy0;
    }
    s_mn_px -= (float)(p.x - s_mn_lx);
    s_mn_py -= (float)(p.y - s_mn_ly);
    s_mn_lx = p.x;
    s_mn_ly = p.y;
    float x0 = 1e9f, x1 = -1e9f, y0 = 1e9f, y1 = -1e9f;   // stay within the bubbles
    for (int i = 0; i < MI_N; i++) {
        float x, y;
        mn_ax_px(i, &x, &y);
        x0 = LV_MIN(x0, x); x1 = LV_MAX(x1, x); y0 = LV_MIN(y0, y); y1 = LV_MAX(y1, y);
    }
    s_mn_px = LV_CLAMP(x0, s_mn_px, x1);
    s_mn_py = LV_CLAMP(y0, s_mn_py, y1);
    int n = mn_nearest();
    if (n != s_mi_focus) {
        s_mi_focus = n;
        haptic_play(HAPTIC_TICK);
    }
    menu_layout();
    lv_obj_invalidate(s_menu);
}

static void menu_release_cb(lv_event_t *e)
{
    if (!s_mn_drag) return;
    s_mn_drag = false;
    s_mi_focus = mn_nearest();
    menu_glide();
}

static void menu_pick(int i)
{
    haptic_play(HAPTIC_CLICK);
    menu_hide(true);
    switch (i) {
    case MI_HOME: go_page(PG_HOME, false); break;
    case MI_INBOX: go_page(PG_INBOX, false); break;
    case MI_CLAUDE: go_page(PG_CLAUDE, false); break;
    case MI_BT: go_page(PG_BT, false); break;
    case MI_SYSTEM: go_page(PG_SYSTEM, false); break;
    case MI_QUEUE: go_page(PG_HOME, true); break;
    case MI_AUDIO: aud_open(); break;
    case MI_COLORS:
    case MI_STYLE:
        go_page(PG_THEME, false);
        th_mode_set(i == MI_STYLE);
        break;
    case MI_SLEEP: idle_show(); break;
    default:
        if (mi_extra(i)) go_page(s_mi_pg[i], false);
        break;
    }
}

static void menu_click_cb(lv_event_t *e)
{
    lv_point_t p;
    lv_indev_get_point(lv_indev_active(), &p);
    menu_touch();
    if (s_mn_dragged) { s_mn_dragged = false; return; }   // that was a pan, not a tap
    int dx = p.x - 180, dy = p.y - MN_X_Y;
    if (dx * dx + dy * dy <= 24 * 24) {   // ✕ (44 px target)
        haptic_play(HAPTIC_TICK);
        menu_hide(false);
        return;
    }
    int best = -1, best_d = 0;
    for (int i = 0; i < MI_N; i++) {   // the biggest bubble under the finger (8 px slack for small ones)
        int ex = p.x - s_mn_pos[i].x, ey = p.y - s_mn_pos[i].y, r = s_mn_pos[i].d / 2 + 8;
        if (ex * ex + ey * ey <= r * r && s_mn_pos[i].d > best_d) { best = i; best_d = s_mn_pos[i].d; }
    }
    if (best >= 0) menu_pick(best);
}

// ---------- the menu button (on every page, where the page dots were) ----------
// A small honeycomb pill; one dot per kind of thing waiting (message, Claude, low battery). After a
// side swipe it shows the new page's name for a second.
static void mbtn_flash_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    menu_btn_render();
}

static void menu_btn_flash(const char *name)
{
    lv_label_set_text(s_mbtn_lbl, name);
    lv_obj_remove_flag(s_mbtn_lbl, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_mbtn_dots, LV_OBJ_FLAG_HIDDEN);
    for (int k = 0; k < 3; k++) lv_obj_add_flag(s_mbtn_dot[k], LV_OBJ_FLAG_HIDDEN);
    lv_timer_reset(s_mbtn_flash_timer);
    lv_timer_resume(s_mbtn_flash_timer);
}

static void menu_btn_render(void)
{
    if (!s_mbtn) return;
    // Hidden over the game band (its pull handle owns the bottom edge; a long press still opens the menu)
    // and while the menu itself is up (its ✕ sits on the same spot).
    st_hide(s_mbtn, s_game_on || menu_open_now());
    if (s_link_dot) st_hide(s_link_dot, s_page == PG_THEME);   // on the Theme page it would sit on the focused swatch
    bool flashing = !lv_timer_get_paused(s_mbtn_flash_timer);
    if (flashing) return;   // the page name holds the pill for a second
    st_hide(s_mbtn_lbl, true);
    st_hide(s_mbtn_dots, false);
    lv_color_t c[3];
    int n = 0;
    if (s_unread) c[n++] = C_MAIL;
    if (claude_waiting()) c[n++] = C_AMBER;
    if (bt_low()) c[n++] = C_RED;
    for (int k = 0; k < 3; k++) {
        st_hide(s_mbtn_dot[k], k >= n);
        if (k < n) st_bgcol(s_mbtn_dot[k], c[k]);
    }
}

static void mbtn_cb(lv_event_t *e)
{
    lv_point_t p;
    lv_indev_get_point(lv_indev_active(), &p);
    if (lv_event_get_code(e) == LV_EVENT_PRESSED) {
        s_mbtn_press_y = p.y;
        return;
    }
    if (LV_ABS(p.y - s_mbtn_press_y) > 20) return;   // a pull up from the edge: the Output sheet's
    haptic_play(HAPTIC_TICK);
    menu_open();
}

// Long press on an empty spot of a page opens the menu too.
static void menu_long_cb(lv_event_t *e)
{
    lv_indev_t *in = lv_event_get_target(e);
    lv_obj_t *o = lv_event_get_param(e);
    if (!o || on_control(o) || lv_obj_get_screen(o) != lv_screen_active() || !menu_can_open() || theme_session()) return;
    lv_indev_wait_release(in);   // the release must not click what was under the finger
    haptic_play(HAPTIC_TICK);
    menu_open();
}

static void build_menu_button(void)
{
    s_mbtn = plain(lv_layer_top(), 96, 36);   // touch target (y 324..360); the pill inside is what shows
    lv_obj_align(s_mbtn, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_flag(s_mbtn, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(s_mbtn, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(s_mbtn, mbtn_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s_mbtn, mbtn_cb, LV_EVENT_CLICKED, NULL);
    s_mbtn_pill = plain(s_mbtn, LV_SIZE_CONTENT, 20);
    lv_obj_align(s_mbtn_pill, LV_ALIGN_TOP_MID, 0, 8);   // y 332..352: clear of every style's media buttons
    lv_obj_set_style_bg_color(s_mbtn_pill, C_SURF2, 0);
    lv_obj_set_style_bg_opa(s_mbtn_pill, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(s_mbtn_pill, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_pad_hor(s_mbtn_pill, 12, 0);
    lv_obj_set_style_pad_column(s_mbtn_pill, 4, 0);
    lv_obj_set_flex_flow(s_mbtn_pill, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(s_mbtn_pill, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_remove_flag(s_mbtn_pill, LV_OBJ_FLAG_CLICKABLE);
    s_mbtn_dots = plain(s_mbtn_pill, 19, 16);   // three dots in a honeycomb
    const int8_t DP[3][2] = {{0, 0}, {12, 0}, {6, 9}};
    for (int k = 0; k < 3; k++) {
        lv_obj_t *d = plain(s_mbtn_dots, 7, 7);
        lv_obj_set_pos(d, DP[k][0], DP[k][1]);
        lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_color(d, C_TEXT, 0);
        lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
    }
    s_mbtn_lbl = label(s_mbtn_pill, &kp_font_14, C_TEXT, "");
    lv_obj_add_flag(s_mbtn_lbl, LV_OBJ_FLAG_HIDDEN);
    // Waiting things: a dot each after the honeycomb (message, Claude, low battery).
    for (int k = 0; k < 3; k++) {
        lv_obj_t *d = plain(s_mbtn_pill, 8, 8);
        lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
        lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
        lv_obj_add_flag(d, LV_OBJ_FLAG_HIDDEN);
        s_mbtn_dot[k] = d;
    }
    s_mbtn_flash_timer = lv_timer_create(mbtn_flash_cb, 1000, NULL);
    lv_timer_pause(s_mbtn_flash_timer);
}

static void build_menu(void)
{
    s_menu = plain(lv_layer_top(), LCD_H_RES, LCD_V_RES);
    lv_obj_set_style_bg_color(s_menu, C_BG, 0);
    lv_obj_set_style_bg_opa(s_menu, LV_OPA_COVER, 0);
    lv_obj_add_flag(s_menu, LV_OBJ_FLAG_CLICKABLE);   // nothing reaches the pages underneath
    lv_obj_remove_flag(s_menu, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(s_menu, menu_draw_cb, LV_EVENT_DRAW_MAIN_END, NULL);
    lv_obj_add_event_cb(s_menu, menu_click_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_add_event_cb(s_menu, menu_press_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s_menu, menu_pressing_cb, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s_menu, menu_release_cb, LV_EVENT_RELEASED, NULL);
    lv_obj_add_flag(s_menu, LV_OBJ_FLAG_HIDDEN);
    s_menu_timer = lv_timer_create(menu_timer_cb, MN_IDLE_MS, NULL);
    lv_timer_pause(s_menu_timer);
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in))
        if (lv_indev_get_type(in) == LV_INDEV_TYPE_POINTER) lv_indev_add_event_cb(in, menu_long_cb, LV_EVENT_LONG_PRESSED, NULL);
    for (int p = 0; p < PAGE_COUNT; p++) {   // pages.inc: a bubble for every page with a menu symbol
        if (!PAGES[p].menu_sym && !PAGES[p].menu_draw) continue;
        if (s_mi_n == MI_MAX) { ESP_LOGW(TAG, "menu full: page %s has no bubble", PAGES[p].name); break; }
        s_mi_pg[s_mi_n++] = (int8_t)p;
    }
    mn_build_walk();
}
