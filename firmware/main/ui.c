// KnobPilot UI: swipeable pages on a 360x360 round panel plus a Claude approval overlay.
//
//   [0] Theme   colour palettes: Auto (host) or a pinned stock theme   knob -> browse, live recolour
//   [1] Home    volume arc, now playing, media buttons        knob -> volume (host)
//   [2] System  CPU / RAM / disk rings + network               knob -> backlight
//   [3] Keys    ring of shortcut buttons                       knob -> scroll (host)
//   [4] Inbox   app notifications mirrored from macOS (Discord…)  knob -> scroll list
//   [5] Claude  session status + recent notifications          knob -> scroll list
//   Overlay     approval request: Deny / Allow / Terminal      knob -> choose, tap -> confirm
//   Game face   curtain over the pages while a game runs       knob -> volume (host)
#include "ui.h"
#include "boot_anim.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <stddef.h>

#include "esp_heap_caps.h"
#include "esp_system.h"
#include "nvs.h"
#include "esp_log.h"
#include "mbedtls/base64.h"
#include "esp_lvgl_port.h"
#include "esp_timer.h"
#include "hw.h"
#include "proto.h"
#include "board.h"

static const char *TAG = "ui";

// Montserrat + LVGL symbols, regenerated with Latin-1 + Latin Extended-A so Turkish text renders (ğ ş ı İ ö ü ç).
LV_FONT_DECLARE(kp_font_14);
LV_FONT_DECLARE(kp_font_16);
LV_FONT_DECLARE(kp_font_20);
LV_FONT_DECLARE(kp_font_28);
extern const lv_image_dsc_t cat_frames[];
extern const lv_image_dsc_t bt_icon_mouse, bt_icon_headset;
extern const int cat_frame_count;

// ---------- palette ----------
// Runtime palette. "Auto" follows the host's {"t":"theme","c":{...}} (Omarchy theme on Linux, the
// macOS appearance on a Mac); "Manual" pins one of the stock themes in themes_builtin.h, picked on the
// Theme page. A change recolours every widget in place (theme_swap), no restart. NVS keeps the mode,
// the pinned id and the last Auto palette, so the right colours are there from the first frame.
typedef struct {
    uint32_t bg, surf, surf2, track, text, dim, accent, claude, amber, blue, teal, green, red, mail, game, bar;
} palette_t;
#define PAL_N (sizeof(palette_t) / sizeof(uint32_t))
typedef struct { const char *id; const char *name; palette_t pal; } builtin_theme_t;
#include "themes_builtin.h"

static const palette_t PAL_DEFAULT = {
    .bg = 0x0B0B0E, .surf = 0x1A1A20, .surf2 = 0x2C2C34, .track = 0x24242C, .text = 0xF2F1EE, .dim = 0x8C8A93,
    .accent = 0xF2B35A, .claude = 0xD97757, .amber = 0xF2B35A, .blue = 0x6AA8FF, .teal = 0x5ED3B5,
    .green = 0x3FCF7F, .red = 0xF0545C, .mail = 0x6AA8FF, .game = 0xB48CFF, .bar = 0x8A898C,
};
static const struct { const char *key; size_t off; } PAL_KEYS[] = {
    {"bg", offsetof(palette_t, bg)},         {"surf", offsetof(palette_t, surf)},
    {"surf2", offsetof(palette_t, surf2)},   {"track", offsetof(palette_t, track)},
    {"text", offsetof(palette_t, text)},     {"dim", offsetof(palette_t, dim)},
    {"accent", offsetof(palette_t, accent)}, {"claude", offsetof(palette_t, claude)},
    {"amber", offsetof(palette_t, amber)},   {"blue", offsetof(palette_t, blue)},
    {"teal", offsetof(palette_t, teal)},     {"green", offsetof(palette_t, green)},
    {"red", offsetof(palette_t, red)},       {"mail", offsetof(palette_t, mail)},
    {"game", offsetof(palette_t, game)},     {"bar", offsetof(palette_t, bar)},
};
static palette_t s_pal;

#define C_BG      lv_color_hex(s_pal.bg)
#define C_SURF    lv_color_hex(s_pal.surf)
#define C_SURF2   lv_color_hex(s_pal.surf2)
#define C_TRACK   lv_color_hex(s_pal.track)
#define C_TEXT    lv_color_hex(s_pal.text)
#define C_DIM     lv_color_hex(s_pal.dim)
#define C_ACCENT  lv_color_hex(s_pal.accent)
#define C_CLAUDE  lv_color_hex(s_pal.claude)
#define C_AMBER   lv_color_hex(s_pal.amber)
#define C_BLUE    lv_color_hex(s_pal.blue)
#define C_TEAL    lv_color_hex(s_pal.teal)
#define C_GREEN   lv_color_hex(s_pal.green)
#define C_RED     lv_color_hex(s_pal.red)
#define C_MAIL    lv_color_hex(s_pal.mail)
#define C_GAME    lv_color_hex(s_pal.game)
#define C_BAR     lv_color_hex(s_pal.bar)
// Text drawn over the (darkened) album art stays light whatever the theme.
#define ONART_HEX     0xF2F1EFu
#define ONART_DIM_HEX 0xBDBBC4u
#define C_ONART      lv_color_hex(ONART_HEX)
#define C_ONART_DIM  lv_color_hex(ONART_DIM_HEX)

static uint32_t *pal_slot(palette_t *p, size_t i) { return (uint32_t *)p + i; }

static uint32_t rgb_lum(uint32_t c)   // 0..255, rough perceived brightness
{
    return (((c >> 16) & 0xFF) * 54 + ((c >> 8) & 0xFF) * 183 + (c & 0xFF) * 19) >> 8;
}
static bool pal_light(const palette_t *p) { return rgb_lum(p->bg) > 128; }

// theme_swap() finds each widget's palette role by its colour, so no two roles (and none of the fixed
// colours) may share a value. Nudging the low bits by a step or two is invisible.
static void pal_normalize(palette_t *p)
{
    static const uint32_t fixed[] = {ONART_HEX, ONART_DIM_HEX, 0x000000, 0xFFFFFF};
    for (size_t i = 0; i < PAL_N; i++) {
        uint32_t *v = pal_slot(p, i);
        for (uint32_t k = 0; k < 64; k++) {
            uint32_t c = *v ^ k;
            bool clash = false;
            for (size_t j = 0; j < i && !clash; j++) clash = *pal_slot(p, j) == c;
            for (size_t j = 0; j < sizeof(fixed) / sizeof(fixed[0]) && !clash; j++) clash = fixed[j] == c;
            if (!clash) { *v = c; break; }
        }
    }
}

// Persistent theme choice.
#define THEME_STORE_VER 1
typedef struct {
    uint8_t ver;
    uint8_t manual;           // 1: pinned to `id`; 0: Auto
    uint8_t has_auto;         // auto_pal holds a palette the host sent
    uint8_t hint_done;        // "Themes" hint on Home seen
    char id[24];              // pinned builtin id
    char auto_name[32];       // last name the host sent ("gruvbox", "knobpilot")
    char auto_src[12];        // "Omarchy", "macOS" or ""
    palette_t auto_pal;
} theme_store_t;
static theme_store_t s_th;

static int builtin_find(const char *id)
{
    for (int i = 0; i < BUILTIN_THEME_COUNT; i++)
        if (strcmp(BUILTIN_THEMES[i].id, id) == 0) return i;
    return -1;
}

// Palette of a Theme page entry: 0 = Auto, 1.. = BUILTIN_THEMES.
static palette_t theme_entry_pal(int e)
{
    palette_t p = e > 0 ? BUILTIN_THEMES[e - 1].pal : s_th.has_auto ? s_th.auto_pal : PAL_DEFAULT;
    pal_normalize(&p);
    return p;
}

static int theme_active_entry(void)
{
    int b = s_th.manual ? builtin_find(s_th.id) : -1;
    return b < 0 ? 0 : b + 1;
}

static void theme_store_save(void)
{
    nvs_handle_t h;
    if (nvs_open("knobpilot", NVS_READWRITE, &h) != ESP_OK) return;
    if (nvs_set_blob(h, "thm", &s_th, sizeof(s_th)) == ESP_OK) nvs_commit(h);
    nvs_close(h);
}

static void palette_load(void)
{
    memset(&s_th, 0, sizeof(s_th));
    nvs_handle_t h;
    if (nvs_open("knobpilot", NVS_READONLY, &h) == ESP_OK) {
        size_t len = sizeof(s_th);
        if (nvs_get_blob(h, "thm", &s_th, &len) != ESP_OK || len != sizeof(s_th) || s_th.ver != THEME_STORE_VER) {
            memset(&s_th, 0, sizeof(s_th));
            // Older firmware kept only the host palette (13 colours) under "pal".
            uint32_t old[13];
            len = sizeof(old);
            if (nvs_get_blob(h, "pal", old, &len) == ESP_OK && len == sizeof(old)) {
                s_th.auto_pal = PAL_DEFAULT;
                memcpy(&s_th.auto_pal, old, sizeof(old));
                s_th.auto_pal.mail = s_th.auto_pal.blue;
                s_th.has_auto = 1;
            }
        }
        nvs_close(h);
    }
    s_th.ver = THEME_STORE_VER;
    s_th.id[sizeof(s_th.id) - 1] = s_th.auto_name[sizeof(s_th.auto_name) - 1] = s_th.auto_src[sizeof(s_th.auto_src) - 1] = 0;
    s_pal = theme_entry_pal(theme_active_entry());
}

// ---------- animation helpers ----------
static void anim_opa_cb(void *o, int32_t v) { lv_obj_set_style_opa((lv_obj_t *)o, (lv_opa_t)v, 0); }
static void anim_img_opa_cb(void *o, int32_t v) { lv_obj_set_style_image_opa((lv_obj_t *)o, (lv_opa_t)v, 0); }
static void anim_y_cb(void *o, int32_t v) { lv_obj_set_y((lv_obj_t *)o, v); }
static void anim_arc_cb(void *o, int32_t v) { lv_arc_set_value((lv_obj_t *)o, (int16_t)v); }
static void anim_bright_cb(void *var, int32_t v) { display_set_brightness((int)v); }
static int s_bright_key;   // lv_anim "variable" for the backlight ramp

static void anim_run(void *var, lv_anim_exec_xcb_t cb, int32_t from, int32_t to, uint32_t ms,
                     lv_anim_path_cb_t path, lv_anim_completed_cb_t done)
{
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, var);
    lv_anim_set_exec_cb(&a, cb);
    lv_anim_set_values(&a, from, to);
    lv_anim_set_duration(&a, ms);
    lv_anim_set_path_cb(&a, path ? path : lv_anim_path_ease_out);
    if (done) lv_anim_set_completed_cb(&a, done);
    lv_anim_start(&a);
}

// Arc glides to its new value instead of jumping (session switch, usage update).
static void arc_glide(lv_obj_t *arc, int to)
{
    int from = lv_arc_get_value(arc);
    lv_anim_delete(arc, anim_arc_cb);
    if (from == to) return;
    anim_run(arc, anim_arc_cb, from, to, 650, lv_anim_path_ease_in_out, NULL);
}

static void bright_ramp(int to, uint32_t ms)
{
    lv_anim_delete(&s_bright_key, anim_bright_cb);
    anim_run(&s_bright_key, anim_bright_cb, display_get_brightness(), to, ms, lv_anim_path_ease_in_out, NULL);
}

#define PAGE_COUNT 7
enum { PG_THEME, PG_HOME, PG_SYSTEM, PG_KEYS, PG_INBOX, PG_CLAUDE, PG_BT };
static const char *PAGE_NAMES[PAGE_COUNT] = {"theme", "home", "system", "keys", "inbox", "claude", "bt"};

// ---------- state ----------
static lv_obj_t *s_tv;
static lv_obj_t *s_dots[PAGE_COUNT], *s_dot_bar;
static lv_obj_t *s_link_dot;
static int s_page;
static volatile bool s_ui_ready;   // host messages are ignored until the UI objects exist

// home
static lv_obj_t *s_vol_arc, *s_vol_lbl, *s_vol_unit, *s_time_lbl, *s_title_lbl, *s_artist_lbl, *s_play_btn_lbl;
static int s_vol = 50;
static bool s_muted;
static int64_t s_vol_local_until;   // ignore host volume echoes briefly after local knob moves

// queue ("playlist") tile below home: swipe up from the music page
#define MAX_QUEUE 20
static lv_obj_t *s_queue_tile, *s_queue_list, *s_queue_empty, *s_queue_status;
static int s_queue_focus = -1;
static bool s_in_queue;   // the queue tile is the visible one (s_page stays PG_HOME)
static char s_queue_id[MAX_QUEUE][12];

// album art background (home page): host sends ART_DST x ART_DST RGB565, drawn 1:1
#define ART_DST 360
#define ART_BYTES (ART_DST * ART_DST * 2)
static lv_obj_t *s_art_img;
static lv_obj_t *s_art_top;   // new cover cross-fading in over s_art_img
static uint16_t *s_art_fb[2];          // double buffered: RX task fills the back one
static int s_art_front;
static lv_image_dsc_t s_art_dsc[2];   // one descriptor per buffer so LVGL never reuses a stale source
static char s_art_id[16];
static size_t s_art_got;

// system
#define GAUGES 3
static lv_obj_t *s_g_arc[GAUGES], *s_g_lbl[GAUGES], *s_net_lbl, *s_bright_lbl;
static lv_obj_t *s_fps_lbl, *s_fps_unit;   // in-game frame rate, replaces the cat while a game reports fps
static lv_obj_t *s_cat;
static lv_timer_t *s_cat_timer;
static int s_cat_frame;
static lv_timer_t *s_bright_timer;

// keys
#define MAX_KEYS 8
static lv_obj_t *s_keys_page, *s_keys_title;
static lv_obj_t *s_key_btn[MAX_KEYS];
static char s_key_id[MAX_KEYS][24];
static char s_key_label[MAX_KEYS][24];
static int s_key_count, s_key_focus;
static int s_inbox_focus = -1, s_sess_focus = -1;

// claude
static lv_obj_t *s_claude_status, *s_claude_list, *s_claude_empty;
static lv_obj_t *s_usage_arc, *s_ctx_arc, *s_usage_lbl;
static int s_usage_h5 = -1, s_usage_d7 = -1;      // effective usage shown (selected session's, else account-wide)
static int s_glob_h5 = -1, s_glob_d7 = -1;
static char s_glob_r5[10], s_glob_r7[10];        // time until each plan window resets ("2h13", "3d4h")
static char s_usage_r5[10], s_usage_r7[10];        // last account-wide `usage` message
static char s_usage_ul[28];                       // provider label of the selected session ("" = none)

// battery of connected peripherals (Bluetooth headphones, mouse, keyboard...)
#define MAX_BT 6
static lv_obj_t *s_bt_list, *s_bt_empty;
static int s_bt_focus = -1;
static int s_bt_n;
static int s_bt_pct[MAX_BT];
static char s_bt_name[MAX_BT][32];    // full name (page rows)
static char s_bt_short[MAX_BT][12];   // short name (idle faces)
static char s_bt_kind[MAX_BT];        // k keyboard, m mouse, h headset, b other

// inbox
static lv_obj_t *s_inbox_list, *s_inbox_empty, *s_inbox_status;

// idle / sleep screen: contextual to the page the user was on
static lv_obj_t *s_idle;
static bool s_idle_on;
static uint32_t s_idle_ms = 30000;
// Screen care (IPS LCD: no burn-in, but static content can leave faint image retention and the
// backlight wears): the idle face drifts a few pixels every minute and the backlight switches off
// after a long quiet spell. All knobs here; the host can change the timeouts with {"t":"idle"}.
#define ORBIT_STEP_MS   60000
#define ORBIT_PX        2
static uint32_t s_off_ms = 10 * 60 * 1000;   // idle -> backlight off (0 = never)
static uint32_t s_idle_since;                 // lv_tick when the idle face (or last wake-up of it) began
static bool s_backlight_off;
static int s_orbit_step;
static int s_idle_page;
static int s_idle_saved_bright;
static int idle_dim_level(void) { return s_idle_saved_bright > 30 ? s_idle_saved_bright / 3 : 10; }
static lv_obj_t *s_idle_clock, *s_idle_big, *s_idle_sub, *s_idle_cat;
static lv_obj_t *s_idle_bt;                           // peripheral batteries, top of every idle face
static lv_obj_t *s_idle_usage_arc, *s_idle_ctx_arc;   // Claude idle face
static lv_obj_t *s_idle_media_icon;                   // media idle face: gesture feedback
static lv_obj_t *s_idle_art, *s_idle_art_top;        // media idle face: cover + cross-fade layer
static char s_time_str[8] = "--:--", s_date_str[24] = "", s_track[96] = "", s_artist_str[64] = "";
static int s_cpu, s_unread, s_fps;
static bool s_playing;
static bool s_game_on;   // a game is running on the host: no idle face, game curtain available
static bool s_game_up;   // the curtain covers the pages
static void game_render_volume(void);
static void game_render_media(void);
static void render_dots(void);
static char s_claude_status_str[64] = "";

// toast
static lv_obj_t *s_toast, *s_toast_title, *s_toast_body;
static lv_timer_t *s_toast_timer;

// approval overlay
#define ASK_QUEUE 8
typedef struct {
    char id[40];
    char tool[40];
    char detail[320];
    char project[64];
    int timeout_s;
    bool focus;   // question, not a permission: one FOCUS button, no allow/deny
    int64_t deadline_us;
} ask_t;
static ask_t s_asks[ASK_QUEUE];
static int s_ask_count;
static lv_obj_t *s_ov_hdr, *s_ov_hint;
static lv_obj_t *s_ov, *s_ov_arc, *s_ov_tool, *s_ov_detail, *s_ov_project, *s_ov_btn, *s_ov_btn_lbl, *s_ov_queue;
static lv_timer_t *s_ov_timer;
static int s_choice;   // 0 deny, 1 allow, 2 terminal
static const char *CHOICE_NAME[3] = {"deny", "allow", "terminal"};
static const char *CHOICE_TEXT[3] = {"DENY", "ALLOW", "TERMINAL"};
#define ASK_FOCUS (s_ask_count && s_asks[0].focus)

static uint32_t color_u32(lv_color_t c) { return lv_color_to_u32(c) & 0xFFFFFF; }

// theme page / game screen (defined further down)
static void toast_show_ms(const char *title, const char *body, lv_color_t accent, uint32_t ms);
static void go_page(int page, bool queue);
static void game_preview(bool on);
static void game_strip(const char *text);
static void theme_cancel(bool toast);
static void theme_page_refresh(void);
static void theme_focus_step(int steps);
static void pv_wake_buttons(void);
static bool theme_session(void);

// ---------- helpers ----------
static lv_obj_t *label(lv_obj_t *parent, const lv_font_t *font, lv_color_t color, const char *text)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, color, 0);
    lv_label_set_text(l, text);
    return l;
}

static lv_obj_t *ring(lv_obj_t *parent, int size, int width, lv_color_t color, int start, int end)
{
    lv_obj_t *a = lv_arc_create(parent);
    lv_obj_set_size(a, size, size);
    lv_obj_center(a);
    lv_arc_set_rotation(a, start);
    lv_arc_set_bg_angles(a, 0, end - start);
    lv_arc_set_range(a, 0, 100);
    lv_arc_set_value(a, 0);
    lv_obj_remove_style(a, NULL, LV_PART_KNOB);
    lv_obj_remove_flag(a, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_arc_width(a, width, LV_PART_MAIN);
    lv_obj_set_style_arc_width(a, width, LV_PART_INDICATOR);
    lv_obj_set_style_arc_color(a, C_TRACK, LV_PART_MAIN);
    lv_obj_set_style_arc_color(a, color, LV_PART_INDICATOR);
    lv_obj_set_style_arc_rounded(a, true, LV_PART_MAIN);
    lv_obj_set_style_arc_rounded(a, true, LV_PART_INDICATOR);
    return a;
}

static lv_obj_t *round_btn(lv_obj_t *parent, int size, lv_color_t bg, const char *sym, const lv_font_t *font)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_set_size(b, size, size);
    lv_obj_set_style_radius(b, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(b, bg, 0);
    lv_obj_set_style_bg_color(b, lv_color_lighten(bg, 40), LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_t *l = label(b, font, C_TEXT, sym);
    lv_obj_center(l);
    return b;
}

static const char *json_str(const cJSON *o, const char *key, const char *def)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsString(v) && v->valuestring ? v->valuestring : def;
}

static int json_int(const cJSON *o, const char *key, int def)
{
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(o, key);
    return cJSON_IsNumber(v) ? (int)v->valuedouble : def;
}

static bool json_has(const cJSON *o, const char *key)
{
    return cJSON_GetObjectItemCaseSensitive(o, key) != NULL;
}

static void send_btn(const char *page, const char *id)
{
    cJSON *o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "t", "btn");
    cJSON_AddStringToObject(o, "page", page);
    cJSON_AddStringToObject(o, "id", id);
    proto_send(o);
}

static void btn_event_cb(lv_event_t *e)
{
    const char *id = (const char *)lv_event_get_user_data(e);
    haptic_play(HAPTIC_CLICK);
    send_btn(PAGE_NAMES[s_page], id);
}

// ---------- page: home ----------
static void home_render_volume(void)
{
    lv_arc_set_value(s_vol_arc, s_vol);
    lv_obj_set_style_arc_color(s_vol_arc, s_muted ? C_DIM : C_AMBER, LV_PART_INDICATOR);   // amber = volume
    if (s_muted) {
        lv_label_set_text(s_vol_lbl, LV_SYMBOL_MUTE);
        lv_label_set_text(s_vol_unit, "muted");
    } else {
        lv_label_set_text_fmt(s_vol_lbl, "%d", s_vol);
        lv_label_set_text(s_vol_unit, "volume");
    }
    game_render_volume();
}

// Labels over the album art switch to fixed light colours; without art they follow the theme.
static void home_art_colors(bool art)
{
    lv_obj_set_style_text_color(s_time_lbl, art ? C_ONART_DIM : C_DIM, 0);
    lv_obj_set_style_text_color(s_vol_lbl, art ? C_ONART : C_TEXT, 0);
    lv_obj_set_style_text_color(s_vol_unit, art ? C_ONART_DIM : C_DIM, 0);
    lv_obj_set_style_text_color(s_title_lbl, art ? C_ONART : C_TEXT, 0);
    lv_obj_set_style_text_color(s_artist_lbl, art ? C_ONART_DIM : C_DIM, 0);
}

static void art_fade_in(void)
{
    anim_run(s_art_img, anim_img_opa_cb, LV_OPA_TRANSP, LV_OPA_COVER, 450, NULL, NULL);
}

// Idle face cover: same cross-fade on its own pair of images.
static void idle_art_xfade_done(lv_anim_t *a)
{
    if (!s_idle_art) return;
    lv_image_set_src(s_idle_art, lv_image_get_src(s_idle_art_top));
    lv_obj_add_flag(s_idle_art_top, LV_OBJ_FLAG_HIDDEN);
}

// Cross-fade finished (or cut short by the next cover): the bottom image takes the new cover.
static void art_xfade_done(lv_anim_t *a)
{
    lv_image_set_src(s_art_img, lv_image_get_src(s_art_top));
    lv_obj_set_style_image_opa(s_art_img, LV_OPA_COVER, 0);
    lv_obj_add_flag(s_art_top, LV_OBJ_FLAG_HIDDEN);
}

static void build_home(lv_obj_t *page)
{
    // Created first so it stays behind everything else on the page.
    s_art_img = lv_image_create(page);
    lv_obj_center(s_art_img);
    lv_obj_add_flag(s_art_img, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(s_art_img, LV_OBJ_FLAG_CLICKABLE);
    s_art_top = lv_image_create(page);
    lv_obj_center(s_art_top);
    lv_obj_add_flag(s_art_top, LV_OBJ_FLAG_HIDDEN);
    lv_obj_remove_flag(s_art_top, LV_OBJ_FLAG_CLICKABLE);

    s_vol_arc = ring(page, 336, 14, C_AMBER, 135, 405);

    s_time_lbl = label(page, &kp_font_20, C_DIM, "--:--");
    lv_obj_align(s_time_lbl, LV_ALIGN_TOP_MID, 0, 48);

    // Center: tap to mute.
    lv_obj_t *center = lv_button_create(page);
    lv_obj_set_size(center, 150, 96);
    lv_obj_align(center, LV_ALIGN_CENTER, 0, -54);
    lv_obj_set_style_bg_opa(center, LV_OPA_TRANSP, 0);
    lv_obj_set_style_shadow_width(center, 0, 0);
    lv_obj_add_event_cb(center, btn_event_cb, LV_EVENT_CLICKED, (void *)"mute");
    s_vol_lbl = label(center, &lv_font_montserrat_48, C_TEXT, "--");
    lv_obj_align(s_vol_lbl, LV_ALIGN_CENTER, 0, -10);
    s_vol_unit = label(center, &kp_font_14, C_DIM, "volume");
    lv_obj_align(s_vol_unit, LV_ALIGN_CENTER, 0, 26);

    s_title_lbl = label(page, &kp_font_16, C_TEXT, "Nothing playing");
    lv_label_set_long_mode(s_title_lbl, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_width(s_title_lbl, 210);
    lv_obj_set_style_text_align(s_title_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_title_lbl, LV_ALIGN_CENTER, 0, 10);
    s_artist_lbl = label(page, &kp_font_14, C_DIM, "");
    lv_label_set_long_mode(s_artist_lbl, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_artist_lbl, 190, lv_font_get_line_height(&kp_font_14));   // one line, never over the buttons
    lv_obj_set_style_text_align(s_artist_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_artist_lbl, LV_ALIGN_CENTER, 0, 32);

    // Big media buttons in the bottom gap of the volume arc; touch area extends past the visible circle.
    static const struct { const char *sym; const char *id; int x; int y; } media[] = {
        {LV_SYMBOL_PREV, "prev", -80, 88}, {LV_SYMBOL_PLAY, "playpause", 0, 100}, {LV_SYMBOL_NEXT, "next", 80, 88},
    };
    for (int i = 0; i < 3; i++) {
        lv_obj_t *b = round_btn(page, i == 1 ? 76 : 62, i == 1 ? C_SURF2 : C_SURF, media[i].sym,
                                i == 1 ? &kp_font_28 : &kp_font_20);
        lv_obj_set_ext_click_area(b, 10);
        lv_obj_set_style_bg_opa(b, LV_OPA_80, 0);
        lv_obj_align(b, LV_ALIGN_CENTER, media[i].x, media[i].y);
        lv_obj_add_event_cb(b, btn_event_cb, LV_EVENT_CLICKED, (void *)media[i].id);
        if (i == 1) s_play_btn_lbl = lv_obj_get_child(b, 0);
    }
    home_render_volume();
}

// ---------- page: system ----------
static void bright_hide_cb(lv_timer_t *t)
{
    lv_obj_add_flag(s_bright_lbl, LV_OBJ_FLAG_HIDDEN);
    lv_timer_pause(t);
}

// Running cat: frame period follows CPU load (idle stroll -> full sprint).
static void cat_tick_cb(lv_timer_t *t)
{
    if (s_page != PG_SYSTEM) return;   // no redraws while the page is off-screen
    s_cat_frame = (s_cat_frame + 1) % cat_frame_count;
    lv_image_set_src(s_cat, &cat_frames[s_cat_frame]);
    if (s_idle_cat) lv_image_set_src(s_idle_cat, &cat_frames[s_cat_frame]);
}

static void cat_set_cpu(int cpu)
{
    if (cpu < 0) cpu = 0;
    if (cpu > 100) cpu = 100;
    uint32_t period = 200 - (uint32_t)cpu * 170 / 100;   // 200 ms .. 30 ms per frame
    lv_timer_set_period(s_cat_timer, period);
}

static void build_system(lv_obj_t *page)
{
    lv_color_t cols[GAUGES] = {C_CLAUDE, C_BLUE, C_TEAL};
    static const char *names[GAUGES] = {"CPU", "RAM", "DISK"};
    for (int i = 0; i < GAUGES; i++) {
        int size = 336 - i * 44;
        s_g_arc[i] = ring(page, size, 14, cols[i], 135, 405);
        s_g_lbl[i] = label(page, i == 0 ? &kp_font_28 : &kp_font_16, cols[i], "");
        lv_label_set_text_fmt(s_g_lbl[i], "%s --", names[i]);
    }
    s_cat = lv_image_create(page);
    lv_image_set_src(s_cat, &cat_frames[0]);
    lv_obj_set_style_image_recolor(s_cat, C_TEXT, 0);
    lv_obj_set_style_image_recolor_opa(s_cat, LV_OPA_COVER, 0);
    lv_obj_align(s_cat, LV_ALIGN_CENTER, 0, -42);
    s_cat_timer = lv_timer_create(cat_tick_cb, 200, NULL);

    s_fps_lbl = label(page, &lv_font_montserrat_48, C_TEXT, "");
    lv_obj_align(s_fps_lbl, LV_ALIGN_CENTER, 0, -62);
    s_fps_unit = label(page, &kp_font_14, C_DIM, "FPS");
    lv_obj_align(s_fps_unit, LV_ALIGN_CENTER, 0, -26);
    lv_obj_add_flag(s_fps_lbl, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_fps_unit, LV_OBJ_FLAG_HIDDEN);

    lv_obj_align(s_g_lbl[0], LV_ALIGN_CENTER, 0, 10);
    lv_obj_align(s_g_lbl[1], LV_ALIGN_CENTER, -46, 42);
    lv_obj_align(s_g_lbl[2], LV_ALIGN_CENTER, 50, 42);

    s_net_lbl = label(page, &kp_font_14, C_DIM, LV_SYMBOL_DOWNLOAD " --   " LV_SYMBOL_UPLOAD " --");
    // Bottom chord between the ring ends is ~190 px: fixed width, centred, never wider.
    lv_obj_set_width(s_net_lbl, 190);
    lv_obj_set_style_text_align(s_net_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_label_set_long_mode(s_net_lbl, LV_LABEL_LONG_DOT);
    lv_obj_align(s_net_lbl, LV_ALIGN_BOTTOM_MID, 0, -46);

    s_bright_lbl = label(page, &kp_font_16, C_TEXT, "");
    lv_obj_set_style_bg_color(s_bright_lbl, C_SURF, 0);
    lv_obj_set_style_bg_opa(s_bright_lbl, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(s_bright_lbl, 14, 0);
    lv_obj_set_style_pad_hor(s_bright_lbl, 14, 0);
    lv_obj_set_style_pad_ver(s_bright_lbl, 6, 0);
    lv_obj_align(s_bright_lbl, LV_ALIGN_TOP_MID, 0, 70);
    lv_obj_add_flag(s_bright_lbl, LV_OBJ_FLAG_HIDDEN);
    s_bright_timer = lv_timer_create(bright_hide_cb, 1200, NULL);
    lv_timer_pause(s_bright_timer);
}

// ---------- knob focus (no push button: knob moves the highlight, a tap confirms) ----------
static void focus_mark(lv_obj_t *o, bool on)
{
    if (!o) return;
    lv_obj_set_style_outline_color(o, C_ACCENT, 0);
    lv_obj_set_style_outline_pad(o, 3, 0);
    lv_obj_set_style_outline_width(o, on ? 3 : 0, 0);
}

// Moves the highlight inside a list container; returns the newly focused child (or NULL).
static lv_obj_t *list_focus_move(lv_obj_t *list, int *idx, int steps)
{
    int n = (int)lv_obj_get_child_count(list);
    if (n == 0) return NULL;
    if (*idx >= 0 && *idx < n) focus_mark(lv_obj_get_child(list, *idx), false);
    *idx = (*idx < 0) ? 0 : *idx + steps;
    if (*idx < 0) *idx = 0;
    if (*idx >= n) *idx = n - 1;
    lv_obj_t *c = lv_obj_get_child(list, *idx);
    focus_mark(c, true);
    lv_obj_scroll_to_view(c, LV_ANIM_ON);
    return c;
}

// ---------- page: keys ----------
static const char *sym_from_name(const char *n)
{
    static const struct { const char *name; const char *sym; } map[] = {
        {"play", LV_SYMBOL_PLAY},       {"pause", LV_SYMBOL_PAUSE},   {"prev", LV_SYMBOL_PREV},
        {"next", LV_SYMBOL_NEXT},       {"mute", LV_SYMBOL_MUTE},     {"volume", LV_SYMBOL_VOLUME_MAX},
        {"mic", LV_SYMBOL_AUDIO},       {"image", LV_SYMBOL_IMAGE},   {"lock", LV_SYMBOL_EYE_CLOSE},
        {"home", LV_SYMBOL_HOME},       {"settings", LV_SYMBOL_SETTINGS}, {"power", LV_SYMBOL_POWER},
        {"refresh", LV_SYMBOL_REFRESH}, {"wifi", LV_SYMBOL_WIFI},     {"edit", LV_SYMBOL_EDIT},
        {"copy", LV_SYMBOL_COPY},       {"paste", LV_SYMBOL_PASTE},   {"cut", LV_SYMBOL_CUT},
        {"file", LV_SYMBOL_FILE},       {"folder", LV_SYMBOL_DIRECTORY}, {"bell", LV_SYMBOL_BELL},
        {"ok", LV_SYMBOL_OK},           {"close", LV_SYMBOL_CLOSE},   {"keyboard", LV_SYMBOL_KEYBOARD},
        {"shuffle", LV_SYMBOL_SHUFFLE}, {"loop", LV_SYMBOL_LOOP},     {"eye", LV_SYMBOL_EYE_OPEN},
        {"up", LV_SYMBOL_UP},           {"down", LV_SYMBOL_DOWN},     {"plus", LV_SYMBOL_PLUS},
    };
    for (size_t i = 0; i < sizeof(map) / sizeof(map[0]); i++)
        if (strcmp(map[i].name, n) == 0) return map[i].sym;
    return NULL;
}

static void keys_focus(int i)
{
    if (s_key_count == 0) return;
    focus_mark(s_key_btn[s_key_focus], false);
    s_key_focus = ((i % s_key_count) + s_key_count) % s_key_count;
    focus_mark(s_key_btn[s_key_focus], true);
    lv_label_set_text(s_keys_title, s_key_label[s_key_focus]);
}

static void key_event_cb(lv_event_t *e)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    haptic_play(HAPTIC_CLICK);
    keys_focus(i);
    lv_label_set_text(s_keys_title, s_key_label[i]);
    send_btn("keys", s_key_id[i]);
}

static void keys_set(int n, const char *ids[], const char *syms[], const char *labels[])
{
    for (int i = 0; i < MAX_KEYS; i++) {
        if (s_key_btn[i]) {
            lv_obj_delete(s_key_btn[i]);
            s_key_btn[i] = NULL;
        }
    }
    if (n > MAX_KEYS) n = MAX_KEYS;
    const int radius = 112;
    for (int i = 0; i < n; i++) {
        snprintf(s_key_id[i], sizeof(s_key_id[i]), "%s", ids[i]);
        snprintf(s_key_label[i], sizeof(s_key_label[i]), "%s", labels[i]);
        const char *sym = sym_from_name(syms[i]);
        lv_obj_t *b = round_btn(s_keys_page, 68, C_SURF, sym ? sym : labels[i],
                                sym ? &kp_font_28 : &kp_font_14);
        // Ring layout, first button at 12 o'clock, clockwise.
        int32_t ang = (int32_t)(i * 3600 / n) - 900;   // tenths of a degree
        int x = (int)(lv_trigo_cos((int16_t)(ang / 10)) * radius / LV_TRIGO_SIN_MAX);
        int y = (int)(lv_trigo_sin((int16_t)(ang / 10)) * radius / LV_TRIGO_SIN_MAX);
        lv_obj_align(b, LV_ALIGN_CENTER, x, y);
        lv_obj_add_event_cb(b, key_event_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        s_key_btn[i] = b;
    }
    s_key_count = n;
    s_key_focus = 0;
    keys_focus(0);
}

// Tapping the centre runs the shortcut the knob points at.
static void keys_center_cb(lv_event_t *e)
{
    if (s_key_count == 0) return;
    haptic_play(HAPTIC_CLICK);
    send_btn("keys", s_key_id[s_key_focus]);
}

static void build_keys(lv_obj_t *page)
{
    s_keys_page = page;
    s_keys_title = label(page, &kp_font_16, C_TEXT, "Shortcuts");
    lv_label_set_long_mode(s_keys_title, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_keys_title, 120);
    lv_obj_set_style_text_align(s_keys_title, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_pad_all(s_keys_title, 14, 0);
    lv_obj_add_flag(s_keys_title, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(s_keys_title, keys_center_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_center(s_keys_title);
    const char *ids[] = {"playpause", "mic", "screenshot", "lock", "mission", "dnd"};
    const char *syms[] = {"play", "mic", "image", "lock", "home", "bell"};
    const char *labels[] = {"Play / Pause", "Mic mute", "Screenshot", "Lock screen", "Mission Control", "Focus"};
    keys_set(6, ids, syms, labels);
}

// ---------- feed list (Inbox + Claude pages) ----------
static lv_obj_t *feed_create(lv_obj_t *page, lv_obj_t **empty, const char *empty_text)
{
    lv_obj_t *list = lv_obj_create(page);
    lv_obj_set_size(list, 278, 214);
    lv_obj_align(list, LV_ALIGN_CENTER, 0, 34);
    lv_obj_set_style_bg_opa(list, LV_OPA_TRANSP, 0);
    lv_obj_set_style_border_width(list, 0, 0);
    // Room for the knob focus outline (3 px pad + 3 px width) so it is not clipped by the list edges.
    lv_obj_set_style_pad_all(list, 7, 0);
    lv_obj_set_style_pad_row(list, 10, 0);
    lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scrollbar_mode(list, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_scroll_dir(list, LV_DIR_VER);
    *empty = label(list, &kp_font_14, C_DIM, empty_text);
    return list;
}

static lv_obj_t *feed_add(lv_obj_t *list, lv_obj_t **empty, const char *title, const char *body, lv_color_t accent)
{
    if (*empty) {
        lv_obj_delete(*empty);
        *empty = NULL;
    }
    if (list == s_inbox_list && s_inbox_focus >= 0) s_inbox_focus++;   // new item is inserted above the focus
    lv_obj_t *item = lv_obj_create(list);
    lv_obj_set_size(item, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(item, C_SURF, 0);
    lv_obj_set_style_radius(item, 12, 0);
    lv_obj_set_style_border_width(item, 0, 0);
    lv_obj_set_style_border_side(item, LV_BORDER_SIDE_LEFT, 0);
    lv_obj_set_style_border_color(item, accent, 0);
    lv_obj_set_style_border_width(item, 3, 0);
    lv_obj_set_style_pad_all(item, 8, 0);
    lv_obj_set_style_pad_row(item, 2, 0);
    lv_obj_set_flex_flow(item, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(item, LV_OBJ_FLAG_SCROLLABLE);
    // Light themes: app colours are pulled toward the text colour so the source line stays readable.
    lv_obj_t *t = label(item, &kp_font_14, pal_light(&s_pal) ? lv_color_mix(C_TEXT, accent, 140) : accent, title);
    lv_label_set_long_mode(t, LV_LABEL_LONG_DOT);
    lv_obj_set_width(t, lv_pct(100));
    lv_obj_t *b = label(item, &kp_font_14, C_TEXT, body);
    lv_label_set_long_mode(b, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(b, lv_pct(100));
    lv_obj_set_style_max_height(b, 54, 0);
    // Newest on top; keep at most 12.
    lv_obj_move_to_index(item, 0);
    while (lv_obj_get_child_count(list) > 12)
        lv_obj_delete(lv_obj_get_child(list, -1));
    lv_obj_scroll_to_y(list, 0, LV_ANIM_ON);
    return item;
}

static lv_obj_t *page_header(lv_obj_t *page, const char *text, lv_color_t dot_color, lv_obj_t **status_out)
{
    lv_obj_t *dot = lv_obj_create(page);
    lv_obj_set_size(dot, 12, 12);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(dot, dot_color, 0);
    lv_obj_set_style_border_width(dot, 0, 0);
    lv_obj_t *title = label(page, &kp_font_20, C_TEXT, text);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 8, 46);
    lv_obj_align_to(dot, title, LV_ALIGN_OUT_LEFT_MID, -8, 0);
    *status_out = label(page, &kp_font_14, C_DIM, "");
    lv_obj_align(*status_out, LV_ALIGN_TOP_MID, 0, 76);
    return title;
}

// ---------- page: inbox ----------
static void build_inbox(lv_obj_t *page)
{
    page_header(page, "Inbox", C_MAIL, &s_inbox_status);
    lv_label_set_text(s_inbox_status, "Discord, Slack, Mail…");
    s_inbox_list = feed_create(page, &s_inbox_empty, "No messages yet");
}

// ---------- page: battery (connected peripherals) ----------
static lv_color_t bt_color(int p) { return p <= 15 ? C_RED : p <= 30 ? C_AMBER : C_GREEN; }

static void build_bt(lv_obj_t *page)
{
    lv_obj_t *status;
    page_header(page, "Battery", C_GREEN, &status);
    lv_label_set_text(status, "connected devices");
    s_bt_list = feed_create(page, &s_bt_empty, "No devices with a battery");
}

// Idle-face row: icon + percent for the (up to) three emptiest devices, lowest first.
static void bt_icon(lv_obj_t *parent, char kind, lv_color_t col)
{
    if (kind == 'm' || kind == 'h') {   // no such glyphs in the symbol font: small prebuilt A8 masks
        lv_obj_t *img = lv_image_create(parent);
        lv_image_set_src(img, kind == 'm' ? &bt_icon_mouse : &bt_icon_headset);
        lv_obj_set_style_image_recolor(img, col, 0);
        lv_obj_set_style_image_recolor_opa(img, LV_OPA_COVER, 0);
        return;
    }
    const char *sym = kind == 'k' ? LV_SYMBOL_KEYBOARD : LV_SYMBOL_BLUETOOTH;
    label(parent, &kp_font_14, col, sym);
}

static void bt_idle_fill(lv_obj_t *row, bool on_art)
{
    lv_obj_clean(row);
    bool used[MAX_BT] = {0};
    for (int k = 0; k < 3 && k < s_bt_n; k++) {
        int lo = -1;
        for (int i = 0; i < s_bt_n; i++)
            if (!used[i] && (lo < 0 || s_bt_pct[i] < s_bt_pct[lo])) lo = i;
        used[lo] = true;
        lv_obj_t *it = lv_obj_create(row);
        lv_obj_remove_style_all(it);
        lv_obj_set_size(it, LV_SIZE_CONTENT, 18);
        lv_obj_set_flex_flow(it, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(it, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(it, 3, 0);
        bt_icon(it, s_bt_kind[lo], on_art ? C_ONART_DIM : C_DIM);
        label(it, &kp_font_14, s_bt_pct[lo] <= 30 ? bt_color(s_bt_pct[lo]) : (on_art ? C_ONART : C_TEXT), "");
        lv_label_set_text_fmt(lv_obj_get_child(it, -1), "%d%%", s_bt_pct[lo]);
    }
}

static void idle_refresh(void);

static void bt_set(const cJSON *items)
{
    // The host resends every minute: rebuilding identical widgets only churns the small internal heap.
    char *sig = cJSON_PrintUnformatted(items);
    static char *last;
    if (sig && last && strcmp(sig, last) == 0) { cJSON_free(sig); return; }
    if (last) cJSON_free(last);
    last = sig;
    s_bt_n = 0;
    lv_obj_clean(s_bt_list);
    s_bt_empty = NULL;
    s_bt_focus = -1;
    const cJSON *it;
    cJSON_ArrayForEach(it, items)
    {
        if (s_bt_n >= MAX_BT) break;
        int i = s_bt_n++;
        int p = json_int(it, "p", 0);
        if (p < 0) p = 0;
        if (p > 100) p = 100;
        s_bt_pct[i] = p;
        snprintf(s_bt_name[i], sizeof(s_bt_name[i]), "%s", json_str(it, "n", "?"));
        snprintf(s_bt_short[i], sizeof(s_bt_short[i]), "%s", json_str(it, "s", s_bt_name[i]));
        const char *kd = json_str(it, "k", "bt");
        s_bt_kind[i] = kd[0] == 'k' ? 'k' : kd[0] == 'm' ? 'm' : kd[0] == 'h' ? 'h' : 'b';
        bool chg = cJSON_IsTrue(cJSON_GetObjectItem(it, "chg"));
        lv_color_t col = bt_color(p);

        lv_obj_t *row = lv_obj_create(s_bt_list);
        lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
        lv_obj_set_style_bg_color(row, C_SURF, 0);
        lv_obj_set_style_radius(row, 12, 0);
        lv_obj_set_style_border_width(row, 0, 0);
        lv_obj_set_style_pad_all(row, 8, 0);
        lv_obj_set_style_pad_row(row, 5, 0);
        lv_obj_set_flex_flow(row, LV_FLEX_FLOW_COLUMN);
        lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);

        lv_obj_t *top = lv_obj_create(row);
        lv_obj_remove_style_all(top);
        lv_obj_set_size(top, lv_pct(100), lv_font_get_line_height(&kp_font_14));
        lv_obj_t *name = label(top, &kp_font_14, C_TEXT, s_bt_name[i]);
        lv_obj_set_size(name, 160, lv_font_get_line_height(&kp_font_14));   // one line; "+100%" stays clear on the right
        lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
        lv_obj_align(name, LV_ALIGN_LEFT_MID, 0, 0);
        lv_obj_t *pc = label(top, &kp_font_14, col, "");
        lv_label_set_text_fmt(pc, "%s%d%%", chg ? "+" : "", p);
        lv_obj_align(pc, LV_ALIGN_RIGHT_MID, 0, 0);

        lv_obj_t *bar = lv_bar_create(row);
        lv_obj_set_size(bar, lv_pct(100), 6);
        lv_bar_set_range(bar, 0, 100);
        lv_bar_set_value(bar, p, LV_ANIM_OFF);
        lv_obj_set_style_bg_color(bar, C_TRACK, LV_PART_MAIN);
        lv_obj_set_style_bg_color(bar, col, LV_PART_INDICATOR);
        lv_obj_set_style_radius(bar, 3, LV_PART_MAIN);
        lv_obj_set_style_radius(bar, 3, LV_PART_INDICATOR);
    }
    if (!s_bt_n) s_bt_empty = label(s_bt_list, &kp_font_14, C_DIM, "No devices with a battery");
    if (s_idle_bt) bt_idle_fill(s_idle_bt, s_idle_page == PG_HOME && s_idle_art);
    idle_refresh();
}

// ---------- page: queue (playlist under home) ----------
static void queue_tap_cb(lv_event_t *e)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    char id[16];
    snprintf(id, sizeof(id), "q:%s", s_queue_id[i]);
    haptic_play(HAPTIC_CLICK);
    send_btn("home", id);
}

static void build_queue(lv_obj_t *page)
{
    page_header(page, "Queue", C_AMBER, &s_queue_status);   // amber = volume + music
    lv_label_set_text(s_queue_status, "tap to play");
    s_queue_list = feed_create(page, &s_queue_empty, "Nothing queued");
}

static void queue_set(const cJSON *items)
{
    lv_obj_clean(s_queue_list);
    s_queue_empty = NULL;
    int n = 0, cur = -1;
    const cJSON *it;
    cJSON_ArrayForEach(it, items)
    {
        if (n >= MAX_QUEUE) break;
        snprintf(s_queue_id[n], sizeof(s_queue_id[n]), "%s", json_str(it, "u", ""));
        bool now = json_has(it, "c");   // the playing track; rows before it already played
        if (now) cur = n;
        lv_obj_t *row = lv_button_create(s_queue_list);
        lv_obj_set_size(row, lv_pct(100), 52);
        lv_obj_set_style_bg_color(row, now ? C_SURF2 : C_SURF, 0);
        lv_obj_set_style_bg_color(row, lv_color_lighten(C_SURF, 30), LV_STATE_PRESSED);
        lv_obj_set_style_radius(row, 14, 0);
        lv_obj_set_style_shadow_width(row, 0, 0);
        lv_obj_set_style_pad_hor(row, 12, 0);
        lv_obj_add_event_cb(row, queue_tap_cb, LV_EVENT_CLICKED, (void *)(intptr_t)n);
        lv_obj_t *name = label(row, &kp_font_16, now ? C_AMBER : (cur < 0 ? C_DIM : C_TEXT), json_str(it, "t", "?"));
        if (now) lv_label_set_text_fmt(name, LV_SYMBOL_PLAY " %s", json_str(it, "t", "?"));
        lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
        lv_obj_set_size(name, 230, lv_font_get_line_height(&kp_font_16));
        lv_obj_align(name, LV_ALIGN_TOP_LEFT, 0, -2);
        lv_obj_t *meta = label(row, &kp_font_14, C_DIM, json_str(it, "a", ""));
        lv_label_set_long_mode(meta, LV_LABEL_LONG_DOT);
        lv_obj_set_size(meta, 230, lv_font_get_line_height(&kp_font_14));
        lv_obj_align(meta, LV_ALIGN_BOTTOM_LEFT, 0, 2);
        n++;
    }
    lv_obj_set_flex_align(s_queue_list, n <= 4 ? LV_FLEX_ALIGN_CENTER : LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    if (n == 0) {
        s_queue_empty = label(s_queue_list, &kp_font_14, C_DIM, "Nothing queued");
        s_queue_focus = -1;
    } else {
        if (s_queue_focus >= n) s_queue_focus = n - 1;
        if (s_queue_focus >= 0) focus_mark(lv_obj_get_child(s_queue_list, s_queue_focus), true);
        // Open on the playing track (previous ones sit above, scroll up to see them).
        if (cur >= 0) {
            lv_obj_update_layout(s_queue_list);
            lv_obj_scroll_to_y(s_queue_list, lv_obj_get_y(lv_obj_get_child(s_queue_list, cur)) - 62, LV_ANIM_OFF);   // one played row peeks above
        }
    }
}

// ---------- page: claude ----------
static void claude_empty_style(void);

static void build_claude(lv_obj_t *page)
{
    // Outer ring: plan usage (5-hour window). Inner ring: context used by the selected session.
    s_usage_arc = ring(page, 352, 8, C_CLAUDE, 135, 405);
    s_ctx_arc = ring(page, 330, 5, C_BLUE, 135, 405);
    lv_arc_set_range(s_usage_arc, 0, 1000);   // per-mille: fine steps while gliding
    lv_arc_set_range(s_ctx_arc, 0, 1000);
    // Rings carry the numbers; text only appears when there is nothing to list.
    // Under the list: plan usage with the time left until each window resets (two short lines).
    s_usage_lbl = label(page, &kp_font_14, C_DIM, "");
    lv_obj_set_width(s_usage_lbl, 200);
    lv_label_set_long_mode(s_usage_lbl, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_align(s_usage_lbl, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_usage_lbl, LV_ALIGN_BOTTOM_MID, 0, -34);
    s_claude_status = label(page, &kp_font_14, C_DIM, "waiting for host");
    lv_obj_add_flag(s_claude_status, LV_OBJ_FLAG_HIDDEN);

    s_claude_list = feed_create(page, &s_claude_empty, "No open Claude sessions");
    lv_obj_set_size(s_claude_list, 268, 240);
    lv_obj_align(s_claude_list, LV_ALIGN_CENTER, 0, -12);
    claude_empty_style();
}

// Empty list: big "Claude" title with the reason underneath, centred.
static void claude_empty_style(void)
{
    if (!s_claude_empty) return;
    lv_label_set_text(s_claude_empty, "Claude");
    lv_obj_set_style_text_font(s_claude_empty, &kp_font_28, 0);
    lv_obj_set_style_text_color(s_claude_empty, C_TEXT, 0);
    label(s_claude_list, &kp_font_14, C_DIM, "no open sessions");
    lv_obj_set_flex_align(s_claude_list, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
}

static void usage_text(char *buf, size_t n, const char *sep, bool resets)
{
    int len = snprintf(buf, n, "%s", s_usage_ul);
    if (s_usage_h5 >= 0 && len < (int)n) {
        len += snprintf(buf + len, n - len, "%s5h %d%%", len ? sep : "", s_usage_h5);
        if (resets && s_usage_r5[0] && len < (int)n) len += snprintf(buf + len, n - len, " · %s", s_usage_r5);
    }
    if (s_usage_d7 >= 0 && len < (int)n) {
        len += snprintf(buf + len, n - len, "%s7d %d%%", len ? sep : "", s_usage_d7);
        if (resets && s_usage_r7[0] && len < (int)n) len += snprintf(buf + len, n - len, " · %s", s_usage_r7);
    }
}

static int usage_main(void)   // ring value: 5h window when known, else the weekly one
{
    return s_usage_h5 >= 0 ? s_usage_h5 : s_usage_d7;
}

static void usage_render(void)
{
    int v = usage_main();
    arc_glide(s_usage_arc, v < 0 ? 0 : v * 10);
    // Near the limit the ring turns amber, then red.
    lv_obj_set_style_arc_color(s_usage_arc, v >= 90 ? C_RED : v >= 75 ? C_AMBER : C_CLAUDE, LV_PART_INDICATOR);
    char buf[96];
    usage_text(buf, sizeof(buf), "\n", true);
    lv_label_set_text(s_usage_lbl, buf);
}

// Claude events (approvals, notifications) go to the Inbox feed; the Claude page lists sessions.
static lv_obj_t *claude_add_event(const char *title, const char *body, lv_color_t accent)
{
    return feed_add(s_inbox_list, &s_inbox_empty, title, body, accent);
}

#define MAX_SESSIONS 8
static char s_sess_id[MAX_SESSIONS][16];
static int s_sess_ctx[MAX_SESSIONS];
static int s_sess_u5[MAX_SESSIONS], s_sess_u7[MAX_SESSIONS];
static bool s_sess_has_u[MAX_SESSIONS];   // session carries its own usage (u5/u7/ul), else the account-wide one
static char s_sess_ul[MAX_SESSIONS][28];
static int s_sess_count, s_sess_default;   // default = first working session (no knob focus yet)

static int ctx_value(void)
{
    int i = s_sess_focus >= 0 ? s_sess_focus : s_sess_default;
    return (s_sess_count && i < s_sess_count) ? s_sess_ctx[i] : -1;
}

static void usage_select(void)
{
    int i = s_sess_focus >= 0 ? s_sess_focus : s_sess_default;
    if (s_sess_count && i < s_sess_count && s_sess_has_u[i]) {
        s_usage_h5 = s_sess_u5[i];
        s_usage_d7 = s_sess_u7[i];
        s_usage_r5[0] = s_usage_r7[0] = 0;
        snprintf(s_usage_ul, sizeof(s_usage_ul), "%s", s_sess_ul[i]);
    } else {
        s_usage_h5 = s_glob_h5;
        s_usage_d7 = s_glob_d7;
        snprintf(s_usage_r5, sizeof(s_usage_r5), "%s", s_glob_r5);
        snprintf(s_usage_r7, sizeof(s_usage_r7), "%s", s_glob_r7);
        s_usage_ul[0] = 0;
    }
    usage_render();
}

static void ctx_render(void)
{
    usage_select();
    int v = ctx_value();
    arc_glide(s_ctx_arc, v < 0 ? 0 : v * 10);
    lv_obj_set_style_arc_color(s_ctx_arc, v >= 85 ? C_RED : v >= 65 ? C_AMBER : C_BLUE, LV_PART_INDICATOR);
}

static void session_tap_cb(lv_event_t *e)
{
    int i = (int)(intptr_t)lv_event_get_user_data(e);
    haptic_play(HAPTIC_CLICK);
    send_btn("claude", s_sess_id[i]);
}

static void sessions_set(const cJSON *items)
{
    lv_obj_clean(s_claude_list);
    s_claude_empty = NULL;
    int n = 0, default_i = -1;
    const cJSON *it;
    cJSON_ArrayForEach(it, items)
    {
        if (n >= MAX_SESSIONS) break;
        snprintf(s_sess_id[n], sizeof(s_sess_id[n]), "%s", json_str(it, "id", ""));
        s_sess_ctx[n] = json_has(it, "ctx") ? json_int(it, "ctx", -1) : -1;
        s_sess_u5[n] = json_has(it, "u5") ? json_int(it, "u5", -1) : -1;
        s_sess_u7[n] = json_has(it, "u7") ? json_int(it, "u7", -1) : -1;
        snprintf(s_sess_ul[n], sizeof(s_sess_ul[n]), "%s", json_str(it, "ul", ""));
        s_sess_has_u[n] = json_has(it, "u5") || json_has(it, "u7") || s_sess_ul[n][0];
        const char *state = json_str(it, "state", "idle");
        if (strcmp(state, "working") == 0 && default_i < 0) default_i = n;
        lv_color_t dotc = strcmp(state, "working") == 0 ? C_CLAUDE : strcmp(state, "waiting") == 0 ? C_AMBER : C_DIM;

        lv_obj_t *row = lv_button_create(s_claude_list);
        lv_obj_set_size(row, lv_pct(100), 52);
        lv_obj_set_style_bg_color(row, C_SURF, 0);
        lv_obj_set_style_bg_color(row, lv_color_lighten(C_SURF, 30), LV_STATE_PRESSED);
        lv_obj_set_style_radius(row, 14, 0);
        lv_obj_set_style_shadow_width(row, 0, 0);
        lv_obj_set_style_pad_hor(row, 12, 0);
        lv_obj_add_event_cb(row, session_tap_cb, LV_EVENT_CLICKED, (void *)(intptr_t)n);

        lv_obj_t *dot = lv_obj_create(row);
        lv_obj_remove_style_all(dot);
        lv_obj_set_size(dot, 10, 10);
        lv_obj_set_style_radius(dot, 5, 0);
        lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(dot, dotc, 0);
        lv_obj_align(dot, LV_ALIGN_LEFT_MID, 0, 0);

        lv_obj_t *name = label(row, &kp_font_16, C_TEXT, json_str(it, "name", "?"));
        lv_label_set_long_mode(name, LV_LABEL_LONG_DOT);
        lv_obj_set_size(name, 190, lv_font_get_line_height(&kp_font_16));   // one line, "…" when longer
        lv_obj_align(name, LV_ALIGN_TOP_LEFT, 20, -2);
        char sub[64];
        snprintf(sub, sizeof(sub), "%s  ·  %s  ·  %s", json_str(it, "app", ""), state, json_str(it, "age", ""));
        lv_obj_t *meta = label(row, &kp_font_14, C_DIM, sub);
        lv_label_set_long_mode(meta, LV_LABEL_LONG_DOT);
        lv_obj_set_size(meta, 190, lv_font_get_line_height(&kp_font_14));
        lv_obj_align(meta, LV_ALIGN_BOTTOM_LEFT, 20, 2);
        lv_obj_t *go = label(row, &kp_font_16, C_DIM, LV_SYMBOL_RIGHT);
        lv_obj_align(go, LV_ALIGN_RIGHT_MID, 0, 0);
        n++;
    }
    s_sess_count = n;
    s_sess_default = default_i < 0 ? 0 : default_i;
    // Up to 4 rows fit: keep them centred; more scroll from the top.
    lv_obj_set_flex_align(s_claude_list, n <= 4 ? LV_FLEX_ALIGN_CENTER : LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER,
                          LV_FLEX_ALIGN_CENTER);
    if (n == 0) {
        s_claude_empty = label(s_claude_list, &kp_font_14, C_DIM, "");
        claude_empty_style();
        s_sess_focus = -1;
    } else if (s_sess_focus >= 0) {
        if (s_sess_focus >= n) s_sess_focus = n - 1;
        focus_mark(lv_obj_get_child(s_claude_list, s_sess_focus), true);
    }
    ctx_render();
}


// ---------- toast ----------
#define TOAST_Y 44
static void toast_gone_cb(lv_anim_t *a) { lv_obj_add_flag(s_toast, LV_OBJ_FLAG_HIDDEN); }

static void toast_hide_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    lv_anim_delete(s_toast, NULL);
    anim_run(s_toast, anim_y_cb, lv_obj_get_y_aligned(s_toast), TOAST_Y - 70, 260, lv_anim_path_ease_in, toast_gone_cb);
    anim_run(s_toast, anim_opa_cb, lv_obj_get_style_opa(s_toast, 0), LV_OPA_TRANSP, 220, lv_anim_path_ease_in, NULL);
}

static void build_toast(void)
{
    s_toast = lv_obj_create(lv_layer_top());
    lv_obj_set_size(s_toast, 260, LV_SIZE_CONTENT);
    lv_obj_align(s_toast, LV_ALIGN_TOP_MID, 0, TOAST_Y);
    lv_obj_set_style_bg_color(s_toast, C_SURF, 0);
    lv_obj_set_style_radius(s_toast, 18, 0);
    lv_obj_set_style_border_color(s_toast, C_CLAUDE, 0);
    lv_obj_set_style_border_width(s_toast, 2, 0);
    lv_obj_set_style_pad_all(s_toast, 10, 0);
    lv_obj_set_style_pad_row(s_toast, 2, 0);
    lv_obj_set_flex_flow(s_toast, LV_FLEX_FLOW_COLUMN);
    lv_obj_remove_flag(s_toast, LV_OBJ_FLAG_SCROLLABLE);
    s_toast_title = label(s_toast, &kp_font_14, C_CLAUDE, "");
    lv_label_set_long_mode(s_toast_title, LV_LABEL_LONG_DOT);   // long theme / app names end in "…"
    lv_obj_set_size(s_toast_title, lv_pct(100), lv_font_get_line_height(&kp_font_14));
    s_toast_body = label(s_toast, &kp_font_14, C_TEXT, "");
    lv_label_set_long_mode(s_toast_body, LV_LABEL_LONG_WRAP);
    lv_obj_set_width(s_toast_body, lv_pct(100));
    lv_obj_set_style_max_height(s_toast_body, 40, 0);
    lv_obj_add_flag(s_toast, LV_OBJ_FLAG_HIDDEN);
    s_toast_timer = lv_timer_create(toast_hide_cb, 4500, NULL);
    lv_timer_pause(s_toast_timer);
}

static void toast_show_ms(const char *title, const char *body, lv_color_t accent, uint32_t ms)
{
    lv_timer_set_period(s_toast_timer, ms);
    lv_obj_set_style_border_color(s_toast, accent, 0);
    lv_obj_set_style_text_color(s_toast_title, accent, 0);
    lv_label_set_text(s_toast_title, title);
    lv_label_set_text(s_toast_body, body);
    bool from_hidden = lv_obj_has_flag(s_toast, LV_OBJ_FLAG_HIDDEN);
    lv_anim_delete(s_toast, NULL);
    lv_obj_remove_flag(s_toast, LV_OBJ_FLAG_HIDDEN);
    // Slide down from above the bezel and fade in (or settle back if it was leaving).
    anim_run(s_toast, anim_y_cb, from_hidden ? TOAST_Y - 70 : lv_obj_get_y_aligned(s_toast), TOAST_Y, 320,
             lv_anim_path_overshoot, NULL);
    anim_run(s_toast, anim_opa_cb, from_hidden ? LV_OPA_TRANSP : lv_obj_get_style_opa(s_toast, 0), LV_OPA_COVER, 240,
             NULL, NULL);
    lv_obj_move_foreground(s_toast);
    if (s_ov) lv_obj_move_foreground(s_ov);
    lv_timer_reset(s_toast_timer);
    lv_timer_resume(s_toast_timer);
}

static void toast_show(const char *title, const char *body, lv_color_t accent) { toast_show_ms(title, body, accent, 4500); }

// ---------- approval overlay ----------
static void ov_render_choice(void)
{
    lv_color_t col[3] = {C_RED, C_GREEN, C_SURF2};
    lv_obj_set_style_bg_color(s_ov_btn, ASK_FOCUS ? C_ACCENT : col[s_choice], 0);
    lv_label_set_text(s_ov_btn_lbl, ASK_FOCUS ? "FOCUS" : CHOICE_TEXT[s_choice]);
}

static void ov_gone_cb(lv_anim_t *a)
{
    if (s_ask_count == 0) lv_obj_add_flag(s_ov, LV_OBJ_FLAG_HIDDEN);
    lv_obj_set_style_opa(s_ov, LV_OPA_COVER, 0);
}

static void ov_show_current(void)
{
    if (s_ask_count == 0) {
        lv_timer_pause(s_ov_timer);
        if (lv_obj_has_flag(s_ov, LV_OBJ_FLAG_HIDDEN)) return;
        lv_anim_delete(s_ov, NULL);
        anim_run(s_ov, anim_opa_cb, lv_obj_get_style_opa(s_ov, 0), LV_OPA_TRANSP, 220, lv_anim_path_ease_in, ov_gone_cb);
        return;
    }
    bool from_hidden = lv_obj_has_flag(s_ov, LV_OBJ_FLAG_HIDDEN);
    lv_opa_t opa_now = from_hidden ? LV_OPA_TRANSP : lv_obj_get_style_opa(s_ov, 0);
    lv_anim_delete(s_ov, NULL);
    if (opa_now < LV_OPA_COVER) {
        lv_obj_set_style_opa(s_ov, opa_now, 0);
        anim_run(s_ov, anim_opa_cb, opa_now, LV_OPA_COVER, 260, NULL, NULL);
    }
    ask_t *a = &s_asks[0];
    lv_label_set_text(s_ov_tool, a->tool);
    lv_label_set_text(s_ov_detail, a->detail);
    lv_label_set_text(s_ov_project, a->project);
    lv_label_set_text(s_ov_hdr, a->focus ? "Claude asks you" : "Claude wants to use");
    lv_label_set_text(s_ov_hint, a->focus ? "tap to focus" : LV_SYMBOL_LEFT "  turn to choose, tap  " LV_SYMBOL_RIGHT);
    if (s_ask_count > 1) {
        lv_label_set_text_fmt(s_ov_queue, "+%d waiting", s_ask_count - 1);
        lv_obj_remove_flag(s_ov_queue, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(s_ov_queue, LV_OBJ_FLAG_HIDDEN);
    }
    s_choice = a->focus ? 2 : 0;   // safe default: an accidental tap denies (focus: terminal)
    ov_render_choice();
    lv_arc_set_value(s_ov_arc, 100);
    lv_obj_remove_flag(s_ov, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(s_ov);
    lv_timer_resume(s_ov_timer);
}

static void ask_remove(int idx)
{
    if (idx < 0 || idx >= s_ask_count) return;
    memmove(&s_asks[idx], &s_asks[idx + 1], (s_ask_count - idx - 1) * sizeof(ask_t));
    s_ask_count--;
}

static int ask_find(const char *id)
{
    for (int i = 0; i < s_ask_count; i++)
        if (strcmp(s_asks[i].id, id) == 0) return i;
    return -1;
}

static void ov_answer(void)
{
    if (s_ask_count == 0) return;
    cJSON *o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "t", "answer");
    cJSON_AddStringToObject(o, "id", s_asks[0].id);
    cJSON_AddStringToObject(o, "decision", CHOICE_NAME[s_choice]);
    proto_send(o);
    haptic_play(HAPTIC_CLICK);
    claude_add_event(s_asks[0].focus ? "Focused" : s_choice == 1 ? "Allowed" : s_choice == 0 ? "Denied" : "Sent to terminal",
                     s_asks[0].tool, s_choice == 1 ? C_GREEN : s_choice == 0 ? C_RED : C_DIM);
    ask_remove(0);
    ov_show_current();
}

static void ov_btn_cb(lv_event_t *e) { ov_answer(); }

static void ov_tick_cb(lv_timer_t *t)
{
    if (s_ask_count == 0) return;
    ask_t *a = &s_asks[0];
    int64_t left = a->deadline_us - esp_timer_get_time();
    if (left <= 0) {
        // Host falls back to the terminal prompt on its own timeout; just drop it here.
        claude_add_event("Timed out", a->tool, C_DIM);
        ask_remove(0);
        ov_show_current();
        return;
    }
    lv_arc_set_value(s_ov_arc, (int)(left * 100 / ((int64_t)a->timeout_s * 1000000)));
}

static void build_overlay(void)
{
    s_ov = lv_obj_create(lv_layer_top());
    lv_obj_set_size(s_ov, 360, 360);
    lv_obj_center(s_ov);
    lv_obj_set_style_radius(s_ov, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(s_ov, C_BG, 0);
    lv_obj_set_style_bg_opa(s_ov, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_ov, 0, 0);
    lv_obj_set_style_pad_all(s_ov, 0, 0);
    lv_obj_remove_flag(s_ov, LV_OBJ_FLAG_SCROLLABLE);

    s_ov_arc = ring(s_ov, 344, 6, C_CLAUDE, 270, 630);

    lv_obj_t *hdr = label(s_ov, &kp_font_14, C_CLAUDE, "Claude wants to use");
    s_ov_hdr = hdr;
    lv_obj_align(hdr, LV_ALIGN_TOP_MID, 0, 46);
    s_ov_tool = label(s_ov, &kp_font_28, C_TEXT, "");
    lv_label_set_long_mode(s_ov_tool, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_ov_tool, 250, 34);
    lv_obj_set_style_text_align(s_ov_tool, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_ov_tool, LV_ALIGN_TOP_MID, 0, 68);

    s_ov_detail = label(s_ov, &kp_font_16, C_TEXT, "");
    lv_label_set_long_mode(s_ov_detail, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_ov_detail, 270, 84);
    lv_obj_set_style_text_align(s_ov_detail, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_text_opa(s_ov_detail, LV_OPA_80, 0);
    lv_obj_align(s_ov_detail, LV_ALIGN_TOP_MID, 0, 110);

    s_ov_project = label(s_ov, &kp_font_14, C_DIM, "");
    lv_label_set_long_mode(s_ov_project, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_ov_project, 240, 18);
    lv_obj_set_style_text_align(s_ov_project, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_ov_project, LV_ALIGN_TOP_MID, 0, 198);

    s_ov_btn = lv_button_create(s_ov);
    lv_obj_set_size(s_ov_btn, 168, 58);
    lv_obj_set_style_radius(s_ov_btn, 29, 0);
    lv_obj_set_style_shadow_width(s_ov_btn, 0, 0);
    lv_obj_align(s_ov_btn, LV_ALIGN_BOTTOM_MID, 0, -78);
    lv_obj_add_event_cb(s_ov_btn, ov_btn_cb, LV_EVENT_CLICKED, NULL);
    s_ov_btn_lbl = label(s_ov_btn, &kp_font_20, C_TEXT, "");
    lv_obj_center(s_ov_btn_lbl);

    lv_obj_t *hint = label(s_ov, &kp_font_14, C_DIM, LV_SYMBOL_LEFT "  turn to choose, tap  " LV_SYMBOL_RIGHT);
    s_ov_hint = hint;
    lv_obj_align(hint, LV_ALIGN_BOTTOM_MID, 0, -52);

    s_ov_queue = label(s_ov, &kp_font_14, C_AMBER, "");
    lv_obj_align(s_ov_queue, LV_ALIGN_BOTTOM_MID, 0, -30);

    lv_obj_add_flag(s_ov, LV_OBJ_FLAG_HIDDEN);
    s_ov_timer = lv_timer_create(ov_tick_cb, 200, NULL);
    lv_timer_pause(s_ov_timer);
}

// ---------- idle screen ----------
static lv_obj_t *idle_label(const lv_font_t *f, lv_color_t c, lv_align_t al, int y)
{
    lv_obj_t *l = label(s_idle, f, c, "");
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(l, al, 0, y);
    return l;
}

static void idle_refresh(void)
{
    if (!s_idle_on) return;
    lv_label_set_text(s_idle_clock, s_time_str);
    switch (s_idle_page) {
    case PG_HOME:
        lv_label_set_text(s_idle_big, *s_track ? s_track : "");
        lv_label_set_text(s_idle_sub, s_artist_str);
        break;
    case PG_SYSTEM:
        if (s_fps > 0) lv_label_set_text_fmt(s_idle_big, "%d FPS", s_fps);
        else lv_label_set_text_fmt(s_idle_big, "CPU %d%%", s_cpu);
        lv_label_set_text(s_idle_sub, "");
        if (s_idle_cat) {
            if (s_fps > 0) lv_obj_add_flag(s_idle_cat, LV_OBJ_FLAG_HIDDEN);
            else lv_obj_remove_flag(s_idle_cat, LV_OBJ_FLAG_HIDDEN);
        }
        break;
    case PG_BT:
        if (s_bt_n) {
            int lo = 0;
            for (int i = 1; i < s_bt_n; i++) if (s_bt_pct[i] < s_bt_pct[lo]) lo = i;
            lv_label_set_text_fmt(s_idle_big, "%s %d%%", s_bt_short[lo], s_bt_pct[lo]);
            lv_obj_set_style_text_color(s_idle_big, bt_color(s_bt_pct[lo]), 0);
            lv_label_set_text_fmt(s_idle_sub, "%d device%s", s_bt_n, s_bt_n == 1 ? "" : "s");
        } else {
            lv_label_set_text(s_idle_big, "No devices");
            lv_label_set_text(s_idle_sub, "");
        }
        break;
    case PG_INBOX:
        if (s_unread) lv_label_set_text_fmt(s_idle_big, "%d new", s_unread);
        else lv_label_set_text(s_idle_big, "No new messages");
        break;
    case PG_CLAUDE:
        {
            char ub[64];
            usage_text(ub, sizeof(ub), "  ·  ", false);
            lv_label_set_text(s_idle_big, ub[0] ? ub : "Claude");
        }
        lv_label_set_text(s_idle_sub, s_claude_status_str);
        if (s_idle_usage_arc) {
            arc_glide(s_idle_usage_arc, usage_main() < 0 ? 0 : usage_main() * 10);
            lv_obj_set_style_arc_color(s_idle_usage_arc, lv_obj_get_style_arc_color(s_usage_arc, LV_PART_INDICATOR),
                                       LV_PART_INDICATOR);
            arc_glide(s_idle_ctx_arc, ctx_value() < 0 ? 0 : ctx_value() * 10);
            lv_obj_set_style_arc_color(s_idle_ctx_arc, lv_obj_get_style_arc_color(s_ctx_arc, LV_PART_INDICATOR),
                                       LV_PART_INDICATOR);
        }
        break;
    default:
        lv_label_set_text(s_idle_big, s_date_str);
        break;
    }
}

static void idle_tap_cb(lv_event_t *e);
static bool idle_relight(void);

// Light themes sleep on their dark twin (Catppuccin Latte -> Catppuccin), or with background and text
// swapped when there is none: a white screen glowing at night is the opposite of sleeping.
static palette_t pal_sleep_twin(void)
{
    if (!pal_light(&s_pal)) return s_pal;
    const char *id = s_th.manual ? s_th.id : s_th.auto_name;
    if (strcmp(id, "catppuccin-latte") == 0 && builtin_find("catppuccin") >= 0) {
        palette_t p = BUILTIN_THEMES[builtin_find("catppuccin")].pal;
        pal_normalize(&p);
        return p;
    }
    palette_t p = s_pal;
    // Text colour darkened ~55 % (Rose Pine's #575279 alone left accents at ~2.1:1); surfaces and ring
    // tracks follow the new dark background instead of staying near-white.
    lv_color_t bg = lv_color_mix(lv_color_black(), lv_color_hex(s_pal.text), 140), fg = lv_color_hex(s_pal.bg);
    p.bg = color_u32(bg);
    p.text = s_pal.bg;
    p.dim = color_u32(lv_color_mix(lv_color_hex(s_pal.bg), lv_color_hex(s_pal.text), 150));
    p.surf = color_u32(lv_color_mix(fg, bg, 30));
    p.track = color_u32(lv_color_mix(fg, bg, 40));
    p.surf2 = color_u32(lv_color_mix(fg, bg, 55));
    pal_normalize(&p);
    return p;
}

static void idle_build_face(void);

static void idle_show(void)
{
    if (s_idle_on || s_ask_count || s_game_on) return;
    if (theme_session()) {   // walked away mid-choice: the theme in use stays
        theme_cancel(false);
        go_page(PG_HOME, false);
    }
    bool fading_out = !lv_obj_has_flag(s_idle, LV_OBJ_FLAG_HIDDEN);   // previous wake still fading
    s_idle_on = true;
    s_idle_page = s_page;
    lv_anim_delete(s_idle, NULL);
    lv_obj_add_flag(s_idle, LV_OBJ_FLAG_CLICKABLE);
    idle_build_face();
    lv_obj_set_style_opa(s_idle, LV_OPA_TRANSP, 0);
    lv_obj_remove_flag(s_idle, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(s_idle);
    if (s_toast) lv_obj_move_foreground(s_toast);
    idle_refresh();
    // Slow cross-fade into the idle face while the backlight eases down.
    anim_run(s_idle, anim_opa_cb, LV_OPA_TRANSP, LV_OPA_COVER, 700, lv_anim_path_ease_in_out, NULL);
    if (!fading_out) s_idle_saved_bright = display_get_brightness();
    s_idle_since = lv_tick_get();
    s_backlight_off = false;
    bright_ramp(idle_dim_level(), 1200);
}

// Theme changed while asleep: the face is built again in the new colours.
static void idle_face_rebuild(void)
{
    idle_build_face();
    idle_refresh();
}

static void idle_build_face(void)
{
    palette_t saved = s_pal;
    s_pal = pal_sleep_twin();
    lv_obj_clean(s_idle);
    s_idle_cat = NULL;
    s_idle_bt = NULL;
    s_idle_usage_arc = s_idle_ctx_arc = NULL;
    s_idle_media_icon = NULL;
    s_idle_art = s_idle_art_top = NULL;
    lv_obj_set_style_bg_color(s_idle, C_BG, 0);

    if (s_idle_page == PG_HOME && !lv_obj_has_flag(s_art_img, LV_OBJ_FLAG_HIDDEN)) {
        // Album art fills the round screen; text sits in the lower half.
        // Always the newest cover (front buffer): the back buffer is where the next one is written.
        for (int i = 0; i < 2; i++) {
            lv_obj_t *img = lv_image_create(s_idle);
            lv_image_set_src(img, &s_art_dsc[s_art_front]);
            lv_obj_center(img);
            lv_obj_remove_flag(img, LV_OBJ_FLAG_CLICKABLE);
            if (i == 0) s_idle_art = img;
            else { s_idle_art_top = img; lv_obj_add_flag(img, LV_OBJ_FLAG_HIDDEN); }
        }
    }

    bool home = s_idle_page == PG_HOME;
    bool on_art = home && !lv_obj_has_flag(s_art_img, LV_OBJ_FLAG_HIDDEN);
    s_idle_clock = idle_label(&lv_font_montserrat_48, C_TEXT, LV_ALIGN_CENTER, home ? 40 : -40);
    s_idle_big = idle_label(&kp_font_20, s_idle_page == PG_CLAUDE ? C_CLAUDE : C_TEXT, LV_ALIGN_CENTER, home ? 92 : 20);
    lv_label_set_long_mode(s_idle_big, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_idle_big, 260, lv_font_get_line_height(&kp_font_20));   // one line, "…" if longer
    s_idle_sub = idle_label(&kp_font_16, C_DIM, LV_ALIGN_CENTER, home ? 118 : 50);
    lv_label_set_long_mode(s_idle_sub, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_idle_sub, 220, lv_font_get_line_height(&kp_font_16));

    if (home) {
        s_idle_media_icon = label(s_idle, &lv_font_montserrat_48, on_art ? C_ONART : C_TEXT, "");
        lv_obj_align(s_idle_media_icon, LV_ALIGN_CENTER, 0, -70);
        lv_obj_set_style_opa(s_idle_media_icon, LV_OPA_TRANSP, 0);
    }
    if (on_art) {
        lv_obj_set_style_text_color(s_idle_clock, C_ONART, 0);
        lv_obj_set_style_text_color(s_idle_big, C_ONART, 0);
        lv_obj_set_style_text_color(s_idle_sub, C_ONART_DIM, 0);
    }

    if (s_idle_page != PG_BT) {   // the battery face already shows them big
        s_idle_bt = lv_obj_create(s_idle);
        lv_obj_remove_style_all(s_idle_bt);
        lv_obj_set_size(s_idle_bt, 210, 20);
        lv_obj_set_flex_flow(s_idle_bt, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_align(s_idle_bt, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
        lv_obj_set_style_pad_column(s_idle_bt, 10, 0);
        lv_obj_remove_flag(s_idle_bt, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_align(s_idle_bt, LV_ALIGN_CENTER, 0, -120);
    }

    if (s_idle_page == PG_SYSTEM) {
        // Big running cat above the clock.
        s_idle_cat = lv_image_create(s_idle);
        lv_image_set_src(s_idle_cat, &cat_frames[s_cat_frame]);
        lv_image_set_scale(s_idle_cat, 384);   // 1.5x
        lv_image_set_antialias(s_idle_cat, true);
        lv_obj_set_style_image_recolor(s_idle_cat, C_TEXT, 0);
        lv_obj_set_style_image_recolor_opa(s_idle_cat, LV_OPA_COVER, 0);
        lv_obj_align(s_idle_cat, LV_ALIGN_CENTER, 0, -110 + 46);
        lv_obj_align(s_idle_clock, LV_ALIGN_CENTER, 0, 40);
        lv_obj_align(s_idle_big, LV_ALIGN_CENTER, 0, 92);
        lv_obj_set_style_text_color(s_idle_big, C_CLAUDE, 0);
        lv_obj_set_style_text_font(s_idle_clock, &kp_font_28, 0);
    } else if (s_idle_page == PG_INBOX) {
        lv_obj_set_style_text_color(s_idle_big, s_unread ? C_MAIL : C_DIM, 0);
        lv_label_set_text(s_idle_sub, s_date_str);
    } else if (s_idle_page == PG_CLAUDE) {
        // Same two rings as the page: plan usage outside, selected session's context inside.
        s_idle_usage_arc = ring(s_idle, 352, 8, C_CLAUDE, 135, 405);
        s_idle_ctx_arc = ring(s_idle, 330, 5, C_BLUE, 135, 405);
        lv_arc_set_range(s_idle_usage_arc, 0, 1000);
        lv_arc_set_range(s_idle_ctx_arc, 0, 1000);
        lv_obj_set_style_text_color(s_idle_big, C_TEXT, 0);
    }

    if (s_idle_bt) bt_idle_fill(s_idle_bt, on_art);
    s_pal = saved;
}

static void idle_gone_cb(lv_anim_t *a)
{
    if (s_idle_on) return;   // slept again before the fade finished
    lv_obj_add_flag(s_idle, LV_OBJ_FLAG_HIDDEN);
    lv_obj_clean(s_idle);
    s_idle_cat = NULL;
    s_idle_bt = NULL;
    s_idle_usage_arc = s_idle_ctx_arc = NULL;
    s_idle_media_icon = NULL;
    s_idle_art = s_idle_art_top = NULL;
    lv_obj_set_style_opa(s_idle, LV_OPA_COVER, 0);
}

static void idle_wake(void)
{
    lv_display_trigger_activity(NULL);
    if (!s_idle_on) return;
    s_idle_on = false;
    s_backlight_off = false;
    lv_obj_remove_flag(s_idle, LV_OBJ_FLAG_CLICKABLE);   // touches go to the page while it fades
    lv_anim_delete(s_idle, NULL);
    anim_run(s_idle, anim_opa_cb, lv_obj_get_style_opa(s_idle, 0), LV_OPA_TRANSP, 280, lv_anim_path_ease_out,
             idle_gone_cb);
    bright_ramp(s_idle_saved_bright, 350);
}

// Media idle face: tap = play/pause, double tap = wake, swipe left = next, swipe right = previous
// (turning the knob also wakes). Every other idle face wakes on the first touch.
#define DOUBLE_TAP_MS 300
static lv_timer_t *s_tap_timer;
static bool idle_is_media(void) { return s_idle_on && s_idle_page == PG_HOME; }

static void idle_media_action(const char *id, const char *sym)
{
    send_btn("home", id);
    haptic_play(HAPTIC_CLICK);
    if (!s_idle_media_icon) return;
    lv_label_set_text(s_idle_media_icon, sym);
    lv_anim_delete(s_idle_media_icon, NULL);
    anim_run(s_idle_media_icon, anim_opa_cb, LV_OPA_COVER, LV_OPA_TRANSP, 700, lv_anim_path_ease_in, NULL);
}

static void single_tap_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    if (idle_is_media()) idle_media_action("playpause", LV_SYMBOL_PLAY);
}

static void idle_tap_cb(lv_event_t *e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_PRESSED && idle_relight()) {   // dark screen: the first touch only lights it
        lv_indev_wait_release(lv_indev_active());
        return;
    }
    if (!idle_is_media()) {
        if (code == LV_EVENT_PRESSED) idle_wake();
        return;
    }
    if (code == LV_EVENT_CLICKED) {
        if (lv_timer_get_paused(s_tap_timer)) {   // first tap: wait to see if a second one follows
            lv_timer_reset(s_tap_timer);
            lv_timer_resume(s_tap_timer);
        } else {                                  // second tap in time: wake, no play/pause
            lv_timer_pause(s_tap_timer);
            idle_wake();
        }
    } else if (code == LV_EVENT_GESTURE) {
        lv_dir_t dir = lv_indev_get_gesture_dir(lv_indev_active());
        if (dir == LV_DIR_LEFT) idle_media_action("next", LV_SYMBOL_NEXT);
        else if (dir == LV_DIR_RIGHT) idle_media_action("prev", LV_SYMBOL_PREV);
        lv_indev_wait_release(lv_indev_active());   // no click after a swipe
    }
}

// Square path around the centre: one step per minute, never a jump.
static void idle_orbit(void)
{
    static const int8_t path[8][2] = {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
    s_orbit_step = (s_orbit_step + 1) % 8;
    int dx = path[s_orbit_step][0] * ORBIT_PX, dy = path[s_orbit_step][1] * ORBIT_PX;
    for (uint32_t i = 0; i < lv_obj_get_child_count(s_idle); i++) {
        lv_obj_t *c = lv_obj_get_child(s_idle, i);
        lv_obj_set_style_translate_x(c, dx, 0);
        lv_obj_set_style_translate_y(c, dy, 0);
    }
}

// Backlight off -> back to the dim idle level (touch, new message); the off timer starts again.
static bool idle_relight(void)
{
    s_idle_since = lv_tick_get();
    if (!s_backlight_off) return false;
    s_backlight_off = false;
    bright_ramp(idle_dim_level(), 600);
    return true;
}

static void idle_timer_cb(lv_timer_t *t)
{
    static uint32_t last_orbit;
    if (s_idle_on) {
        idle_refresh();
        uint32_t now = lv_tick_get();
        if (now - last_orbit >= ORBIT_STEP_MS) {
            last_orbit = now;
            idle_orbit();
        }
        if (s_off_ms && !s_backlight_off && now - s_idle_since > s_off_ms) {
            s_backlight_off = true;
            bright_ramp(0, 2000);
        }
        return;
    }
    if (s_idle_ms && lv_display_get_inactive_time(NULL) > s_idle_ms) idle_show();
}

static void build_idle(void)
{
    // Created first on the top layer so the toast and the approval overlay stay above it.
    s_idle = lv_obj_create(lv_layer_top());
    lv_obj_set_size(s_idle, 360, 360);
    lv_obj_center(s_idle);
    lv_obj_set_style_radius(s_idle, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(s_idle, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(s_idle, 0, 0);
    lv_obj_set_style_pad_all(s_idle, 0, 0);
    lv_obj_remove_flag(s_idle, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(s_idle, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_idle, LV_OBJ_FLAG_USER_1);   // own colours (dark twin on light themes); rebuilt on a theme change
    lv_obj_add_event_cb(s_idle, idle_tap_cb, LV_EVENT_PRESSED, NULL);   // waking tap (non-media faces)
    lv_obj_add_event_cb(s_idle, idle_tap_cb, LV_EVENT_CLICKED, NULL);   // media face: play/pause
    lv_obj_add_event_cb(s_idle, idle_tap_cb, LV_EVENT_GESTURE, NULL);   // media face: next / previous
    lv_obj_remove_flag(s_idle, LV_OBJ_FLAG_GESTURE_BUBBLE);   // children bubble swipes up by default; keep them here
    lv_timer_create(idle_timer_cb, 1000, NULL);
    s_tap_timer = lv_timer_create(single_tap_cb, DOUBLE_TAP_MS, NULL);
    lv_timer_pause(s_tap_timer);
}

// ---------- double tap anywhere = sleep ----------
// Counts only taps on empty space (pages, lists, background): taps on buttons and rows keep their
// own meaning, and swipes / scrolls never arrive here as clicks.
static bool on_control(lv_obj_t *o)
{
    for (; o; o = lv_obj_get_parent(o))
        if (lv_obj_check_type(o, &lv_button_class) || lv_obj_check_type(o, &lv_arc_class)) return true;
    return false;
}

static void sleep_tap_cb(lv_event_t *e)
{
    static uint32_t last_ms;
    static lv_point_t last_pt;
    lv_obj_t *target = lv_event_get_param(e);
    if (s_idle_on || s_ask_count || s_game_on || theme_session() || !target || on_control(target) || lv_obj_get_screen(target) != lv_screen_active()) {
        last_ms = 0;
        return;
    }
    lv_point_t pt;
    lv_indev_get_point(lv_event_get_target(e), &pt);
    uint32_t now = lv_tick_get();
    if (last_ms && now - last_ms < DOUBLE_TAP_MS && LV_ABS(pt.x - last_pt.x) < 40 && LV_ABS(pt.y - last_pt.y) < 40) {
        last_ms = 0;
        haptic_play(HAPTIC_TICK);
        idle_show();
        return;
    }
    last_ms = now;
    last_pt = pt;
}

static void sleep_gesture_init(void)
{
    for (lv_indev_t *in = lv_indev_get_next(NULL); in; in = lv_indev_get_next(in))
        if (lv_indev_get_type(in) == LV_INDEV_TYPE_POINTER) lv_indev_add_event_cb(in, sleep_tap_cb, LV_EVENT_CLICKED, NULL);
}

// ---------- theme swap: recolour every widget in place ----------
// Each palette role has a unique colour (pal_normalize), so a widget's role is found from the colour
// it carries. Local style colours on the screen and the top layer move from the old palette to the
// new one; objects flagged USER_1 (theme swatches, the sleeping face) keep theirs.
static const lv_style_prop_t SWAP_PROPS[] = {LV_STYLE_BG_COLOR, LV_STYLE_TEXT_COLOR, LV_STYLE_BORDER_COLOR,
                                             LV_STYLE_OUTLINE_COLOR, LV_STYLE_ARC_COLOR, LV_STYLE_IMAGE_RECOLOR,
                                             LV_STYLE_LINE_COLOR, LV_STYLE_SHADOW_COLOR};
static const lv_style_selector_t SWAP_SELS[] = {0, LV_PART_INDICATOR, LV_STATE_PRESSED, LV_PART_KNOB};
#define SWAP_N (PAL_N * 3)   // exact colours, then the 30 % and 40 % lighter pressed shades
static uint32_t s_swap_from[SWAP_N], s_swap_to[SWAP_N];

static void swap_obj(lv_obj_t *o)
{
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_USER_1)) return;
    for (size_t p = 0; p < sizeof(SWAP_PROPS) / sizeof(SWAP_PROPS[0]); p++) {
        for (size_t k = 0; k < sizeof(SWAP_SELS) / sizeof(SWAP_SELS[0]); k++) {
            lv_style_value_t v;
            if (lv_obj_get_local_style_prop(o, SWAP_PROPS[p], &v, SWAP_SELS[k]) != LV_STYLE_RES_FOUND) continue;
            uint32_t c = color_u32(v.color);
            for (size_t i = 0; i < SWAP_N; i++) {
                if (s_swap_from[i] != c) continue;
                if (s_swap_to[i] != c) {
                    v.color = lv_color_hex(s_swap_to[i]);
                    lv_obj_set_local_style_prop(o, SWAP_PROPS[p], v, SWAP_SELS[k]);
                }
                break;
            }
        }
    }
    uint32_t n = lv_obj_get_child_count(o);
    for (uint32_t i = 0; i < n; i++) swap_obj(lv_obj_get_child(o, i));
}

static void theme_after_swap(void);
static void idle_face_rebuild(void);

static void theme_recolor(const palette_t *to)
{
    if (memcmp(to, &s_pal, sizeof(*to)) == 0) return;
    for (size_t i = 0; i < PAL_N; i++) {
        lv_color_t f = lv_color_hex(*pal_slot(&s_pal, i)), t = lv_color_hex(*pal_slot((palette_t *)to, i));
        s_swap_from[i] = color_u32(f);
        s_swap_to[i] = color_u32(t);
        s_swap_from[PAL_N + i] = color_u32(lv_color_lighten(f, 30));
        s_swap_to[PAL_N + i] = color_u32(lv_color_lighten(t, 30));
        s_swap_from[2 * PAL_N + i] = color_u32(lv_color_lighten(f, 40));
        s_swap_to[2 * PAL_N + i] = color_u32(lv_color_lighten(t, 40));
    }
    swap_obj(lv_screen_active());
    swap_obj(lv_layer_top());
    s_pal = *to;
    theme_after_swap();
}

// A real theme change dips the screen to black for 0.4 s and swaps colours in the dark.
static lv_obj_t *s_fade;
static palette_t s_fade_to;
static void fade_done_cb(lv_anim_t *a) { lv_obj_add_flag(s_fade, LV_OBJ_FLAG_HIDDEN); }
static void fade_mid_cb(lv_anim_t *a)
{
    theme_recolor(&s_fade_to);
    anim_run(s_fade, anim_opa_cb, LV_OPA_COVER, LV_OPA_TRANSP, 200, lv_anim_path_ease_out, fade_done_cb);
}

static void theme_swap(const palette_t *to, bool fade)
{
    if (!fade || !s_fade) {
        theme_recolor(to);
        return;
    }
    s_fade_to = *to;
    lv_opa_t from = lv_obj_has_flag(s_fade, LV_OBJ_FLAG_HIDDEN) ? LV_OPA_TRANSP : lv_obj_get_style_opa(s_fade, 0);
    lv_anim_delete(s_fade, NULL);
    lv_obj_set_style_opa(s_fade, from, 0);
    lv_obj_remove_flag(s_fade, LV_OBJ_FLAG_HIDDEN);
    anim_run(s_fade, anim_opa_cb, from, LV_OPA_COVER, 200, lv_anim_path_ease_in, fade_mid_cb);
}

// ---------- theme names ----------
// "gruvbox" -> "Gruvbox", "tokyo-night" -> "Tokyo Night", stock themes by their table name.
static void theme_display(const char *id, char *buf, size_t n)
{
    int b = builtin_find(id);
    if (b >= 0) { snprintf(buf, n, "%s", BUILTIN_THEMES[b].name); return; }
    if (!*id || strcmp(id, "default") == 0 || strcmp(id, "knobpilot") == 0) { snprintf(buf, n, "KnobPilot"); return; }
    size_t i = 0;
    bool up = true;
    for (; id[i] && i + 1 < n; i++) {
        char c = id[i] == '-' || id[i] == '_' ? ' ' : id[i];
        buf[i] = up && c >= 'a' && c <= 'z' ? c - 32 : c;
        up = c == ' ';
    }
    buf[i] = 0;
}

static const char *entry_name(int e, char *buf, size_t n)
{
    if (e == 0) snprintf(buf, n, "Auto");
    else snprintf(buf, n, "%s", BUILTIN_THEMES[e - 1].name);
    return buf;
}

// "Auto · Omarchy: Gruvbox", "Auto · macOS: Dark", "Auto · KnobPilot", "Auto · host offline, last: Gruvbox"
static void auto_desc(char *buf, size_t n)
{
    char name[40];
    theme_display(s_th.auto_name, name, sizeof(name));
    if (!proto_host_alive()) {
        if (s_th.has_auto) snprintf(buf, n, "Auto · host offline, last: %s", name);
        else snprintf(buf, n, "Auto · host offline");
    } else if (strcmp(s_th.auto_src, "macOS") == 0) {
        snprintf(buf, n, "Auto · macOS: %s", s_th.has_auto && pal_light(&s_th.auto_pal) ? "Light" : "Dark");
    } else if (s_th.auto_src[0]) {
        snprintf(buf, n, "Auto · %s: %s", s_th.auto_src, name);
    } else {
        snprintf(buf, n, "Auto · %s", name);
    }
}

static void current_desc(char *buf, size_t n)
{
    if (s_th.manual) {
        char name[40];
        theme_display(s_th.id, name, sizeof(name));
        snprintf(buf, n, "Manual · %s", name);
    } else {
        auto_desc(buf, n);
    }
}

static void theme_send_mode(void)
{
    proto_sendf("theme_mode", "\"auto\":%s,\"id\":\"%s\"", s_th.manual ? "false" : "true", s_th.manual ? s_th.id : "");
}

// ---------- page: theme ----------
#define THEME_ENTRIES (BUILTIN_THEME_COUNT + 1)
static lv_obj_t *s_th_box, *s_th_name, *s_th_count, *s_th_sub, *s_th_hint, *s_th_mini, *s_th_apply;
static int s_th_focus;
static bool s_pv_open;
static lv_obj_t *s_pv, *s_pv_chip, *s_pv_btns, *s_pv_pill[2];
static int s_pv_target;   // 0 Home, 1 Game

// Four-colour disc: "Auto" on the Theme page and the first page dot.
static void quad_disc(lv_obj_t *d, int size)
{
    static const uint32_t q[4] = {0xF2B35A, 0x6AA8FF, 0x3FCF7F, 0xF0545C};
    for (int i = 0; i < 4; i++) {
        lv_obj_t *c = lv_obj_create(d);
        lv_obj_remove_style_all(c);
        lv_obj_set_size(c, (size + 1) / 2, (size + 1) / 2);
        lv_obj_set_style_bg_opa(c, LV_OPA_COVER, 0);
        lv_obj_set_style_bg_color(c, lv_color_hex(q[i]), 0);
        lv_obj_align(c, i == 0 ? LV_ALIGN_TOP_LEFT : i == 1 ? LV_ALIGN_TOP_RIGHT : i == 2 ? LV_ALIGN_BOTTOM_RIGHT
                                                                                 : LV_ALIGN_BOTTOM_LEFT, 0, 0);
        lv_obj_remove_flag(c, LV_OBJ_FLAG_CLICKABLE);
    }
}

static lv_obj_t *disc(lv_obj_t *parent, int size)
{
    lv_obj_t *d = lv_obj_create(parent);
    lv_obj_remove_style_all(d);
    lv_obj_set_size(d, size, size);
    lv_obj_set_style_radius(d, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_opa(d, LV_OPA_COVER, 0);
    lv_obj_set_style_clip_corner(d, true, 0);
    lv_obj_remove_flag(d, LV_OBJ_FLAG_SCROLLABLE);
    return d;
}

static void theme_preview_entry(int e);
static void swatch_tap_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_TICK);
    theme_preview_entry((int)(intptr_t)lv_event_get_user_data(e));
}

// Swatch of entry e: theme background with its accent inside (Auto: four-colour disc).
static lv_obj_t *swatch(lv_obj_t *parent, int e, int size)
{
    lv_obj_t *d = disc(parent, size);
    if (e == 0) {
        quad_disc(d, size);
    } else {
        const palette_t *p = &BUILTIN_THEMES[e - 1].pal;
        lv_obj_set_style_bg_color(d, lv_color_hex(p->bg), 0);
        lv_obj_set_style_border_color(d, lv_color_hex(p->surf2), 0);
        lv_obj_set_style_border_width(d, 2, 0);
        lv_obj_t *in = disc(d, size / 2);
        lv_obj_set_style_bg_color(in, lv_color_hex(p->accent), 0);
        lv_obj_center(in);
        lv_obj_remove_flag(in, LV_OBJ_FLAG_CLICKABLE);
    }
    return d;
}

static void theme_swatches(void)
{
    lv_obj_clean(s_th_box);
    int active = theme_active_entry();
    for (int k = -2; k <= 2; k++) {   // a third neighbour would sit on the name row
        int e = s_th_focus + k;
        if (e < 0 || e >= THEME_ENTRIES) continue;
        int size = k == 0 ? 40 : 24;
        int r = k == 0 ? 140 : 150;   // focus: 140 + 20 + 6 outline = 166, 14 px inside the bezel
        int16_t ang = (int16_t)(270 + k * 20);
        int x = (int)(lv_trigo_cos(ang) * r / LV_TRIGO_SIN_MAX);
        int y = (int)(lv_trigo_sin(ang) * r / LV_TRIGO_SIN_MAX);
        lv_obj_t *d = swatch(s_th_box, e, size);
        lv_obj_align(d, LV_ALIGN_CENTER, x, y + 180 - 65);   // box is 130 high, its centre 65 px from the top
        lv_obj_add_flag(d, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_ext_click_area(d, 8);
        lv_obj_add_event_cb(d, swatch_tap_cb, LV_EVENT_CLICKED, (void *)(intptr_t)e);
        if (k == 0) {
            lv_obj_set_style_outline_color(d, C_TEXT, 0);
            lv_obj_set_style_outline_width(d, 3, 0);
            lv_obj_set_style_outline_pad(d, 3, 0);
        }
        if (e == active) {   // check badge on the theme in use
            lv_obj_t *b = disc(s_th_box, 16);
            lv_obj_set_style_bg_color(b, lv_color_hex(0x3FCF7F), 0);
            lv_obj_t *ok = label(b, &kp_font_14, lv_color_hex(0x0B0B0E), LV_SYMBOL_OK);
            lv_obj_set_style_transform_scale(ok, 180, 0);
            lv_obj_center(ok);
            lv_obj_align_to(b, d, LV_ALIGN_BOTTOM_RIGHT, 6, 4);
            lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE);
        }
    }
}

static void theme_page_refresh(void)
{
    if (!s_th_name) return;
    theme_swatches();
    char name[40], buf[96];
    entry_name(s_th_focus, name, sizeof(name));
    lv_label_set_text(s_th_name, name);
    lv_label_set_text_fmt(s_th_count, "%d/%d", s_th_focus + 1, THEME_ENTRIES);
    // Name and counter sit side by side, centred together; long names end in "…".
    lv_point_t sz, csz;
    lv_text_get_size(&sz, name, &kp_font_20, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    lv_text_get_size(&csz, lv_label_get_text(s_th_count), &kp_font_14, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    int w = sz.x > 180 ? 180 : sz.x;
    lv_obj_set_width(s_th_name, w);
    int left = (360 - (w + 6 + csz.x)) / 2;
    lv_obj_set_pos(s_th_name, left, 86);
    lv_obj_set_pos(s_th_count, left + w + 6, 90);
    if (s_th_focus == 0) {
        auto_desc(buf, sizeof(buf));
    } else {
        char cur[80];
        current_desc(cur, sizeof(cur));
        snprintf(buf, sizeof(buf), "Now: %s", cur);
    }
    lv_label_set_text(s_th_sub, buf);
    bool light = pal_light(&s_pal);
    if (light) lv_obj_remove_flag(s_th_hint, LV_OBJ_FLAG_HIDDEN);
    else lv_obj_add_flag(s_th_hint, LV_OBJ_FLAG_HIDDEN);
    if (s_pv_chip) lv_label_set_text_fmt(s_pv_chip, "Preview · %s", name);
}

static void theme_preview_entry(int e)
{
    if (e < 0) e = 0;
    if (e >= THEME_ENTRIES) e = THEME_ENTRIES - 1;
    s_th_focus = e;
    palette_t p = theme_entry_pal(e);
    theme_swap(&p, false);
    theme_page_refresh();
}

static void theme_focus_step(int steps) { theme_preview_entry(s_th_focus + steps); }

static bool theme_session(void) { return s_page == PG_THEME || s_pv_open; }

static void pv_close(void);

// Leaves the candidate: back to the theme in use. `toast`: say so (left the page without Apply).
static void theme_cancel(bool toast)
{
    if (s_pv_open) pv_close();
    palette_t cur = theme_entry_pal(theme_active_entry());
    if (memcmp(&cur, &s_pal, sizeof(cur)) != 0) {
        theme_swap(&cur, true);
        if (toast) toast_show_ms("Not applied", "Theme unchanged", C_DIM, 1500);
    }
    s_th_focus = theme_active_entry();
}

static void theme_apply(void)
{
    int e = s_th_focus;
    s_th.manual = e > 0;
    if (e > 0) snprintf(s_th.id, sizeof(s_th.id), "%s", BUILTIN_THEMES[e - 1].id);
    theme_store_save();
    theme_send_mode();
    if (s_pv_open) pv_close();
    palette_t p = theme_entry_pal(e);
    theme_swap(&p, true);   // already showing: just the 0.4 s dip that says "done"
    char name[40], body[80];
    current_desc(body, sizeof(body));
    if (pal_light(&p)) strncat(body, " · sleep face dark", sizeof(body) - strlen(body) - 1);
    snprintf(name, sizeof(name), "Theme · %s", e ? BUILTIN_THEMES[e - 1].name : "Auto");
    toast_show_ms(name, body, C_ACCENT, 3000);
    go_page(PG_HOME, false);
}

static void th_cancel_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    theme_cancel(false);
    go_page(PG_HOME, false);
}

static void th_apply_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    theme_apply();
}

static lv_obj_t *pill_btn(lv_obj_t *parent, int w, int h, bool filled, const char *text, lv_event_cb_t cb)
{
    lv_obj_t *b = lv_button_create(parent);
    lv_obj_set_size(b, w, h);
    lv_obj_set_style_radius(b, h / 2, 0);
    lv_obj_set_style_shadow_width(b, 0, 0);
    lv_obj_set_style_bg_color(b, filled ? C_ACCENT : C_BG, 0);
    lv_obj_set_style_bg_opa(b, filled ? LV_OPA_COVER : LV_OPA_70, 0);
    lv_obj_set_style_border_color(b, C_SURF2, 0);
    lv_obj_set_style_border_width(b, filled ? 0 : 2, 0);
    lv_obj_t *l = label(b, &kp_font_16, filled ? C_BG : C_TEXT, text);
    lv_obj_center(l);
    if (cb) lv_obj_add_event_cb(b, cb, LV_EVENT_CLICKED, NULL);
    return b;
}

// Cancel / Apply pair; kept inside the bezel (outer corners ~163 px from the centre).
static lv_obj_t *cancel_apply(lv_obj_t *parent, lv_obj_t **apply_out)
{
    lv_obj_t *row = lv_obj_create(parent);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, 210, 38);
    lv_obj_align(row, LV_ALIGN_TOP_MID, 0, 266);
    lv_obj_remove_flag(row, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_t *c = pill_btn(row, 100, 38, false, "Cancel", th_cancel_cb);
    lv_obj_align(c, LV_ALIGN_LEFT_MID, 0, 0);
    lv_obj_t *a = pill_btn(row, 100, 38, true, "Apply", th_apply_cb);
    lv_obj_align(a, LV_ALIGN_RIGHT_MID, 0, 0);
    if (apply_out) *apply_out = a;
    return row;
}

static void pv_open(void);
static void mini_tap_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    pv_open();
}

static void build_theme(lv_obj_t *page)
{
    s_th_box = lv_obj_create(page);
    lv_obj_remove_style_all(s_th_box);
    lv_obj_set_size(s_th_box, 360, 130);
    lv_obj_align(s_th_box, LV_ALIGN_TOP_MID, 0, 0);
    lv_obj_remove_flag(s_th_box, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_flag(s_th_box, LV_OBJ_FLAG_USER_1);   // swatches carry their own theme's colours

    s_th_name = label(page, &kp_font_20, C_TEXT, "");
    lv_label_set_long_mode(s_th_name, LV_LABEL_LONG_DOT);
    s_th_count = label(page, &kp_font_14, C_DIM, "");
    s_th_sub = label(page, &kp_font_14, C_DIM, "");
    lv_label_set_long_mode(s_th_sub, LV_LABEL_LONG_DOT);
    lv_obj_set_size(s_th_sub, 270, lv_font_get_line_height(&kp_font_14));   // one line, long names end in "…"
    lv_obj_set_style_text_align(s_th_sub, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_th_sub, LV_ALIGN_TOP_MID, 0, 114);
    s_th_hint = label(page, &kp_font_14, C_DIM, "sleep face dark");
    lv_obj_align(s_th_hint, LV_ALIGN_TOP_MID, 0, 132);

    // Mini kartela: the Home face in the focused colours. Tap = full-size preview.
    s_th_mini = lv_button_create(page);
    lv_obj_set_size(s_th_mini, 96, 96);
    lv_obj_align(s_th_mini, LV_ALIGN_TOP_MID, 0, 158);
    lv_obj_set_style_radius(s_th_mini, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_shadow_width(s_th_mini, 0, 0);
    lv_obj_set_style_bg_color(s_th_mini, C_BG, 0);
    lv_obj_set_style_bg_color(s_th_mini, C_SURF, LV_STATE_PRESSED);
    lv_obj_set_style_border_color(s_th_mini, C_SURF2, 0);
    lv_obj_set_style_border_width(s_th_mini, 2, 0);
    lv_obj_set_style_pad_all(s_th_mini, 0, 0);
    lv_obj_add_event_cb(s_th_mini, mini_tap_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *arc = ring(s_th_mini, 80, 5, C_AMBER, 135, 405);
    lv_arc_set_value(arc, 62);
    lv_obj_t *num = label(s_th_mini, &kp_font_28, C_TEXT, "62");
    lv_obj_align(num, LV_ALIGN_CENTER, 0, -6);
    for (int i = 0; i < 3; i++) {
        lv_obj_t *d = disc(s_th_mini, i == 1 ? 14 : 10);
        lv_obj_set_style_bg_color(d, i == 1 ? C_SURF2 : C_SURF, 0);
        lv_obj_align(d, LV_ALIGN_CENTER, (i - 1) * 16, 22);
        lv_obj_remove_flag(d, LV_OBJ_FLAG_CLICKABLE);
    }
    cancel_apply(page, &s_th_apply);
    s_th_focus = theme_active_entry();
    theme_page_refresh();
}

// ---------- full-size preview: the real Home / Game face in the candidate colours ----------
static lv_timer_t *s_pv_fade_timer;

static void pv_fade_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    anim_run(s_pv_btns, anim_opa_cb, LV_OPA_COVER, LV_OPA_40, 400, NULL, NULL);
}

static void pv_wake_buttons(void)
{
    if (!s_pv_open) return;
    lv_anim_delete(s_pv_btns, NULL);
    lv_obj_set_style_opa(s_pv_btns, LV_OPA_COVER, 0);
    lv_timer_reset(s_pv_fade_timer);
    lv_timer_resume(s_pv_fade_timer);
}

static void pv_render_pills(void)
{
    for (int i = 0; i < 2; i++) {
        lv_obj_set_style_bg_color(s_pv_pill[i], i == s_pv_target ? C_ACCENT : C_SURF2, 0);
        lv_obj_set_style_text_color(lv_obj_get_child(s_pv_pill[i], 0), i == s_pv_target ? C_BG : C_TEXT, 0);
    }
}

static void pv_show_target(void)
{
    game_preview(s_pv_target == 1);
    pv_render_pills();
    lv_obj_move_foreground(s_pv);
}

static void pv_pill_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_TICK);
    s_pv_target = (int)(intptr_t)lv_event_get_user_data(e);
    pv_show_target();
    pv_wake_buttons();
}

static void pv_touch_cb(lv_event_t *e) { pv_wake_buttons(); }

static void pv_open(void)
{
    s_pv_open = true;
    s_pv_target = 0;
    go_page(PG_HOME, false);
    s_pv_open = true;
    theme_page_refresh();
    lv_obj_remove_flag(s_pv, LV_OBJ_FLAG_HIDDEN);
    pv_show_target();
    pv_wake_buttons();
}

static void pv_close(void)
{
    if (!s_pv_open) return;
    s_pv_open = false;
    lv_obj_add_flag(s_pv, LV_OBJ_FLAG_HIDDEN);
    lv_timer_pause(s_pv_fade_timer);
    game_preview(false);
}

static void build_preview(void)
{
    s_pv = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s_pv);
    lv_obj_set_size(s_pv, 360, 360);
    lv_obj_center(s_pv);
    lv_obj_add_flag(s_pv, LV_OBJ_FLAG_CLICKABLE);   // the face under it is a picture, not live controls
    lv_obj_remove_flag(s_pv, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s_pv, pv_touch_cb, LV_EVENT_PRESSED, NULL);
    // Thin dashed ring: this is a preview, not the theme in use.
    for (int i = 0; i < 36; i++) {
        lv_obj_t *a = ring(s_pv, 354, 2, C_TEXT, i * 10, i * 10 + 5);
        lv_obj_set_style_arc_color(a, C_TEXT, LV_PART_MAIN);
        lv_obj_set_style_arc_opa(a, LV_OPA_70, LV_PART_MAIN);
        lv_obj_set_style_arc_rounded(a, false, LV_PART_MAIN);
        lv_obj_set_style_arc_opa(a, LV_OPA_TRANSP, LV_PART_INDICATOR);
    }
    s_pv_chip = label(s_pv, &kp_font_14, C_TEXT, "Preview");
    lv_label_set_long_mode(s_pv_chip, LV_LABEL_LONG_DOT);
    // One line: 212 wide fits "Preview · Catppuccin Latte" (~192 px + dot reserve). Below the pills, above Home's volume number.
    lv_obj_set_size(s_pv_chip, 212, lv_font_get_line_height(&kp_font_14) + 6);
    lv_obj_set_style_text_align(s_pv_chip, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_set_style_bg_color(s_pv_chip, C_SURF2, 0);
    lv_obj_set_style_bg_opa(s_pv_chip, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(s_pv_chip, 12, 0);
    lv_obj_set_style_pad_ver(s_pv_chip, 3, 0);
    lv_obj_set_style_pad_hor(s_pv_chip, 6, 0);
    lv_obj_align(s_pv_chip, LV_ALIGN_TOP_MID, 0, 62);
    static const char *names[2] = {"Home", "Game"};
    for (int i = 0; i < 2; i++) {
        s_pv_pill[i] = lv_button_create(s_pv);
        lv_obj_set_size(s_pv_pill[i], 72, 26);
        lv_obj_set_style_radius(s_pv_pill[i], 13, 0);
        lv_obj_set_style_shadow_width(s_pv_pill[i], 0, 0);
        lv_obj_set_ext_click_area(s_pv_pill[i], 8);
        lv_obj_align(s_pv_pill[i], LV_ALIGN_TOP_MID, i ? 40 : -40, 30);   // outer ends 16 px inside the bezel
        lv_obj_add_event_cb(s_pv_pill[i], pv_pill_cb, LV_EVENT_CLICKED, (void *)(intptr_t)i);
        lv_obj_center(label(s_pv_pill[i], &kp_font_14, C_TEXT, names[i]));
    }
    s_pv_btns = cancel_apply(s_pv, NULL);
    lv_obj_add_flag(s_pv, LV_OBJ_FLAG_HIDDEN);
    s_pv_fade_timer = lv_timer_create(pv_fade_cb, 2000, NULL);
    lv_timer_pause(s_pv_fade_timer);
}

// ---------- "Use Auto" card: the system theme changed while a theme is pinned ----------
static lv_obj_t *s_ua, *s_ua_title, *s_ua_sub;
static lv_timer_t *s_ua_timer;

static void ua_hide_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    lv_obj_add_flag(s_ua, LV_OBJ_FLAG_HIDDEN);
}

static void ua_use_auto_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    lv_obj_add_flag(s_ua, LV_OBJ_FLAG_HIDDEN);
    lv_timer_pause(s_ua_timer);
    s_th.manual = 0;
    theme_store_save();
    theme_send_mode();
    s_th_focus = 0;
    palette_t p = theme_entry_pal(0);
    theme_swap(&p, true);
    char body[80];
    auto_desc(body, sizeof(body));
    toast_show_ms("Theme · Auto", body, C_ACCENT, 3000);
}

static void build_use_auto(void)
{
    s_ua = lv_obj_create(lv_layer_top());
    lv_obj_set_size(s_ua, 264, LV_SIZE_CONTENT);
    lv_obj_align(s_ua, LV_ALIGN_TOP_MID, 0, 76);
    lv_obj_set_style_bg_color(s_ua, C_SURF2, 0);
    lv_obj_set_style_radius(s_ua, 18, 0);
    lv_obj_set_style_border_width(s_ua, 0, 0);
    lv_obj_set_style_pad_all(s_ua, 10, 0);
    lv_obj_set_style_pad_row(s_ua, 2, 0);
    lv_obj_set_flex_flow(s_ua, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(s_ua, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_remove_flag(s_ua, LV_OBJ_FLAG_SCROLLABLE);
    s_ua_title = label(s_ua, &kp_font_16, C_TEXT, "");
    s_ua_sub = label(s_ua, &kp_font_14, C_DIM, "");
    for (int i = 0; i < 2; i++) {
        lv_obj_t *l = i ? s_ua_sub : s_ua_title;
        lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
        lv_obj_set_size(l, 240, lv_font_get_line_height(i ? &kp_font_14 : &kp_font_16));   // one line each
        lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    }
    lv_obj_t *b = pill_btn(s_ua, 124, 32, true, "Use Auto", ua_use_auto_cb);
    lv_obj_set_style_margin_top(b, 6, 0);
    lv_obj_add_flag(s_ua, LV_OBJ_FLAG_HIDDEN);
    s_ua_timer = lv_timer_create(ua_hide_cb, 6000, NULL);
    lv_timer_pause(s_ua_timer);
}


static void ua_show(const char *name)
{
    char sys[48], cur[48];
    theme_display(name, sys, sizeof(sys));
    if (s_game_up) {   // playing: a thin line instead of a card over the game
        game_strip(sys);
        return;
    }
    theme_display(s_th.id, cur, sizeof(cur));
    lv_label_set_text_fmt(s_ua_title, "%s: %s", s_th.auto_src[0] ? s_th.auto_src : "System", sys);
    lv_label_set_text_fmt(s_ua_sub, "Manual: %s kept", cur);   // "Not applied · Manual · …" ran past 240 px
    lv_obj_remove_flag(s_ua, LV_OBJ_FLAG_HIDDEN);
    if (!lv_obj_has_flag(s_toast, LV_OBJ_FLAG_HIDDEN)) toast_hide_cb(s_toast_timer);   // the card sits on the toast
    lv_obj_move_foreground(s_ua);
    lv_timer_reset(s_ua_timer);
    lv_timer_resume(s_ua_timer);
}

// {"t":"theme","name":"gruvbox","src":"Omarchy","c":{"bg":"282828",...}}: what Auto follows.
static void on_theme(const cJSON *m)
{
    palette_t p = PAL_DEFAULT;
    const cJSON *c = cJSON_GetObjectItem(m, "c");
    bool has_mail = false;
    for (size_t i = 0; i < sizeof(PAL_KEYS) / sizeof(PAL_KEYS[0]); i++) {
        const cJSON *v = cJSON_GetObjectItem(c, PAL_KEYS[i].key);
        if (!cJSON_IsString(v)) continue;
        const char *hex = v->valuestring[0] == '#' ? v->valuestring + 1 : v->valuestring;
        char *end = NULL;
        unsigned long rgb = strtoul(hex, &end, 16);
        if (end && end != hex && *end == 0 && rgb <= 0xFFFFFF) {
            *(uint32_t *)((uint8_t *)&p + PAL_KEYS[i].off) = rgb;
            if (PAL_KEYS[i].off == offsetof(palette_t, mail)) has_mail = true;
        }
    }
    if (!has_mail) p.mail = p.blue;
    const char *name = json_str(m, "name", "default");
    const char *src = json_str(m, "src", "");
    bool name_changed = strncmp(name, s_th.auto_name, sizeof(s_th.auto_name) - 1) != 0;
    bool had = s_th.auto_name[0] != 0;
    if (s_th.has_auto && !name_changed && strcmp(src, s_th.auto_src) == 0 && memcmp(&p, &s_th.auto_pal, sizeof(p)) == 0) {
        theme_page_refresh();   // "host offline" may have turned back into the real source
        return;
    }
    s_th.auto_pal = p;
    s_th.has_auto = 1;
    snprintf(s_th.auto_name, sizeof(s_th.auto_name), "%s", name);
    snprintf(s_th.auto_src, sizeof(s_th.auto_src), "%s", src);
    theme_store_save();
    ESP_LOGI(TAG, "auto theme '%s' (%s)", name, s_th.manual ? "manual, not applied" : "applied");
    if (s_th.manual) {
        if (had && name_changed) ua_show(name);
    } else if (theme_session()) {
        if (s_th_focus == 0) theme_preview_entry(0);   // looking at Auto: show its new colours
    } else {
        palette_t n = theme_entry_pal(0);
        theme_swap(&n, !s_game_up);   // over a game: no dip, the colours just change
        if (had && name_changed) {
            char disp[40], title[56], body[64];
            theme_display(name, disp, sizeof(disp));
            snprintf(title, sizeof(title), "Theme · %s", disp);
            auto_desc(body, sizeof(body));
            if (s_game_up) game_strip(disp);
            else toast_show_ms(title, body, C_ACCENT, 3000);
        }
    }
    theme_page_refresh();
}


// ---------- game mode ----------
// While a game runs, a "curtain" covers the pages: FPS and load bars on top, music below, knob =
// volume. Swipe down to drop it and use the pages; pull up from the purple band at the bottom edge to
// bring it back (it also returns by itself after a quiet spell). The knob never sleeps meanwhile.
#define GAME_RETURN_MS     30000              // untouched page -> back to the game face
#define GAME_DIM_MS        (10 * 60 * 1000)   // untouched game face -> 40% backlight + pixel drift
#define GAME_HOST_GONE_MS  (2 * 60 * 1000)    // host silent this long: the computer slept, leave game mode
#define GAME_BARS          3

static lv_obj_t *s_game, *s_game_low, *s_game_name, *s_game_badge, *s_game_badge_lbl;
static lv_obj_t *s_game_fps_row, *s_game_fps, *s_game_unit, *s_game_ms;
static lv_obj_t *s_game_row[GAME_BARS], *s_game_bar[GAME_BARS], *s_game_val[GAME_BARS];
static lv_obj_t *s_game_media, *s_game_title, *s_game_artist, *s_game_play_lbl, *s_game_btn[3];
static lv_obj_t *s_game_arc, *s_game_vol;
static lv_obj_t *s_game_band, *s_game_handle, *s_game_band_lbl;
static lv_obj_t *s_game_div, *s_game_hint;
static lv_timer_t *s_game_hint_timer;
static bool s_game_pv, s_game_pv_was_up;   // theme preview is showing the game face
static lv_obj_t *s_game_card, *s_game_card_name, *s_game_card_dur;
static lv_timer_t *s_game_card_timer, *s_game_vol_timer;
static int s_game_fps_val, s_game_load[GAME_BARS], s_game_temp = -1;
static char s_game_ms_str[16], s_game_name_str[80];   // host caps 18 characters, up to 4 bytes each
static bool s_game_linked = true, s_game_turning, s_game_dimmed;
static int s_game_saved_bright, s_game_music = -1;

static lv_obj_t *plain(lv_obj_t *parent, int w, int h)
{
    lv_obj_t *o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_set_size(o, w, h);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_CLICKABLE);
    return o;
}

static lv_obj_t *one_line(lv_obj_t *parent, const lv_font_t *f, lv_color_t c, int w)
{
    lv_obj_t *l = label(parent, f, c, "");
    lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
    lv_obj_set_size(l, w, lv_font_get_line_height(f));
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    return l;
}

static void page_switched(int from, int to);

// Page switch without a swipe (game face shortcuts, game closed, theme Apply/Cancel, debug "goto").
static void go_page(int page, bool queue)
{
    lv_tileview_set_tile(s_tv, queue ? s_queue_tile : lv_obj_get_child(s_tv, page), LV_ANIM_OFF);
    s_in_queue = queue;
    if (page == PG_INBOX) s_unread = 0;
    if (page != s_page) page_switched(s_page, page);
}

static int color_dist(uint32_t a, uint32_t b)
{
    int dr = (int)((a >> 16) & 0xFF) - (int)((b >> 16) & 0xFF);
    int dg = (int)((a >> 8) & 0xFF) - (int)((b >> 8) & 0xFF);
    int db = (int)(a & 0xFF) - (int)(b & 0xFF);
    return LV_ABS(dr) + LV_ABS(dg) + LV_ABS(db);
}

// The line between the halves carries the theme's accent, unless that is close to a colour with a
// meaning (Matte Black's orange accent vs. the amber volume): then neutral.
static lv_color_t game_div_color(void)
{
    const uint32_t meaning[] = {s_pal.amber, s_pal.green, s_pal.red, s_pal.game};
    for (size_t i = 0; i < sizeof(meaning) / sizeof(meaning[0]); i++)
        if (color_dist(s_pal.accent, meaning[i]) < 160) return C_BAR;
    return C_ACCENT;
}

// Colours mixed from two palette roles are not found by theme_swap: set them again.
static void game_retint(void)
{
    if (!s_game) return;
    lv_obj_set_style_bg_color(s_game, lv_color_mix(C_GAME, C_BG, 14), 0);
    lv_obj_set_style_bg_color(s_game_div, game_div_color(), 0);
    game_render_volume();   // its light-theme text colour is a mix theme_swap cannot map
}

static void game_hint_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    lv_label_set_text(s_game_hint, LV_SYMBOL_DOWN " pages");
    lv_obj_set_style_text_color(s_game_hint, C_DIM, 0);
}

// Theme changed while playing: a short line in place of the "pages" hint, no card over the game.
static void game_strip(const char *text)
{
    lv_label_set_text(s_game_hint, text);
    lv_obj_set_style_text_color(s_game_hint, C_TEXT, 0);
    lv_timer_reset(s_game_hint_timer);
    lv_timer_resume(s_game_hint_timer);
}

static void game_render_volume(void)
{
    if (!s_game) return;
    lv_arc_set_value(s_game_arc, s_vol);
    // Same amber at rest and while turning; turning only makes it thicker.
    lv_obj_set_style_arc_color(s_game_arc, s_muted ? C_DIM : C_AMBER, LV_PART_INDICATOR);
    lv_obj_set_style_arc_width(s_game_arc, s_game_turning ? 10 : 5, LV_PART_INDICATOR);
    if (s_muted) lv_label_set_text(s_game_vol, "muted");
    else lv_label_set_text_fmt(s_game_vol, "vol %d%%", s_vol);
    // Light themes: amber text is ~2.8:1 on the pale surface, pulled halfway to the text colour (4.2:1 or better).
    lv_obj_set_style_text_color(s_game_vol, pal_light(&s_pal) ? lv_color_mix(C_TEXT, C_AMBER, 130) : C_AMBER, 0);
    lv_obj_set_style_text_font(s_game_vol, s_game_turning ? &kp_font_16 : &kp_font_14, 0);
}

static void game_vol_off_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    s_game_turning = false;
    game_render_volume();
}

static void game_badge_render(void)
{
    if (s_unread) {
        if (s_unread > 99) lv_label_set_text(s_game_badge_lbl, LV_SYMBOL_ENVELOPE " 99+");
        else lv_label_set_text_fmt(s_game_badge_lbl, LV_SYMBOL_ENVELOPE " %d", s_unread);
        lv_obj_remove_flag(s_game_badge, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(s_game_badge, LV_OBJ_FLAG_HIDDEN);
    }
    // Game name shares the row with the badge, or takes the middle on its own.
    int y = s_game_music ? -130 : -90;
    lv_obj_set_width(s_game_name, s_unread ? 116 : 168);
    lv_obj_align(s_game_name, LV_ALIGN_CENTER, s_unread ? -42 : 0, y);
    lv_obj_align(s_game_badge, LV_ALIGN_CENTER, 56, y);
}

// Paused music keeps its controls; with no media session at all the game block takes the whole face.
static void game_render_media(void)
{
    if (!s_game) return;
    int music = *s_track || s_playing;
    lv_label_set_text(s_game_title, *s_track ? s_track : "Unknown track");
    lv_label_set_text(s_game_artist, s_artist_str);
    lv_label_set_text(s_game_play_lbl, s_playing ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (music == s_game_music) return;
    s_game_music = music;
    lv_obj_t *media[] = {s_game_low, s_game_div, s_game_media, s_game_btn[0], s_game_btn[1], s_game_btn[2]};
    for (size_t i = 0; i < sizeof(media) / sizeof(media[0]); i++) {
        if (music) lv_obj_remove_flag(media[i], LV_OBJ_FLAG_HIDDEN);
        else lv_obj_add_flag(media[i], LV_OBJ_FLAG_HIDDEN);
    }
    int dy = music ? 0 : 66, bw = music ? 124 : 150, step = music ? 18 : 22;
    lv_obj_align(s_game_fps_row, LV_ALIGN_TOP_MID, 0, 64 + dy);
    for (int i = 0; i < GAME_BARS; i++) {
        lv_obj_set_pos(s_game_row[i], 62 - (bw - 124) / 2, 119 + dy + i * step);
        lv_obj_set_width(s_game_row[i], bw + 138);
        lv_obj_set_width(s_game_bar[i], bw);
        lv_obj_set_x(s_game_val[i], bw + 44);
    }
    game_badge_render();
}

static void game_render(void)
{
    bool live = s_game_linked;
    int f = s_game_fps_val;
    if (live) lv_label_set_text_fmt(s_game_fps, "%d", f);
    else lv_label_set_text(s_game_fps, "--");
    lv_obj_set_style_text_color(s_game_fps, !live ? C_DIM : f >= 60 ? C_GREEN : f >= 30 ? C_AMBER : C_RED, 0);
    lv_label_set_text(s_game_ms, live ? s_game_ms_str : "no link");
    lv_label_set_text(s_game_name, s_game_name_str);
    for (int i = 0; i < GAME_BARS; i++) {
        int v = s_game_load[i];
        lv_bar_set_value(s_game_bar[i], live && v > 0 ? v : 0, LV_ANIM_OFF);
        if (!live || v < 0) lv_label_set_text(s_game_val[i], "--");
        else if (i == 1 && s_game_temp > 0) lv_label_set_text_fmt(s_game_val[i], "%d%% · %d°C", v, s_game_temp);
        else lv_label_set_text_fmt(s_game_val[i], "%d%%", v);
    }
    if (live) lv_label_set_text_fmt(s_game_band_lbl, LV_SYMBOL_UP " GAME %d", f);
    else lv_label_set_text(s_game_band_lbl, LV_SYMBOL_UP " GAME --");
}

static void game_orbit(int dx, int dy)
{
    for (uint32_t i = 0; i < lv_obj_get_child_count(s_game); i++) {
        lv_obj_t *c = lv_obj_get_child(s_game, i);
        if (c == s_game_low) continue;   // a shifted background would show a seam
        lv_obj_set_style_translate_x(c, dx, 0);
        lv_obj_set_style_translate_y(c, dy, 0);
    }
}

static void game_relight(void)
{
    if (!s_game_dimmed) return;
    s_game_dimmed = false;
    game_orbit(0, 0);
    bright_ramp(s_game_saved_bright, 350);
}

static void game_hidden_cb(lv_anim_t *a)
{
    if (!s_game_up) lv_obj_add_flag(s_game, LV_OBJ_FLAG_HIDDEN);
}

static void game_open(void)
{
    if (s_game_up) return;
    s_game_up = true;
    lv_anim_delete(s_game, anim_y_cb);
    int from = lv_obj_has_flag(s_game, LV_OBJ_FLAG_HIDDEN) ? LCD_V_RES : lv_obj_get_y(s_game);
    game_badge_render();
    lv_obj_set_y(s_game, from);
    lv_obj_remove_flag(s_game, LV_OBJ_FLAG_HIDDEN);
    anim_run(s_game, anim_y_cb, from, 0, 260, NULL, NULL);
}

static void game_drop(void)
{
    if (!s_game_up) return;
    s_game_up = false;
    game_relight();
    lv_anim_delete(s_game, anim_y_cb);
    anim_run(s_game, anim_y_cb, lv_obj_get_y(s_game), LCD_V_RES, 260, NULL, game_hidden_cb);
}

static void game_chrome(bool on)
{
    if (on) {
        lv_obj_remove_flag(s_game_band, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(s_game_handle, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(s_game_band, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(s_game_handle, LV_OBJ_FLAG_HIDDEN);
    }
    lv_obj_align(s_dot_bar, LV_ALIGN_BOTTOM_MID, 0, on ? -24 : -16);   // make room for the band
    // The Claude page's usage footer sits just above the dots: it moves up with them.
    lv_obj_align(s_usage_lbl, LV_ALIGN_BOTTOM_MID, 0, on ? -40 : -34);
    lv_obj_set_height(s_claude_list, on ? 234 : 240);
    lv_obj_align(s_claude_list, LV_ALIGN_CENTER, 0, on ? -15 : -12);
    render_dots();
}

static void game_card_hide_cb(lv_timer_t *t)
{
    lv_timer_pause(t);
    lv_obj_add_flag(s_game_card, LV_OBJ_FLAG_HIDDEN);
}

// "name · 2h 14m" on one line: only the name is shortened, the duration always stays whole.
static void game_card_set(const char *name, const char *dur)
{
    const lv_font_t *f = &kp_font_14;
    lv_point_t n, d;
    lv_label_set_text_fmt(s_game_card_dur, "%s%.12s", *dur ? " · " : "", dur);
    lv_text_get_size(&d, lv_label_get_text(s_game_card_dur), f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    lv_text_get_size(&n, name, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    lv_obj_set_size(s_game_card_name, LV_MIN(n.x, 216 - d.x), lv_font_get_line_height(f));
    lv_label_set_text(s_game_card_name, name);
}

// The curtain goes, Home comes back. `name` + `dur` show a 3 s card; name NULL = silent.
static void game_end(const char *name, const char *dur)
{
    s_game_on = false;
    go_page(PG_HOME, false);
    game_drop();
    game_chrome(false);
    lv_display_trigger_activity(NULL);   // the idle countdown starts from here
    if (!name) return;
    game_card_set(name, dur);
    lv_obj_remove_flag(s_game_card, LV_OBJ_FLAG_HIDDEN);
    lv_timer_reset(s_game_card_timer);
    lv_timer_resume(s_game_card_timer);
}

// {"t":"game","on":1,"name","fps","ms","cpu","gpu","ram","temp"} every second; {"on":0,"name","dur"} once.
static void on_game(const cJSON *m)
{
    if (!json_int(m, "on", 0)) {
        if (!s_game_on) return;
        game_end(json_str(m, "name", s_game_name_str), json_str(m, "dur", ""));
        return;
    }
    snprintf(s_game_name_str, sizeof(s_game_name_str), "%s", json_str(m, "name", "game"));
    snprintf(s_game_ms_str, sizeof(s_game_ms_str), "%s", json_str(m, "ms", ""));
    s_game_fps_val = LV_CLAMP(0, json_int(m, "fps", 0), 999);
    static const char *keys[GAME_BARS] = {"cpu", "gpu", "ram"};
    for (int i = 0; i < GAME_BARS; i++) s_game_load[i] = LV_CLAMP(-1, json_int(m, keys[i], -1), 100);
    s_game_temp = LV_CLAMP(-1, json_int(m, "temp", -1), 199);
    s_game_linked = true;
    game_render();
    if (s_game_on) return;
    s_game_on = true;
    idle_wake();
    lv_obj_add_flag(s_game_card, LV_OBJ_FLAG_HIDDEN);
    game_chrome(true);
    game_render_media();
    game_render_volume();
    game_open();
}

static void game_tick_cb(lv_timer_t *t)
{
    static uint32_t lost_at, last_orbit;
    static int step;
    if (!s_game_on) return;
    bool alive = proto_host_alive();
    if (alive != s_game_linked) {
        s_game_linked = alive;
        lost_at = lv_tick_get();
        game_render();
    }
    if (!alive && lv_tick_elaps(lost_at) > GAME_HOST_GONE_MS) {
        game_end(NULL, NULL);
        return;
    }
    uint32_t quiet = lv_display_get_inactive_time(NULL);
    if (!s_game_up) {
        if (!s_ask_count && quiet > GAME_RETURN_MS) game_open();
        return;
    }
    game_badge_render();
    if (quiet <= GAME_DIM_MS || s_ask_count) {
        game_relight();
        return;
    }
    if (!s_game_dimmed) {
        s_game_dimmed = true;
        s_game_saved_bright = display_get_brightness();
        bright_ramp(s_game_saved_bright * 40 / 100, 2000);
        last_orbit = lv_tick_get();
    } else if (lv_tick_elaps(last_orbit) >= ORBIT_STEP_MS) {
        last_orbit = lv_tick_get();
        step = (step + 1) % 4;
        game_orbit(step == 1 || step == 2 ? ORBIT_PX : 0, step >= 2 ? ORBIT_PX : 0);
    }
}

static void game_swipe_cb(lv_event_t *e)
{
    if (lv_indev_get_gesture_dir(lv_indev_active()) != LV_DIR_BOTTOM) return;
    lv_indev_wait_release(lv_indev_active());   // no click after a swipe
    haptic_play(HAPTIC_TICK);
    go_page(PG_HOME, false);
    game_drop();
}

// Band at the bottom edge: a pull up (or a tap) brings the curtain back; swipes elsewhere stay with
// the pages and lists.
static void game_handle_cb(lv_event_t *e)
{
    static int32_t from_y;
    lv_event_code_t code = lv_event_get_code(e);
    lv_point_t p;
    lv_indev_get_point(lv_indev_active(), &p);
    if (code == LV_EVENT_PRESSED) {
        from_y = p.y;
    } else if (code == LV_EVENT_CLICKED || (code == LV_EVENT_PRESSING && from_y - p.y > 24)) {
        if (code == LV_EVENT_PRESSING) lv_indev_wait_release(lv_indev_active());
        haptic_play(HAPTIC_TICK);
        game_open();
    }
}

static void game_queue_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    go_page(PG_HOME, true);
    game_drop();
}

static void game_badge_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    go_page(PG_INBOX, false);
    game_drop();
}

static void game_media_cb(lv_event_t *e)
{
    haptic_play(HAPTIC_CLICK);
    send_btn("home", (const char *)lv_event_get_user_data(e));
}

static void build_game(void)
{
    // Band + pull zone live under the curtain, over the pages.
    s_game_band = ring(lv_layer_top(), 360, 20, C_GAME, 62, 118);
    lv_obj_set_style_arc_color(s_game_band, C_GAME, LV_PART_MAIN);
    s_game_handle = plain(lv_layer_top(), 190, 44);
    lv_obj_align(s_game_handle, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_add_flag(s_game_handle, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(s_game_handle, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(s_game_handle, game_handle_cb, LV_EVENT_PRESSED, NULL);
    lv_obj_add_event_cb(s_game_handle, game_handle_cb, LV_EVENT_PRESSING, NULL);
    lv_obj_add_event_cb(s_game_handle, game_handle_cb, LV_EVENT_CLICKED, NULL);
    s_game_band_lbl = label(s_game_handle, &kp_font_14, C_BG, "");
    lv_obj_align(s_game_band_lbl, LV_ALIGN_BOTTOM_MID, 0, -5);
    lv_obj_add_flag(s_game_band, LV_OBJ_FLAG_HIDDEN);
    lv_obj_add_flag(s_game_handle, LV_OBJ_FLAG_HIDDEN);

    s_game = plain(lv_layer_top(), LCD_H_RES, LCD_V_RES);
    lv_obj_set_style_bg_color(s_game, lv_color_mix(C_GAME, C_BG, 14), 0);
    lv_obj_set_style_bg_opa(s_game, LV_OPA_COVER, 0);
    lv_obj_add_flag(s_game, LV_OBJ_FLAG_CLICKABLE);   // nothing reaches the pages underneath
    lv_obj_remove_flag(s_game, LV_OBJ_FLAG_GESTURE_BUBBLE);
    lv_obj_add_event_cb(s_game, game_swipe_cb, LV_EVENT_GESTURE, NULL);
    lv_obj_add_flag(s_game, LV_OBJ_FLAG_HIDDEN);

    s_game_low = plain(s_game, LCD_H_RES, LCD_V_RES - 182);
    lv_obj_set_pos(s_game_low, 0, 182);
    lv_obj_set_style_bg_color(s_game_low, C_SURF, 0);
    lv_obj_set_style_bg_opa(s_game_low, LV_OPA_COVER, 0);
    s_game_div = plain(s_game, LCD_H_RES, 2);
    lv_obj_set_pos(s_game_div, 0, 181);
    lv_obj_set_style_bg_opa(s_game_div, LV_OPA_COVER, 0);

    s_game_arc = ring(s_game, 340, 10, C_AMBER, 20, 160);
    lv_arc_set_mode(s_game_arc, LV_ARC_MODE_REVERSE);   // fills from the left end

    s_game_hint = label(s_game, &kp_font_14, C_DIM, LV_SYMBOL_DOWN " pages");
    lv_label_set_long_mode(s_game_hint, LV_LABEL_LONG_DOT);
    // 114 wide: text tops (y ~22) stay 12 px inside the bezel; theme names end in "…".
    lv_obj_set_size(s_game_hint, 114, lv_font_get_line_height(&kp_font_14));
    lv_obj_set_style_text_align(s_game_hint, LV_TEXT_ALIGN_CENTER, 0);
    lv_obj_align(s_game_hint, LV_ALIGN_CENTER, 0, -154);

    s_game_name = one_line(s_game, &kp_font_14, C_GAME, 116);
    s_game_badge = lv_button_create(s_game);
    lv_obj_set_size(s_game_badge, 56, 28);
    lv_obj_set_style_radius(s_game_badge, 14, 0);
    lv_obj_set_style_bg_color(s_game_badge, C_MAIL, 0);
    lv_obj_set_style_shadow_width(s_game_badge, 0, 0);
    lv_obj_set_style_pad_all(s_game_badge, 0, 0);
    lv_obj_set_ext_click_area(s_game_badge, 10);
    lv_obj_add_event_cb(s_game_badge, game_badge_cb, LV_EVENT_CLICKED, NULL);
    s_game_badge_lbl = label(s_game_badge, &kp_font_14, C_BG, "");
    lv_obj_center(s_game_badge_lbl);

    // FPS number with the unit and frame time stacked right next to it.
    s_game_fps_row = plain(s_game, LV_SIZE_CONTENT, 52);
    lv_obj_set_flex_flow(s_game_fps_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(s_game_fps_row, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(s_game_fps_row, 6, 0);
    s_game_fps = label(s_game_fps_row, &lv_font_montserrat_48, C_GREEN, "--");
    s_game_unit = plain(s_game_fps_row, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(s_game_unit, LV_FLEX_FLOW_COLUMN);
    label(s_game_unit, &kp_font_16, C_DIM, "FPS");
    s_game_ms = label(s_game_unit, &kp_font_14, C_DIM, "");

    static const char *names[GAME_BARS] = {"CPU", "GPU", "RAM"};
    // Load bars stay neutral in every theme: green/amber/red belong to the FPS number.
    lv_color_t cols[GAME_BARS] = {C_BAR, C_BAR, C_BAR};
    for (int i = 0; i < GAME_BARS; i++) {
        s_game_row[i] = plain(s_game, 262, 17);
        lv_obj_t *n = label(s_game_row[i], &kp_font_14, C_DIM, names[i]);
        lv_obj_set_pos(n, 0, 0);
        s_game_bar[i] = lv_bar_create(s_game_row[i]);
        lv_obj_set_size(s_game_bar[i], 124, 8);
        lv_obj_set_pos(s_game_bar[i], 36, 5);
        lv_obj_set_style_bg_color(s_game_bar[i], C_TRACK, LV_PART_MAIN);
        lv_obj_set_style_bg_opa(s_game_bar[i], LV_OPA_COVER, LV_PART_MAIN);
        lv_obj_set_style_bg_color(s_game_bar[i], cols[i], LV_PART_INDICATOR);
        lv_obj_set_style_radius(s_game_bar[i], 4, LV_PART_MAIN);
        lv_obj_set_style_radius(s_game_bar[i], 4, LV_PART_INDICATOR);
        s_game_val[i] = label(s_game_row[i], &kp_font_14, C_TEXT, "--");
    }

    // Track + artist: one big tap target that opens the queue.
    s_game_media = lv_button_create(s_game);
    lv_obj_set_size(s_game_media, 240, 48);
    lv_obj_align(s_game_media, LV_ALIGN_CENTER, 0, 36);
    lv_obj_set_style_bg_opa(s_game_media, LV_OPA_TRANSP, 0);
    lv_obj_set_style_bg_opa(s_game_media, LV_OPA_COVER, LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(s_game_media, C_SURF2, LV_STATE_PRESSED);
    lv_obj_set_style_radius(s_game_media, 16, 0);
    lv_obj_set_style_shadow_width(s_game_media, 0, 0);
    lv_obj_set_style_pad_all(s_game_media, 0, 0);
    lv_obj_add_event_cb(s_game_media, game_queue_cb, LV_EVENT_CLICKED, NULL);
    s_game_title = one_line(s_game_media, &kp_font_16, C_TEXT, 180);
    lv_obj_align(s_game_title, LV_ALIGN_CENTER, -14, -12);
    lv_obj_t *list = label(s_game_media, &kp_font_20, C_DIM, LV_SYMBOL_LIST);
    lv_obj_align(list, LV_ALIGN_CENTER, 98, -12);
    s_game_artist = one_line(s_game_media, &kp_font_14, C_DIM, 190);
    lv_obj_align(s_game_artist, LV_ALIGN_CENTER, 0, 12);

    static const struct { const char *sym; const char *id; } media[] = {
        {LV_SYMBOL_PREV, "prev"}, {LV_SYMBOL_PLAY, "playpause"}, {LV_SYMBOL_NEXT, "next"},
    };
    for (int i = 0; i < 3; i++) {
        s_game_btn[i] = round_btn(s_game, 62, i == 1 ? C_BG : C_SURF2, media[i].sym, &kp_font_20);
        lv_obj_set_ext_click_area(s_game_btn[i], 5);
        lv_obj_align(s_game_btn[i], LV_ALIGN_CENTER, (i - 1) * 72, 96);
        lv_obj_add_event_cb(s_game_btn[i], game_media_cb, LV_EVENT_CLICKED, (void *)media[i].id);
    }
    s_game_play_lbl = lv_obj_get_child(s_game_btn[1], 0);

    s_game_vol = label(s_game, &kp_font_14, C_DIM, "");
    lv_obj_align(s_game_vol, LV_ALIGN_CENTER, 0, 144);

    s_game_card = plain(lv_layer_top(), 240, 62);
    lv_obj_align(s_game_card, LV_ALIGN_CENTER, 0, 24);
    lv_obj_set_style_bg_color(s_game_card, C_SURF2, 0);
    lv_obj_set_style_bg_opa(s_game_card, LV_OPA_COVER, 0);
    lv_obj_set_style_radius(s_game_card, 16, 0);
    lv_obj_t *ct = label(s_game_card, &kp_font_16, C_TEXT, "Game closed");
    lv_obj_align(ct, LV_ALIGN_TOP_MID, 0, 9);
    lv_obj_t *sub = plain(s_game_card, LV_SIZE_CONTENT, lv_font_get_line_height(&kp_font_14));
    lv_obj_set_flex_flow(sub, LV_FLEX_FLOW_ROW);
    lv_obj_align(sub, LV_ALIGN_BOTTOM_MID, 0, -9);
    s_game_card_name = label(sub, &kp_font_14, C_DIM, "");
    lv_label_set_long_mode(s_game_card_name, LV_LABEL_LONG_DOT);
    lv_obj_set_style_text_align(s_game_card_name, LV_TEXT_ALIGN_RIGHT, 0);   // dots hug the duration
    s_game_card_dur = label(sub, &kp_font_14, C_DIM, "");
    lv_obj_add_flag(s_game_card, LV_OBJ_FLAG_HIDDEN);

    s_game_card_timer = lv_timer_create(game_card_hide_cb, 3000, NULL);
    lv_timer_pause(s_game_card_timer);
    s_game_hint_timer = lv_timer_create(game_hint_cb, 3000, NULL);
    lv_timer_pause(s_game_hint_timer);
    game_retint();
    s_game_vol_timer = lv_timer_create(game_vol_off_cb, 1500, NULL);
    lv_timer_pause(s_game_vol_timer);
    lv_timer_create(game_tick_cb, 500, NULL);
}

// Theme preview "Game" pill: the game face with sample numbers when no game runs.
static void game_preview(bool on)
{
    if (on == s_game_pv) return;
    s_game_pv = on;
    if (on) {
        s_game_pv_was_up = s_game_up;
        if (!s_game_on) {
            snprintf(s_game_name_str, sizeof(s_game_name_str), "game");
            snprintf(s_game_ms_str, sizeof(s_game_ms_str), "13.3 ms");
            s_game_fps_val = 75;
            s_game_load[0] = 34; s_game_load[1] = 69; s_game_load[2] = 58;
            s_game_temp = 71;
            s_game_linked = true;
        }
        game_render();
        game_render_media();
        game_render_volume();
        game_badge_render();
        lv_anim_delete(s_game, anim_y_cb);
        lv_obj_set_y(s_game, 0);
        lv_obj_remove_flag(s_game, LV_OBJ_FLAG_HIDDEN);
        lv_obj_move_foreground(s_game);
    } else if (!s_game_pv_was_up) {
        lv_obj_add_flag(s_game, LV_OBJ_FLAG_HIDDEN);
    }
}

static void theme_after_swap(void)
{
    game_retint();
    render_dots();
    if (s_idle_on) idle_face_rebuild();
}

// ---------- chrome ----------
// First dot is a small four-colour disc: the Theme page sits left of Home.
static void render_dots(void)
{
    int d0 = s_page == PG_THEME ? 12 : 8;
    lv_obj_set_size(s_dots[0], d0, d0);
    for (uint32_t q = 0; q < lv_obj_get_child_count(s_dots[0]); q++)
        lv_obj_set_size(lv_obj_get_child(s_dots[0], q), (d0 + 1) / 2, (d0 + 1) / 2);
    if (s_link_dot) {   // on the Theme page it would sit on the focused swatch
        if (s_page == PG_THEME) lv_obj_add_flag(s_link_dot, LV_OBJ_FLAG_HIDDEN);
        else lv_obj_remove_flag(s_link_dot, LV_OBJ_FLAG_HIDDEN);
    }
    for (int i = 1; i < PAGE_COUNT; i++) {
        lv_obj_set_width(s_dots[i], i == s_page ? 18 : 6);
        lv_color_t on = s_game_on ? C_GAME : C_TEXT;
        lv_color_t off = s_game_on ? lv_color_mix(C_GAME, C_BG, 100) : C_DIM;
        lv_obj_set_style_bg_color(s_dots[i], i == s_page ? on : off, 0);
    }
}

static void link_timer_cb(lv_timer_t *t)
{
    static bool was_alive;
    bool alive = proto_host_alive();
    lv_obj_set_style_bg_color(s_link_dot, alive ? C_GREEN : C_RED, 0);
    if (!alive && was_alive) {
        lv_label_set_text(s_claude_status, "host disconnected");
    }
    was_alive = alive;
}

static void build_chrome(void)
{
    lv_obj_t *bar = lv_obj_create(lv_layer_top());
    s_dot_bar = bar;
    lv_obj_remove_style_all(bar);
    lv_obj_set_size(bar, 110, 12);
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, -16);
    lv_obj_set_flex_flow(bar, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(bar, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(bar, 5, 0);
    lv_obj_remove_flag(bar, LV_OBJ_FLAG_CLICKABLE);
    s_dots[0] = disc(bar, 8);
    quad_disc(s_dots[0], 12);
    lv_obj_add_flag(s_dots[0], LV_OBJ_FLAG_USER_1);   // fixed colours
    for (int i = 1; i < PAGE_COUNT; i++) {
        s_dots[i] = lv_obj_create(bar);
        lv_obj_remove_style_all(s_dots[i]);
        lv_obj_set_size(s_dots[i], 6, 6);
        lv_obj_set_style_radius(s_dots[i], 3, 0);
        lv_obj_set_style_bg_opa(s_dots[i], LV_OPA_COVER, 0);
    }
    s_link_dot = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s_link_dot);
    lv_obj_set_size(s_link_dot, 6, 6);
    lv_obj_set_style_radius(s_link_dot, 3, 0);
    lv_obj_set_style_bg_opa(s_link_dot, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(s_link_dot, C_RED, 0);
    lv_obj_align(s_link_dot, LV_ALIGN_TOP_MID, 0, 22);
    lv_timer_create(link_timer_cb, 1000, NULL);
    render_dots();
}

static void tile_changed_cb(lv_event_t *e)
{
    lv_obj_t *tile = lv_tileview_get_tile_active(s_tv);
    if (s_in_queue != (tile == s_queue_tile)) {
        s_in_queue = tile == s_queue_tile;
        haptic_play(HAPTIC_TICK);
    }
    for (int i = 0; i < PAGE_COUNT; i++) {
        if (lv_obj_get_child(s_tv, i) == tile) {
            if (i != s_page) {
                if (i == PG_INBOX) s_unread = 0;
                haptic_play(HAPTIC_TICK);
                page_switched(s_page, i);
            }
            break;
        }
    }
}

// Bookkeeping when the visible page changes (swipe or go_page).
static void page_switched(int from, int to)
{
    s_page = to;
    render_dots();
    if (from == PG_THEME && !s_pv_open) theme_cancel(true);   // swiped away without Apply
    if (to == PG_THEME) {
        s_th_focus = theme_active_entry();
        theme_page_refresh();
        if (!s_th.hint_done) {
            s_th.hint_done = 1;
            theme_store_save();
        }
    }
    proto_sendf("page", "\"name\":\"%s\"", PAGE_NAMES[to]);
}

// First boots: point at the new Theme page until it has been opened once.
static void theme_hint_cb(lv_timer_t *t)
{
    if (!s_th.hint_done && s_page == PG_HOME && !s_game_on)
        toast_show_ms("Themes", "New page left of Home: swipe right", C_ACCENT, 4000);
}

// Boot animation is gone: the home page fades in under it.
static void boot_done(void) { lv_obj_set_style_opa(s_tv, 0, 0); anim_run(s_tv, anim_opa_cb, 0, 255, 300, lv_anim_path_ease_out, NULL); }

static void backlight_on_cb(lv_timer_t *t) { display_backlight_on(); }

void ui_init(lv_display_t *disp)
{
    palette_load();
    lvgl_port_lock(0);
    lv_obj_t *scr = lv_screen_active();
    lv_obj_set_style_bg_color(scr, C_BG, 0);
    lv_obj_set_style_text_color(scr, C_TEXT, 0);

    s_tv = lv_tileview_create(scr);
    lv_obj_set_size(s_tv, LCD_H_RES, LCD_V_RES);
    lv_obj_set_style_bg_color(s_tv, C_BG, 0);
    lv_obj_set_scrollbar_mode(s_tv, LV_SCROLLBAR_MODE_OFF);
    lv_obj_t *pages[PAGE_COUNT];
    for (int i = 0; i < PAGE_COUNT; i++) {
        lv_dir_t dir = i == PG_THEME ? LV_DIR_RIGHT : i == PG_HOME ? (LV_DIR_HOR | LV_DIR_BOTTOM)
                     : i == PAGE_COUNT - 1 ? LV_DIR_LEFT : LV_DIR_HOR;
        pages[i] = lv_tileview_add_tile(s_tv, i, 0, dir);
        lv_obj_remove_flag(pages[i], LV_OBJ_FLAG_SCROLLABLE);
    }
    s_queue_tile = lv_tileview_add_tile(s_tv, PG_HOME, 1, LV_DIR_TOP);
    lv_obj_remove_flag(s_queue_tile, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_add_event_cb(s_tv, tile_changed_cb, LV_EVENT_VALUE_CHANGED, NULL);

    build_theme(pages[PG_THEME]);
    build_home(pages[PG_HOME]);
    build_system(pages[PG_SYSTEM]);
    build_keys(pages[PG_KEYS]);
    build_inbox(pages[PG_INBOX]);
    build_claude(pages[PG_CLAUDE]);
    build_bt(pages[PG_BT]);
    build_queue(s_queue_tile);
    build_idle();
    build_chrome();
    build_game();
    build_use_auto();
    build_toast();
    build_overlay();
    build_preview();
    s_fade = lv_obj_create(lv_layer_sys());   // black dip for theme changes, above everything
    lv_obj_remove_style_all(s_fade);
    lv_obj_set_size(s_fade, LCD_H_RES, LCD_V_RES);
    lv_obj_set_style_bg_color(s_fade, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(s_fade, LV_OPA_COVER, 0);
    lv_obj_remove_flag(s_fade, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(s_fade, LV_OBJ_FLAG_HIDDEN);
    s_page = PG_HOME;
    lv_tileview_set_tile_by_index(s_tv, PG_HOME, 0, LV_ANIM_OFF);
    render_dots();
    lv_timer_t *hint = lv_timer_create(theme_hint_cb, 3500, NULL);
    lv_timer_set_repeat_count(hint, 1);
    sleep_gesture_init();
    boot_anim_start(-1, boot_done);
    lv_timer_t *bl = lv_timer_create(backlight_on_cb, 250, NULL);   // first frame is flushed by then
    lv_timer_set_repeat_count(bl, 1);
    s_ui_ready = true;
    lvgl_port_unlock();
    (void)disp;
}

// ---------- input: knob ----------
// Optimistic local update, the host applies it and echoes the real value.
static void knob_volume(int steps)
{
    s_muted = false;
    s_vol = LV_CLAMP(0, s_vol + steps * 2, 100);
    s_vol_local_until = esp_timer_get_time() + 400000;
    home_render_volume();
    proto_sendf("enc", "\"page\":\"home\",\"d\":%d,\"vol\":%d", steps, s_vol);
}

void ui_on_knob(int steps)
{
    if (!s_ui_ready) return;
    lvgl_port_lock(0);
    if (s_idle_on) {   // first turn only wakes the screen
        idle_wake();
        lvgl_port_unlock();
        return;
    }
    lv_display_trigger_activity(NULL);
    game_relight();
    if (!steps) {   // debug "wake only": must not touch the volume or brightness
        lvgl_port_unlock();
        return;
    }
    if (s_ov && !lv_obj_has_flag(s_ov, LV_OBJ_FLAG_HIDDEN)) {
        if (ASK_FOCUS) { lvgl_port_unlock(); return; }
        s_choice = ((s_choice + steps) % 3 + 3) % 3;
        ov_render_choice();
        haptic_play(HAPTIC_TICK);
        lvgl_port_unlock();
        return;
    }
    if (s_pv_open) {   // full theme preview: next / previous theme
        theme_focus_step(steps);
        pv_wake_buttons();
        haptic_play(HAPTIC_TICK);
        lvgl_port_unlock();
        return;
    }
    if (s_game_up) {   // game face: always the volume
        s_game_turning = true;
        lv_timer_reset(s_game_vol_timer);
        lv_timer_resume(s_game_vol_timer);
        knob_volume(steps);
        haptic_play(HAPTIC_TICK);
        lvgl_port_unlock();
        return;
    }
    if (s_in_queue) {   // queue tile: the knob moves the highlight
        if (!s_queue_empty) list_focus_move(s_queue_list, &s_queue_focus, steps);
        haptic_play(HAPTIC_TICK);
        lvgl_port_unlock();
        return;
    }
    switch (s_page) {
    case PG_HOME:
        knob_volume(steps);
        break;
    case PG_THEME:
        theme_focus_step(steps);
        break;
    case PG_SYSTEM: {
        display_set_brightness(display_get_brightness() + steps * 5);
        lv_label_set_text_fmt(s_bright_lbl, LV_SYMBOL_EYE_OPEN "  %d%%", display_get_brightness());
        lv_obj_remove_flag(s_bright_lbl, LV_OBJ_FLAG_HIDDEN);
        lv_timer_reset(s_bright_timer);
        lv_timer_resume(s_bright_timer);
        break;
    }
    case PG_KEYS:
        keys_focus(s_key_focus + steps);
        break;
    case PG_INBOX:
        if (!s_inbox_empty) list_focus_move(s_inbox_list, &s_inbox_focus, steps);
        break;
    case PG_BT:
        if (!s_bt_empty) list_focus_move(s_bt_list, &s_bt_focus, steps);
        break;
    case PG_CLAUDE:
        if (!s_claude_empty) {
            list_focus_move(s_claude_list, &s_sess_focus, steps);
            ctx_render();
        }
        break;
    }
    if (s_page != PG_SYSTEM || (display_get_brightness() > 0 && display_get_brightness() < 100)) haptic_play(HAPTIC_TICK);
    lvgl_port_unlock();
}

// ---------- input: host messages ----------
static void on_state(const cJSON *m)
{
    if (json_has(m, "vol") && esp_timer_get_time() > s_vol_local_until) s_vol = json_int(m, "vol", s_vol);
    if (json_has(m, "muted")) s_muted = cJSON_IsTrue(cJSON_GetObjectItem(m, "muted"));
    home_render_volume();
    if (json_has(m, "time")) {
        snprintf(s_time_str, sizeof(s_time_str), "%s", json_str(m, "time", "--:--"));
        lv_label_set_text(s_time_lbl, s_time_str);
    }
    if (json_has(m, "date")) snprintf(s_date_str, sizeof(s_date_str), "%s", json_str(m, "date", ""));
    if (json_has(m, "title")) snprintf(s_track, sizeof(s_track), "%s", json_str(m, "title", ""));
    if (json_has(m, "artist")) snprintf(s_artist_str, sizeof(s_artist_str), "%s", json_str(m, "artist", ""));
    if (json_has(m, "title")) {
        const char *t = json_str(m, "title", "");
        lv_label_set_text(s_title_lbl, *t ? t : "Nothing playing");
    }
    if (json_has(m, "artist")) lv_label_set_text(s_artist_lbl, json_str(m, "artist", ""));
    if (json_has(m, "playing"))
        lv_label_set_text(s_play_btn_lbl, cJSON_IsTrue(cJSON_GetObjectItem(m, "playing")) ? LV_SYMBOL_PAUSE : LV_SYMBOL_PLAY);
    if (json_has(m, "playing")) s_playing = cJSON_IsTrue(cJSON_GetObjectItem(m, "playing"));
    game_render_media();
}

static void on_stats(const cJSON *m)
{
    const cJSON *g = cJSON_GetObjectItem(m, "gauges");
    int i = 0;
    const cJSON *it;
    cJSON_ArrayForEach(it, g)
    {
        if (i >= GAUGES) break;
        int v = json_int(it, "v", 0);
        lv_arc_set_value(s_g_arc[i], v);
        lv_label_set_text_fmt(s_g_lbl[i], "%s %d%%", json_str(it, "l", "?"), v);
        if (i == 0) {
            cat_set_cpu(v);
            s_cpu = v;
        }
        i++;
    }
    if (json_has(m, "net")) {
        lv_label_set_text(s_net_lbl, json_str(m, "net", ""));
    }
    int fps = json_has(m, "fps") ? json_int(m, "fps", 0) : 0;
    s_fps = fps;
    if (fps > 0) {
        lv_label_set_text_fmt(s_fps_lbl, "%d", fps);
        lv_obj_remove_flag(s_fps_lbl, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(s_fps_unit, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(s_cat, LV_OBJ_FLAG_HIDDEN);
    } else {
        lv_obj_add_flag(s_fps_lbl, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(s_fps_unit, LV_OBJ_FLAG_HIDDEN);
        lv_obj_remove_flag(s_cat, LV_OBJ_FLAG_HIDDEN);
    }
    idle_refresh();
}

static void on_keys(const cJSON *m)
{
    const cJSON *items = cJSON_GetObjectItem(m, "items");
    const char *ids[MAX_KEYS], *syms[MAX_KEYS], *labels[MAX_KEYS];
    int n = 0;
    const cJSON *it;
    cJSON_ArrayForEach(it, items)
    {
        if (n >= MAX_KEYS) break;
        ids[n] = json_str(it, "id", "?");
        syms[n] = json_str(it, "icon", "");
        labels[n] = json_str(it, "label", ids[n]);
        n++;
    }
    if (n) keys_set(n, ids, syms, labels);
}

static void on_ask(const cJSON *m)
{
    const char *id = json_str(m, "id", NULL);
    if (!id || ask_find(id) >= 0) return;
    if (s_ask_count >= ASK_QUEUE) return;   // host times out and falls back to terminal
    ask_t *a = &s_asks[s_ask_count++];
    memset(a, 0, sizeof(*a));
    snprintf(a->id, sizeof(a->id), "%s", id);
    snprintf(a->tool, sizeof(a->tool), "%s", json_str(m, "tool", "Tool"));
    snprintf(a->detail, sizeof(a->detail), "%s", json_str(m, "detail", ""));
    snprintf(a->project, sizeof(a->project), "%s", json_str(m, "project", ""));
    a->focus = json_int(m, "focus", 0) != 0;
    a->timeout_s = json_int(m, "timeout", 60);
    if (a->timeout_s < 5) a->timeout_s = 5;
    a->deadline_us = esp_timer_get_time() + (int64_t)a->timeout_s * 1000000;
    idle_wake();
    haptic_play(HAPTIC_ALERT);
    display_set_brightness(display_get_brightness() < 40 ? 60 : display_get_brightness());
    if (s_ask_count == 1) ov_show_current();
    else {
        lv_label_set_text_fmt(s_ov_queue, "+%d waiting", s_ask_count - 1);
        lv_obj_remove_flag(s_ov_queue, LV_OBJ_FLAG_HIDDEN);
    }
}

static void on_dismiss(const cJSON *m)
{
    int idx = ask_find(json_str(m, "id", ""));
    if (idx < 0) return;
    const char *why = json_str(m, "reason", "Answered elsewhere");
    claude_add_event(why, s_asks[idx].tool, C_DIM);
    ask_remove(idx);
    if (idx == 0) ov_show_current();
    else if (s_ask_count > 1) lv_label_set_text_fmt(s_ov_queue, "+%d waiting", s_ask_count - 1);
    else lv_obj_add_flag(s_ov_queue, LV_OBJ_FLAG_HIDDEN);
}

static void on_notify(const cJSON *m)
{
    const char *title = json_str(m, "title", "Claude");
    const char *body = json_str(m, "body", "");
    const char *kind = json_str(m, "kind", "info");
    lv_color_t c = strcmp(kind, "done") == 0 ? C_GREEN : strcmp(kind, "attention") == 0 ? C_AMBER : C_CLAUDE;
    lv_obj_t *row = claude_add_event(title, body, c);
    if (row) lv_obj_set_user_data(row, (void *)(intptr_t)json_int(m, "id", 0));   // msg_gone takes it back
    if (!json_has(m, "silent")) {
        toast_show(title, body, c);
        haptic_play(HAPTIC_NOTIFY);
    }
}

// ---------- album art (RX task fills the buffer without the LVGL lock; swap happens under the lock) ----------
static void art_begin(const cJSON *m)
{
    if (!s_art_fb[0]) {
        for (int i = 0; i < 2; i++) s_art_fb[i] = heap_caps_malloc(ART_BYTES, MALLOC_CAP_SPIRAM);
        if (!s_art_fb[0] || !s_art_fb[1]) {
            ESP_LOGE(TAG, "album art: out of PSRAM");
            return;
        }
    }
    if (json_int(m, "w", 0) != ART_DST || json_int(m, "h", 0) != ART_DST) {
        s_art_id[0] = 0;
        return;
    }
    // The back buffer is about to be overwritten: it may still be showing in an unfinished cross-fade.
    lvgl_port_lock(0);
    if (lv_anim_delete(s_art_top, anim_img_opa_cb)) art_xfade_done(NULL);
    if (s_idle_art_top && lv_anim_delete(s_idle_art_top, anim_img_opa_cb)) idle_art_xfade_done(NULL);
    lvgl_port_unlock();
    snprintf(s_art_id, sizeof(s_art_id), "%s", json_str(m, "id", ""));
    s_art_got = 0;
}

static void art_chunk(const cJSON *m)
{
    if (!s_art_fb[0] || !s_art_id[0] || strcmp(s_art_id, json_str(m, "id", "")) != 0) return;
    int off = json_int(m, "o", -1);
    const char *d = json_str(m, "d", NULL);
    if (off < 0 || (size_t)off >= ART_BYTES || !d) return;
    uint8_t *back = (uint8_t *)s_art_fb[s_art_front ^ 1];
    size_t n = 0;
    if (mbedtls_base64_decode(back + off, ART_BYTES - (size_t)off, &n, (const unsigned char *)d, strlen(d)) == 0)
        s_art_got += n;
}

static void art_end(const cJSON *m)
{
    if (!s_art_fb[0] || !s_art_id[0] || strcmp(s_art_id, json_str(m, "id", "")) != 0) return;
    if (s_art_got != ART_BYTES) {
        ESP_LOGW(TAG, "album art incomplete (%u bytes)", (unsigned)s_art_got);
        proto_sendf("art_retry", "\"id\":\"%s\"", s_art_id);   // host sends the cover again
        return;
    }
    lvgl_port_lock(0);
    s_art_front ^= 1;
    s_art_dsc[s_art_front] = (lv_image_dsc_t){
        .header = { .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_RGB565, .w = ART_DST, .h = ART_DST,
                    .stride = ART_DST * 2 },
        .data_size = ART_BYTES,
        .data = (const uint8_t *)s_art_fb[s_art_front],
    };
    bool was_hidden = lv_obj_has_flag(s_art_img, LV_OBJ_FLAG_HIDDEN);
    home_art_colors(true);
    if (s_idle_art) {   // sleeping on the media face: fade the new cover in there too
        lv_image_set_src(s_idle_art_top, &s_art_dsc[s_art_front]);
        lv_obj_set_style_image_opa(s_idle_art_top, LV_OPA_TRANSP, 0);
        lv_obj_remove_flag(s_idle_art_top, LV_OBJ_FLAG_HIDDEN);
        anim_run(s_idle_art_top, anim_img_opa_cb, LV_OPA_TRANSP, LV_OPA_COVER, 900, lv_anim_path_ease_in_out,
                 idle_art_xfade_done);
    }
    if (was_hidden || s_page != PG_HOME) {
        lv_image_set_src(s_art_img, &s_art_dsc[s_art_front]);
        lv_obj_remove_flag(s_art_img, LV_OBJ_FLAG_HIDDEN);
        if (was_hidden && s_page == PG_HOME) art_fade_in();
        lv_obj_invalidate(s_art_img);
    } else {
        // Track change on screen: the new cover fades in over the old one.
        lv_image_set_src(s_art_top, &s_art_dsc[s_art_front]);
        lv_obj_set_style_image_opa(s_art_top, LV_OPA_TRANSP, 0);
        lv_obj_remove_flag(s_art_top, LV_OBJ_FLAG_HIDDEN);
        anim_run(s_art_top, anim_img_opa_cb, LV_OPA_TRANSP, LV_OPA_COVER, 700, lv_anim_path_ease_in_out,
                 art_xfade_done);
    }
    lvgl_port_unlock();
}

// Debug: render the active screen + top layer into RGB565 and stream it to the host ("knobpilot snap").
static void snap_send(void)
{
    lvgl_port_lock(0);
    lv_draw_buf_t *buf = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_RGB565);
    lv_draw_buf_t *top = lv_snapshot_take(lv_layer_top(), LV_COLOR_FORMAT_ARGB8888);
    if (buf && top) {
        // Composite the top layer (toasts, overlay, dots) over the screen.
        uint16_t *dst = (uint16_t *)buf->data;
        for (uint32_t y = 0; y < buf->header.h; y++) {
            const uint8_t *src = top->data + y * top->header.stride;
            uint16_t *row = (uint16_t *)((uint8_t *)dst + y * buf->header.stride);
            for (uint32_t x = 0; x < buf->header.w; x++) {
                uint8_t b = src[x * 4], g = src[x * 4 + 1], r = src[x * 4 + 2], a = src[x * 4 + 3];
                if (!a) continue;
                uint16_t p = row[x];
                uint8_t pr = (p >> 8) & 0xF8, pg = (p >> 3) & 0xFC, pb = (p << 3) & 0xF8;
                r = (r * a + pr * (255 - a)) / 255;
                g = (g * a + pg * (255 - a)) / 255;
                b = (b * a + pb * (255 - a)) / 255;
                row[x] = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
            }
        }
    }
    if (top) lv_draw_buf_destroy(top);
    lvgl_port_unlock();
    if (!buf) {
        proto_sendf("snap_end", "\"ok\":false");
        return;
    }
    uint32_t w = buf->header.w, h = buf->header.h, stride = buf->header.stride;
    proto_sendf("snap_begin", "\"w\":%u,\"h\":%u", (unsigned)w, (unsigned)h);
    static unsigned char b64[3300];
    const size_t chunk = 2400;
    size_t total = (size_t)w * 2 * h;
    uint8_t *packed = (stride == w * 2) ? buf->data : NULL;
    for (size_t off = 0; off < total; off += chunk) {
        size_t n = total - off < chunk ? total - off : chunk;
        static uint8_t tmp[2400];
        const uint8_t *src;
        if (packed) {
            src = packed + off;
        } else {
            for (size_t i = 0; i < n; i++) {
                size_t lin = off + i;
                tmp[i] = buf->data[(lin / (w * 2)) * stride + lin % (w * 2)];
            }
            src = tmp;
        }
        size_t olen = 0;
        mbedtls_base64_encode(b64, sizeof(b64), &olen, src, n);
        b64[olen] = 0;
        cJSON *o = cJSON_CreateObject();
        cJSON_AddStringToObject(o, "t", "snap");
        cJSON_AddNumberToObject(o, "o", (double)off);
        cJSON_AddStringToObject(o, "d", (const char *)b64);
        proto_send(o);
    }
    lv_draw_buf_destroy(buf);
    proto_sendf("snap_end", "\"ok\":true");
}

// App notification mirrored from macOS Notification Center.
// {"t":"msg_gone","ids":[..]}: notifications dismissed on the computer leave the Inbox too.
static void on_msg_gone(const cJSON *m)
{
    const cJSON *ids = cJSON_GetObjectItem(m, "ids"), *id;
    int removed = 0;
    cJSON_ArrayForEach(id, ids)
    {
        if (!cJSON_IsNumber(id) || id->valueint == 0) continue;
        for (int i = (int)lv_obj_get_child_count(s_inbox_list) - 1; i >= 0; i--) {
            lv_obj_t *row = lv_obj_get_child(s_inbox_list, i);
            if ((intptr_t)lv_obj_get_user_data(row) != id->valueint) continue;
            if (s_inbox_focus >= 0 && i <= s_inbox_focus) s_inbox_focus--;
            lv_obj_delete(row);
            removed++;
        }
    }
    if (!removed) return;
    s_unread = s_unread > removed ? s_unread - removed : 0;
    if (s_inbox_focus >= 0) {
        lv_obj_t *f = lv_obj_get_child(s_inbox_list, s_inbox_focus);
        if (f) focus_mark(f, true);
        else s_inbox_focus = -1;
    }
    if (lv_obj_get_child_count(s_inbox_list) == 0)
        s_inbox_empty = label(s_inbox_list, &kp_font_14, C_DIM, "No messages yet");
    idle_refresh();
}

static void on_app_msg(const cJSON *m)
{
    const char *app = json_str(m, "app", "App");
    const char *title = json_str(m, "title", "");
    const char *body = json_str(m, "body", "");
    const char *col = json_str(m, "color", "6AA8FF");
    lv_color_t c = lv_color_hex((uint32_t)strtoul(col, NULL, 16));
    char head[96];
    snprintf(head, sizeof(head), "%s%s%s", app, *title ? " · " : "", title);
    if (s_idle_on) idle_relight();
    lv_obj_t *row = feed_add(s_inbox_list, &s_inbox_empty, head, body, c);
    // Host id (Notification Center record / D-Bus id) lets "msg_gone" remove it when cleared on the computer.
    lv_obj_set_user_data(row, (void *)(intptr_t)json_int(m, "id", 0));
    bool unseen = s_page != PG_INBOX || s_idle_on || s_game_up;
    if (unseen) s_unread++;
    if (json_has(m, "silent")) return;
    haptic_play(HAPTIC_NOTIFY);
    // Looking at the Inbox already: the new row at the top is the notification, no toast on top of it.
    if (unseen) toast_show(head, body, c);
}

void ui_on_host_msg(const cJSON *m)
{
    const char *t = json_str(m, "t", "");
    if (strcmp(t, "hello") == 0) {
        proto_sendf("hello", "\"fw\":\"%s\",\"bat_mv\":%d,\"page\":\"%s\"", KNOBPILOT_FW_VERSION, battery_mv(),
                    PAGE_NAMES[s_page]);
        theme_send_mode();
        return;
    }
    if (strcmp(t, "ping") == 0) {
        proto_sendf("pong", "\"bat_mv\":%d", battery_mv());
        return;
    }
    if (!s_ui_ready) return;
    if (strcmp(t, "art") == 0) { art_chunk(m); return; }
    if (strcmp(t, "art_begin") == 0) { art_begin(m); return; }
    if (strcmp(t, "art_end") == 0) { art_end(m); return; }
    if (strcmp(t, "snap") == 0) { snap_send(); return; }
    if (strcmp(t, "knob") == 0) { ui_on_knob(json_int(m, "d", 1)); return; }   // debug: simulate rotation
    if (strcmp(t, "goto") == 0) {                                                // debug: switch page
        const char *name = json_str(m, "page", "");
        lvgl_port_lock(0);
        if (s_pv_open) pv_close();
        if (strcmp(name, "game") == 0) {
            if (s_game_on) game_open();
        } else if (strcmp(name, "preview") == 0) {   // full-size theme preview
            game_drop();
            go_page(PG_THEME, false);
            pv_open();
            if (json_int(m, "target", 0) == 1) {   // debug: the Game face instead of Home
                s_pv_target = 1;
                pv_show_target();
            }
        } else if (strcmp(name, "queue") == 0) {
            go_page(PG_HOME, true);
            game_drop();
        } else {
            for (int i = 0; i < PAGE_COUNT; i++) {
                if (strcmp(name, PAGE_NAMES[i]) != 0) continue;
                go_page(i, false);
                game_drop();
            }
        }
        lvgl_port_unlock();
        return;
    }
    if (strcmp(t, "boot") == 0) {                                                // debug: replay boot animation n
        lvgl_port_lock(0);
        boot_anim_start(json_int(m, "n", -1), NULL);
        lvgl_port_unlock();
        return;
    }
    if (strcmp(t, "haptic") == 0) {
        haptic_effect((uint8_t)json_int(m, "e", 1));
        return;
    }
    lvgl_port_lock(0);
    if (strcmp(t, "state") == 0) on_state(m);
    else if (strcmp(t, "stats") == 0) on_stats(m);
    else if (strcmp(t, "game") == 0) on_game(m);
    else if (strcmp(t, "theme") == 0) on_theme(m);
    else if (strcmp(t, "theme_pick") == 0) {   // debug: Apply theme entry i (0 = Auto) without touch
        s_th_focus = LV_CLAMP(0, json_int(m, "i", 0), THEME_ENTRIES - 1);
        theme_apply();
    }
    else if (strcmp(t, "keys") == 0) on_keys(m);
    else if (strcmp(t, "ask") == 0) on_ask(m);
    else if (strcmp(t, "dismiss") == 0) on_dismiss(m);
    else if (strcmp(t, "notify") == 0) on_notify(m);
    else if (strcmp(t, "msg") == 0) on_app_msg(m);
    else if (strcmp(t, "msg_gone") == 0) on_msg_gone(m);
    else if (strcmp(t, "bt") == 0) bt_set(cJSON_GetObjectItem(m, "items"));
    else if (strcmp(t, "queue") == 0) queue_set(cJSON_GetObjectItem(m, "items"));
    else if (strcmp(t, "sessions") == 0) {
        sessions_set(cJSON_GetObjectItem(m, "items"));
        idle_refresh();
    }
    else if (strcmp(t, "usage") == 0) {
        s_glob_h5 = json_has(m, "h5") ? json_int(m, "h5", -1) : -1;
        s_glob_d7 = json_has(m, "d7") ? json_int(m, "d7", -1) : -1;
        snprintf(s_glob_r5, sizeof(s_glob_r5), "%s", json_str(m, "r5", ""));
        snprintf(s_glob_r7, sizeof(s_glob_r7), "%s", json_str(m, "r7", ""));
        usage_select();
        idle_refresh();
    }
    else if (strcmp(t, "art_clear") == 0) {
        lv_anim_delete(s_art_top, NULL);
        lv_obj_add_flag(s_art_top, LV_OBJ_FLAG_HIDDEN);
        lv_obj_add_flag(s_art_img, LV_OBJ_FLAG_HIDDEN);
        home_art_colors(false);
    }
    else if (strcmp(t, "inbox") == 0) lv_label_set_text(s_inbox_status, json_str(m, "status", ""));
    else if (strcmp(t, "claude") == 0) {
        snprintf(s_claude_status_str, sizeof(s_claude_status_str), "%s", json_str(m, "status", ""));
        lv_label_set_text(s_claude_status, s_claude_status_str);
    }
    else if (strcmp(t, "idle") == 0) {
        s_idle_ms = (uint32_t)json_int(m, "s", 30) * 1000;
        if (json_has(m, "off")) s_off_ms = (uint32_t)json_int(m, "off", 600) * 1000;
    }
    else if (strcmp(t, "brightness") == 0) display_set_brightness(json_int(m, "v", 80));
    else ESP_LOGD(TAG, "unknown msg %s", t);
    lvgl_port_unlock();
}
