// ---------- port: 3D printer page (from KnobOS printer_app.c) ----------
// Included from pages.inc when CONFIG_KP_PORT_PRINTER is set. The host (ports/ha.py) reads the printer through
// Home Assistant (Bambu Lab / Moonraker / OctoPrint entities, found by an HA label) and sends formatted strings:
//   {"t":"printer","st":"ok|noconf|auth|offline|nodev|error","state":"Printing","name":"plate_3","busy":true,"pct":42,
//    "eta":"1h 30m left","nozzle":"210/220°","bed":"60°","layer":"12/240","can":["pause","stop"]}
// Rows: progress row (name, % + bar, state · eta), Nozzle, Bed, Layer, then Pause / Resume and Stop when the printer has
// those buttons. Stop needs two taps: the first turns the row into "Tap again to stop" for 4 s, the second sends
// {"t":"btn","page":"printer","id":"p:stop"}. Pause/Resume send "p:pause" / "p:resume".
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

static void pr_stop_cb(lv_event_t *e);
static void pr_rebuild(void)
{
    kp_list_t *k = &s_kpl[PG_PRINTER];
    if (!k->list) return;
    kp_list_clear(PG_PRINTER);
    if (s_pr.have) {
        bool paused = !strcmp(s_pr.state, "Paused"), failed = !strcmp(s_pr.state, "Failed");
        char sub[48];
        snprintf(sub, sizeof(sub), s_pr.eta[0] ? "%s · %s" : "%s", s_pr.state, s_pr.eta);
        char pct[12] = "";
        if (s_pr.pct >= 0) snprintf(pct, sizeof(pct), "%d%%", s_pr.pct);
        kp_row_t head = {.title = s_pr.name, .sub = sub, .value = pct, .bar = s_pr.pct,
                         .color = failed ? c_red : paused ? c_amber : s_pr.busy ? c_green : c_dim};
        kp_list_add(PG_PRINTER, &head);
        const char *lab[3] = {"Nozzle", "Bed", "Layer"}, *val[3] = {s_pr.nozzle, s_pr.bed, s_pr.layer};
        for (int i = 0; i < 3; i++) {
            if (!val[i][0]) continue;
            kp_row_t r = {.title = lab[i], .value = val[i], .bar = -1, .color = c_dim};
            kp_list_add(PG_PRINTER, &r);
        }
        if (s_pr.can_pause) {
            kp_row_t r = {.title = "Pause print", .bar = -1, .color = c_amber, .tap = "p:pause"};
            kp_list_add(PG_PRINTER, &r);
        }
        if (s_pr.can_resume) {
            kp_row_t r = {.title = "Resume print", .bar = -1, .color = c_green, .tap = "p:resume"};
            kp_list_add(PG_PRINTER, &r);
        }
        if (s_pr.can_stop) {
            kp_row_t r = {.title = s_pr_armed ? "Tap again to stop" : "Stop print", .bar = -1, .color = c_red, .tap = "p:stop"};
            lv_obj_t *row = kp_list_add(PG_PRINTER, &r);
            lv_obj_remove_event_cb(row, kp_tap_cb);   // the 2-tap confirm is local: only the second tap goes to the host
            lv_obj_add_event_cb(row, pr_stop_cb, LV_EVENT_CLICKED, NULL);
        }
    }
    kp_list_end(PG_PRINTER);
}

static void pr_rebuild_async(void *arg) { pr_rebuild(); }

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
    pr_rebuild();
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
    lv_async_call(pr_rebuild_async, NULL);
}

static void pg_printer_build(lv_obj_t *page)
{
    kp_list_page(page, PG_PRINTER, s_pr_empty);
    s_kpl[PG_PRINTER].empty_text = s_pr_empty;
    s_pr_timer = lv_timer_create(pr_timer_cb, PR_ARM_MS, NULL);
    lv_timer_pause(s_pr_timer);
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
    pr_rebuild();
    menu_refresh();
    idle_refresh();
}

static void pg_printer_leave(void)
{
    if (s_pr_armed) {
        pr_arm(false);
        pr_rebuild();
    }
}

static void pg_printer_live(char *b, size_t n)
{
    if (s_pr.have && s_pr.busy && s_pr.pct >= 0) snprintf(b, n, "%s %d%%", s_pr.state, s_pr.pct);
    else snprintf(b, n, "%s", s_pr.have && s_pr.state[0] ? s_pr.state : "Printer");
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
