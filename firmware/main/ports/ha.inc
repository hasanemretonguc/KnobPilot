// ---------- port: Home Assistant page (from KnobOS home_app.c) ----------
// Included from pages.inc when CONFIG_KP_PORT_HA is set. A kp list of the entities the host sends
// ({"t":"ha","st":"ok","items":[{"id","n","k":"light|switch|climate|sensor","s":"on|off|unavail","v":"62%","t":21.5}]});
// there is no HTTP, TLS or token on the knob: the daemon talks to Home Assistant (host/knobpilot/ports/ha.py)
// and polls only while this page is the visible one.
//   tap = toggle ({"t":"btn","page":"ha","id":"t:<entity>"})   long press on a climate row = adjust its target:
//   the knob then sends "c:<entity>:<steps>", the row turns amber, and it leaves adjust mode after 5 s without a turn.
// Colours: on = amber (lights) / green / climate amber, off and unavailable = dim. Rows are capped at HA_MAX and the
// list is rebuilt only when the content (hash of the rows) changes.
#define HA_MAX 12
#define HA_ADJ_MS 5000

typedef struct {
    char id[48], n[64], v[16];
    char k, s;   // k: l light, w switch, c climate, n sensor (no tap) · s: o on, f off, u unavailable
} ha_it_t;

static ha_it_t *s_ha_it;   // PSRAM, allocated in pg_ha_build: keeps 1.5 KB of internal BSS free for Wi-Fi
static int s_ha_n;
static char s_ha_adj[48];   // climate entity in adjust mode, "" = none
static char s_ha_empty[32] = "Waiting for host";
static uint32_t s_ha_hash;
static bool s_ha_built;
static lv_timer_t *s_ha_adj_timer;

static void ha_hold_cb(lv_event_t *e);

static void ha_rebuild(void)
{
    kp_list_t *k = &s_kpl[PG_HA];
    if (!k->list) return;
    kp_list_clear(PG_HA);
    char tap[HA_MAX][52];
    for (int i = 0; i < s_ha_n; i++) {
        ha_it_t *it = &s_ha_it[i];
        bool adj = it->k == 'c' && !strcmp(s_ha_adj, it->id);
        bool avail = it->s != 'u';
        dcol_fn col = !avail || it->s == 'f' ? c_dim : it->k == 'n' ? c_blue : it->k == 'l' || it->k == 'c' ? c_amber : c_green;
        if (adj) col = c_amber;
        bool tappable = avail && it->k != 'n' && !adj;
        snprintf(tap[i], sizeof(tap[i]), "t:%.46s", it->id);
        kp_row_t r = {.title = it->n, .sub = adj ? "Turn to set the target" : NULL, .value = it->v, .bar = -1, .color = col,
                      .tap = tappable ? tap[i] : NULL};
        lv_obj_t *row = kp_list_add(PG_HA, &r);
        if (tappable && it->k == 'c') lv_obj_add_event_cb(row, ha_hold_cb, LV_EVENT_LONG_PRESSED, (void *)(intptr_t)i);
    }
    kp_list_end(PG_HA);
}

static void ha_rebuild_async(void *arg) { ha_rebuild(); }   // never delete a row from inside its own event

static void ha_adj_set(const char *id)
{
    snprintf(s_ha_adj, sizeof(s_ha_adj), "%s", id);
    if (id[0]) {
        lv_timer_reset(s_ha_adj_timer);
        lv_timer_resume(s_ha_adj_timer);
    } else {
        lv_timer_pause(s_ha_adj_timer);
    }
}

static void ha_adj_timer_cb(lv_timer_t *t)
{
    ha_adj_set("");
    ha_rebuild();
}

static void ha_hold_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    lv_indev_wait_release(lv_indev_active());   // the release must not toggle the entity
    ha_adj_set(s_ha_it[(intptr_t)lv_event_get_user_data(e)].id);
    lv_async_call(ha_rebuild_async, NULL);
}

static void pg_ha_build(lv_obj_t *page)
{
    if (!s_ha_it) s_ha_it = heap_caps_calloc(HA_MAX, sizeof(ha_it_t), MALLOC_CAP_SPIRAM);
    kp_list_page(page, PG_HA, s_ha_empty);
    s_kpl[PG_HA].empty_text = s_ha_empty;
    s_ha_adj_timer = lv_timer_create(ha_adj_timer_cb, HA_ADJ_MS, NULL);
    lv_timer_pause(s_ha_adj_timer);
}

static void pg_ha_msg(const cJSON *m)   // {"t":"ha","st":"ok|noconf|auth|offline|error","items":[...]}
{
    if (!s_ha_it) return;
    const char *st = json_str(m, "st", "ok");
    const char *empty = !strcmp(st, "noconf") ? "HA not set up" : !strcmp(st, "auth") ? "HA token rejected"
                      : !strcmp(st, "offline") ? "HA offline" : !strcmp(st, "ok") ? "No entities" : "HA error";
    snprintf(s_ha_empty, sizeof(s_ha_empty), "%s", empty);
    int n = 0;
    uint32_t h = kp_fnv(2166136261u, empty);
    const cJSON *it;
    cJSON_ArrayForEach(it, cJSON_GetObjectItem(m, "items")) {
        if (n >= HA_MAX) break;
        ha_it_t *o = &s_ha_it[n++];
        snprintf(o->id, sizeof(o->id), "%s", json_str(it, "id", ""));
        snprintf(o->n, sizeof(o->n), "%s", json_str(it, "n", "?"));
        snprintf(o->v, sizeof(o->v), "%s", json_str(it, "v", ""));
        const char *k = json_str(it, "k", "switch"), *s = json_str(it, "s", "off");
        o->k = !strcmp(k, "light") ? 'l' : !strcmp(k, "climate") ? 'c' : !strcmp(k, "sensor") ? 'n' : 'w';
        o->s = !strcmp(s, "on") ? 'o' : !strcmp(s, "unavail") ? 'u' : 'f';
        h = kp_fnv(h, o->id);
        h = kp_fnv(h, o->n);
        h = kp_fnv(h, o->v);
        h = (h ^ (uint8_t)o->k) * 16777619u;
        h = (h ^ (uint8_t)o->s) * 16777619u;
    }
    s_ha_n = n;
    if (s_ha_adj[0]) {   // the entity left the list: nothing to adjust
        bool there = false;
        for (int i = 0; i < n; i++) there |= !strcmp(s_ha_adj, s_ha_it[i].id) && s_ha_it[i].s != 'u';
        if (!there) ha_adj_set("");
    }
    h = kp_fnv(h, s_ha_adj);
    if (s_ha_built && h == s_ha_hash) return;
    s_ha_built = true;
    s_ha_hash = h;
    ha_rebuild();
    menu_refresh();
    idle_refresh();
}

static bool pg_ha_knob(int steps)
{
    if (s_ha_adj[0]) {   // adjust mode: the turn is the climate target, in steps of its target_temp_step
        char id[64];
        snprintf(id, sizeof(id), "c:%.46s:%d", s_ha_adj, LV_CLAMP(-5, steps, 5));
        send_btn("ha", id);
        lv_timer_reset(s_ha_adj_timer);
        return true;
    }
    return kp_list_knob(steps);
}

static void pg_ha_leave(void)
{
    if (s_ha_adj[0]) {
        ha_adj_set("");
        ha_rebuild();
    }
}

static int ha_on_count(void)
{
    int c = 0;
    for (int i = 0; i < s_ha_n; i++) c += s_ha_it[i].s == 'o' && (s_ha_it[i].k == 'l' || s_ha_it[i].k == 'w');
    return c;
}
static void pg_ha_live(char *b, size_t n) { snprintf(b, n, s_ha_n ? "HA · %d on" : "Home Assistant", ha_on_count()); }

// Bubble icon: a light bulb (the Home bubble is KnobPilot's own house, not Home Assistant).
static void pg_ha_draw(lv_layer_t *L, int x, int y, int d, lv_color_t c, lv_color_t fill)
{
    float u = d * (d >= 60 ? 0.2f : 0.26f);
    int w = d >= 50 ? 3 : 2;
    int r = (int)(1.25f * u);
    mn_ring(L, x, y - (int)(0.35f * u), 2 * r, w, c);   // glass
    mn_line(L, x - 0.45f * u, y - 0.2f * u, x - 0.15f * u, y + 0.45f * u, 1, c);   // filament
    mn_line(L, x - 0.15f * u, y + 0.45f * u, x + 0.15f * u, y - 0.1f * u, 1, c);
    mn_line(L, x + 0.15f * u, y - 0.1f * u, x + 0.45f * u, y + 0.45f * u, 1, c);
    mn_rect(L, x - 0.55f * u, y + 0.95f * u, x + 0.55f * u, y + 1.15f * u + 1, 1, c, LV_OPA_COVER);   // screw base
    mn_rect(L, x - 0.35f * u, y + 1.3f * u, x + 0.35f * u, y + 1.5f * u + 1, 1, c, LV_OPA_COVER);
}
static void pg_ha_idle(char *b, size_t n) { snprintf(b, n, s_ha_n ? "Home · %d on" : "Home Assistant", ha_on_count()); }
