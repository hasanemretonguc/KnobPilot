// ---------- port: 3D printer page (from KnobOS printer_app.c) ----------
// Included from pages.inc when CONFIG_KP_PORT_PRINTER is set. The host (ports/ha.py) reads the printer through
// Home Assistant (Bambu Lab / Moonraker / OctoPrint entities, found by an HA label) and sends formatted strings:
//   {"t":"printer","st":"ok|noconf|auth|offline|nodev|error","state":"Printing","name":"plate_3","busy":true,"pct":42,
//    "eta":"1h 30m left","nozzle":"210/220°","bed":"60°","layer":"12/240","can":["pause","stop"]}
// One screen, nothing scrolls: big percent + progress bar, the state word, "eta · Llayer" and "N nozzle  B bed" lines,
// then the actions at the bottom: Pause / Resume and Stop side by side (hidden when idle, offline or the printer has
// none). The knob moves the focus ring between them, a tap acts (the knob has no push button). Stop needs two taps:
// the first turns it into a full-width "Tap again to stop" for 4 s, the second sends
// {"t":"btn","page":"printer","id":"p:stop"}. Pause/Resume send "p:pause" / "p:resume". Objects are built once;
// a message that changes something only updates them (pr_update).
#define PR_ARM_MS 4000

static struct {
    char st[12], state[16], name[48], eta[20], nozzle[16], bed[16], layer[16];
    int pct;
    bool busy, can_pause, can_resume, can_stop, have;
} s_pr;
static char s_pr_empty[32] = "Waiting for host";
static bool s_pr_armed, s_pr_built;
static uint32_t s_pr_hash;
static lv_timer_t *s_pr_timer;
static struct { lv_obj_t *col, *num, *bar, *state, *l1, *l2, *ctl, *btn[2], *btl[2], *msg; } s_pru;
static int s_pr_focus;   // among the visible buttons
static const char *s_pr_main_id = "p:pause";

// Bubble icon: a printer (paper in the top feeder, body with a slot, paper in the tray).
static void pg_printer_draw(lv_layer_t *L, int x, int y, int d, lv_color_t c, lv_color_t fill)
{
    float u = d * (d >= 60 ? 0.2f : 0.26f);
    int w = d >= 50 ? 3 : 2;
    mn_line(L, x - 0.6f * u, y - 1.2f * u, x + 0.6f * u, y - 1.2f * u, w, c);   // paper in the feeder
    mn_line(L, x - 0.6f * u, y - 1.2f * u, x - 0.6f * u, y - 0.4f * u, w, c);
    mn_line(L, x + 0.6f * u, y - 1.2f * u, x + 0.6f * u, y - 0.4f * u, w, c);
    mn_rect(L, x - 1.5f * u, y - 0.45f * u, x + 1.5f * u, y + 0.65f * u, 3, c, LV_OPA_COVER);   // body
    mn_rect(L, x - 0.8f * u, y + 0.35f * u, x + 0.8f * u, y + 1.2f * u, 1, c, LV_OPA_COVER);   // tray paper
    mn_rect(L, x - 0.8f * u + w, y + 0.65f * u + 1, x + 0.8f * u - w, y + 1.2f * u - w, 0, fill, LV_OPA_COVER);
    mn_line(L, x - 0.4f * u, y + 0.82f * u, x + 0.4f * u, y + 0.82f * u, 1, c);   // text lines on the page
    mn_circle(L, x + 1.0f * u, y - 0.1f * u, LV_MAX(2, (int)(0.35f * u)), fill);   // status light
}

static void pr_update(void)
{
    if (!s_pru.col) return;
    bool have = s_pr.have;
    st_hide(s_pru.msg, have);
    if (!have) {
        st_text(s_pru.msg, s_pr_empty);
        st_hide(s_pru.num, true);
        st_hide(s_pru.bar, true);
        st_hide(s_pru.state, true);
        st_hide(s_pru.l1, true);
        st_hide(s_pru.l2, true);
        st_hide(s_pru.ctl, true);
        return;
    }
    bool paused = !strcmp(s_pr.state, "Paused"), failed = !strcmp(s_pr.state, "Failed");
    lv_color_t col = failed ? C_RED : paused ? C_AMBER : s_pr.busy ? C_GREEN : C_DIM;
    bool prog = s_pr.pct >= 0;
    st_hide(s_pru.num, !prog);
    st_hide(s_pru.bar, !prog);
    if (prog) {
        st_textf(s_pru.num, "%d%%", s_pr.pct);
        lv_bar_set_value(s_pru.bar, s_pr.pct, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(s_pru.bar, col, LV_PART_INDICATOR);
    }
    st_hide(s_pru.state, false);
    kit_sub(s_pru.state, s_pr.state[0] ? s_pr.state : "Printer");
    st_tcol(s_pru.state, col);
    char b[64];
    snprintf(b, sizeof(b), "%s%s%s%s", s_pr.eta, s_pr.eta[0] && s_pr.layer[0] ? " · " : "", s_pr.layer[0] ? "L" : "", s_pr.layer);
    st_hide(s_pru.l1, !b[0]);
    if (b[0]) kit_sub(s_pru.l1, b);
    snprintf(b, sizeof(b), "%s%s%s%s%s%s", s_pr.nozzle[0] ? "N " : "", s_pr.nozzle, s_pr.nozzle[0] && s_pr.bed[0] ? "  " : "",
             s_pr.bed[0] ? "B " : "", s_pr.bed, "");
    st_hide(s_pru.l2, !b[0]);
    if (b[0]) kit_sub(s_pru.l2, b);
    // actions
    bool main_on = (s_pr.can_pause || s_pr.can_resume) && !s_pr_armed, stop_on = s_pr.can_stop;
    bool use_resume = s_pr.can_resume && (!s_pr.can_pause || paused);
    s_pr_main_id = use_resume ? "p:resume" : "p:pause";
    st_hide(s_pru.btn[0], !main_on);
    st_hide(s_pru.btn[1], !stop_on);
    st_hide(s_pru.ctl, !main_on && !stop_on);
    if (main_on) {
        st_text(s_pru.btl[0], use_resume ? "Resume" : "Pause");
        st_tcol(s_pru.btl[0], use_resume ? C_GREEN : C_AMBER);
    }
    if (stop_on) st_text(s_pru.btl[1], s_pr_armed ? "Tap again to stop" : "Stop");
    int n = main_on + stop_on;
    s_pr_focus = n ? LV_CLAMP(0, s_pr_focus, n - 1) : 0;
    int vis = 0;
    for (int i = 0; i < 2; i++) {
        bool on = i ? stop_on : main_on;
        focus_mark(s_pru.btn[i], on && vis == s_pr_focus && n > 1);
        vis += on;
    }
}
static void pr_update_async(void *arg) { pr_update(); }

static void pr_arm(bool on)
{
    s_pr_armed = on;
    if (on) {
        lv_timer_reset(s_pr_timer);
        lv_timer_resume(s_pr_timer);
    } else {
        lv_timer_pause(s_pr_timer);
    }
}
static void pr_timer_cb(lv_timer_t *t)
{
    pr_arm(false);
    pr_update();
}
static void pr_main_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    send_btn("printer", s_pr_main_id);
}
static void pr_stop_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    if (s_pr_armed) {
        pr_arm(false);
        send_btn("printer", "p:stop");
    } else {
        pr_arm(true);
    }
    lv_async_call(pr_update_async, NULL);
}

static bool pg_printer_knob(int steps)
{
    int n = !lv_obj_has_flag(s_pru.btn[0], LV_OBJ_FLAG_HIDDEN) + !lv_obj_has_flag(s_pru.btn[1], LV_OBJ_FLAG_HIDDEN);
    if (n < 2) return false;
    int f = LV_CLAMP(0, s_pr_focus + (steps > 0 ? 1 : -1), n - 1);
    if (f == s_pr_focus) return false;
    s_pr_focus = f;
    pr_update();
    return true;
}

static lv_obj_t *pr_button(lv_obj_t *parent, int h, dcol_fn accent, lv_obj_t **lbl, lv_event_cb_t cb)
{
    lv_obj_t *b;
    if (KIT) {
        b = kit_row(parent, accent(), true);
        lv_obj_set_style_pad_hor(b, 4, 0);
    } else {   // Halo: a rounded card
        b = lv_button_create(parent);
        lv_obj_set_style_bg_color(b, C_SURF, 0);
        lv_obj_set_style_bg_color(b, lv_color_lighten(C_SURF, 30), LV_STATE_PRESSED);
        lv_obj_set_style_radius(b, 12, 0);
        lv_obj_set_style_border_width(b, 0, 0);
        lv_obj_set_style_shadow_width(b, 0, 0);
        lv_obj_remove_flag(b, LV_OBJ_FLAG_SCROLLABLE);
    }
    lv_obj_set_height(b, h);
    lv_obj_set_flex_grow(b, 1);
    const lv_font_t *f = row_f1();
    *lbl = label(b, f, C_TEXT, "");
    lv_label_set_long_mode(*lbl, LV_LABEL_LONG_DOT);
    lv_obj_set_width(*lbl, lv_pct(100));
    lv_obj_set_style_text_align(*lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_center(*lbl);
    lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL);
    return b;
}

static void pg_printer_build(lv_obj_t *page)
{
    lv_obj_t *st;
    if (KIT) KIT->head(page, PAGES[PG_PRINTER].title, PAGES[PG_PRINTER].accent);
    else page_header(page, PAGES[PG_PRINTER].title, PAGES[PG_PRINTER].accent(), &st);
    const lv_font_t *f1 = row_f1(), *f2 = row_f2();
    int top = KIT ? KIT->list_y : 100, bottom = KIT && KIT->ring_r ? 268 : 308;
    int cw = KIT && KIT->ring_r ? 200 : 236;
    s_pru.col = plain(page, 260, bottom - top);
    lv_obj_set_pos(s_pru.col, 50, top);
    lv_obj_set_flex_flow(s_pru.col, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(s_pru.col, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(s_pru.col, 4, 0);
    const lv_font_t *nf = KIT ? KIT->num : &kp_font_28;
    s_pru.num = one_line(s_pru.col, nf, C_TEXT, 250);
    s_pru.bar = kit_bar(s_pru.col, 190, 0, C_GREEN);
    s_pru.state = one_line(s_pru.col, f1, C_DIM, 250);
    s_pru.l1 = one_line(s_pru.col, f2, C_DIM, 250);
    s_pru.l2 = one_line(s_pru.col, f2, C_DIM, 250);
    int bh = lv_font_get_line_height(f1) + 2 * (KIT ? KIT->row_pad : 6) + 6;
    s_pru.ctl = plain(s_pru.col, cw + 12, bh + 12);
    lv_obj_set_flex_flow(s_pru.ctl, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(s_pru.ctl, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_all(s_pru.ctl, 6, 0);
    lv_obj_set_style_pad_column(s_pru.ctl, 8, 0);
    s_pru.btn[0] = pr_button(s_pru.ctl, bh, c_blue, &s_pru.btl[0], pr_main_cb);
    s_pru.btn[1] = pr_button(s_pru.ctl, bh, c_red, &s_pru.btl[1], pr_stop_cb);
    st_tcol(s_pru.btl[1], C_RED);
    s_pru.msg = one_line(page, f1, C_DIM, 250);   // HA not set up / offline...
    lv_obj_align(s_pru.msg, LV_ALIGN_CENTER, 0, 10);
    s_pr_timer = lv_timer_create(pr_timer_cb, PR_ARM_MS, NULL);
    lv_timer_pause(s_pr_timer);
    pr_update();
}

static void pg_printer_msg(const cJSON *m)
{
    const char *st = json_str(m, "st", "ok");
    s_pr.have = !strcmp(st, "ok");
    snprintf(s_pr.st, sizeof(s_pr.st), "%s", st);
    const char *empty = !strcmp(st, "noconf") ? "HA not set up" : !strcmp(st, "auth") ? "HA token rejected"
                      : !strcmp(st, "offline") ? "HA offline" : !strcmp(st, "nodev") ? "No printer found" : "HA error";
    snprintf(s_pr_empty, sizeof(s_pr_empty), "%s", empty);
    if (s_pr.have) {
        snprintf(s_pr.state, sizeof(s_pr.state), "%s", json_str(m, "state", ""));
        snprintf(s_pr.name, sizeof(s_pr.name), "%s", json_str(m, "name", "Printer"));
        snprintf(s_pr.eta, sizeof(s_pr.eta), "%s", json_str(m, "eta", ""));
        snprintf(s_pr.nozzle, sizeof(s_pr.nozzle), "%s", json_str(m, "nozzle", ""));
        snprintf(s_pr.bed, sizeof(s_pr.bed), "%s", json_str(m, "bed", ""));
        snprintf(s_pr.layer, sizeof(s_pr.layer), "%s", json_str(m, "layer", ""));
        s_pr.pct = LV_CLAMP(-1, json_int(m, "pct", -1), 100);
        s_pr.busy = cJSON_IsTrue(cJSON_GetObjectItem(m, "busy"));
        s_pr.can_pause = s_pr.can_resume = s_pr.can_stop = false;
        const cJSON *c;
        cJSON_ArrayForEach(c, cJSON_GetObjectItem(m, "can")) {
            const char *v = cJSON_IsString(c) ? c->valuestring : "";
            s_pr.can_pause |= !strcmp(v, "pause");
            s_pr.can_resume |= !strcmp(v, "resume");
            s_pr.can_stop |= !strcmp(v, "stop");
        }
        if (!s_pr.can_stop && s_pr_armed) pr_arm(false);
    }
    uint32_t h = kp_fnv(2166136261u, empty);
    if (s_pr.have) {
        h = kp_fnv(h, s_pr.state);
        h = kp_fnv(h, s_pr.name);
        h = kp_fnv(h, s_pr.eta);
        h = kp_fnv(h, s_pr.nozzle);
        h = kp_fnv(h, s_pr.bed);
        h = kp_fnv(h, s_pr.layer);
        h = (h ^ (uint32_t)(s_pr.pct + 2)) * 16777619u;
        h = (h ^ (s_pr.busy | s_pr.can_pause << 1 | s_pr.can_resume << 2 | s_pr.can_stop << 3 | s_pr_armed << 4)) * 16777619u;
    }
    if (s_pr_built && h == s_pr_hash) return;
    s_pr_built = true;
    s_pr_hash = h;
    pr_update();
    menu_refresh();
    idle_refresh();
}

static void pg_printer_leave(void)
{
    if (s_pr_armed) {
        pr_arm(false);
        pr_update();
    }
}

static void pg_printer_live(char *b, size_t n)
{
    if (s_pr.have && s_pr.busy && s_pr.pct >= 0) snprintf(b, n, "%s %d%%", s_pr.state, s_pr.pct);
    else if (!s_pr.have) {   // "HA token rejected" -> "Token rejected": the Hi-Fi name tag is only ~150 px wide
        snprintf(b, n, "%s", !strncmp(s_pr_empty, "HA ", 3) ? s_pr_empty + 3 : s_pr_empty);
        if (b[0] >= 'a' && b[0] <= 'z') b[0] -= 32;
    } else snprintf(b, n, "%s", s_pr.state[0] ? s_pr.state : "Printer");
}
static void pg_printer_badge(char *b, size_t n, lv_color_t *col)
{
    if (s_pr.have && s_pr.busy && s_pr.pct >= 0) {
        snprintf(b, n, "%d%%", s_pr.pct);
        *col = C_GREEN;
    } else {
        b[0] = 0;
    }
}
static void pg_printer_idle(char *b, size_t n) { pg_printer_live(b, n); }
