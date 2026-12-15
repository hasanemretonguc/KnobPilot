// Wireless host link (#18). The knob joins the stored Wi-Fi network, listens on TCP 7720 and, while no
// host is connected (and none is on the cable), broadcasts a small UDP beacon on 7721 so the daemon can
// find it without mDNS. A client must pass a mutual HMAC-SHA256 challenge with the key the daemon paired
// over USB before any line reaches the UI: the link carries approval answers, so a stranger on the LAN
// must neither drive the knob nor pose as it.
#include "wifi_link.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "esp_attr.h"
#include "esp_event.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "esp_random.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "mbedtls/md.h"
#include "nvs.h"

#include "ble_link.h"
#include "link_mgr.h"
#include "proto.h"
#include "store.h"

static const char *TAG = "wifi";

#define NVS_NS        "kplink"
#define KEY_LEN       32
#define MAX_HOSTS     8       // computers the knob remembers (link keys), slot 0 = most recently plugged in
#define PROFILE_MAX   3072    // the host settings backup ("profile"), JSON as the daemon sent it
#define LINE_MAX_TCP  4096
#define AUTH_TIMEOUT_S 5
#define IDLE_TIMEOUT_S 20     // host sends something every second or two; silence = dead peer
#define GOT_IP_BIT    BIT0
#define PREAUTH_BIT   0x10000u   // client_task notification flag: the socket passed authenticate() already

#define MAX_NETS      5       // saved networks, slot 0 = most recently added/updated
#define MAX_SCAN_RAW  40      // AP records read from one scan
#define MAX_SCAN_OUT  20      // entries in the "wifi_scan" reply

typedef struct { char ssid[33]; char pass[64]; } net_t;

static EventGroupHandle_t s_ev;
static SemaphoreHandle_t s_mx;                 // guards s_nets / s_nn / s_cur / s_bad
static net_t s_nets[MAX_NETS];
static int s_nn;
static int s_cur = -1;                         // network the station is joined to / joining
static unsigned s_bad;                         // bit i: net i failed since the last successful join
static bool s_started, s_has_creds, s_on_battery = true, s_inited, s_tasks, s_crashed;
static SemaphoreHandle_t s_rmx;               // the radio: held while scanning/joining and while taking it down
static volatile bool s_scan_req;
static uint8_t s_keys[MAX_HOSTS][KEY_LEN];    // every computer it was plugged into: each one may link over Wi-Fi
static int s_nkeys;
// Who each paired computer is (#31), same slots as s_keys: shown on the knob and kept on the TF card.
typedef struct { char name[32]; char os[8]; } host_meta_t;
static host_meta_t s_meta[MAX_HOSTS];
static char s_order[8] = "auto";   // link order (#31): auto (Wi-Fi first) / wifi / ble
static uint32_t s_gen;             // bumped on every save, in NVS and on the card: the newer copy wins at boot
#define s_has_key (s_nkeys > 0)
static char s_id[16];
static volatile int s_client = -1;     // socket being served (authenticating or linked)
static volatile bool s_linked;
static esp_timer_handle_t s_retry;
static esp_netif_t *s_netif;
static TaskHandle_t s_cli_task, s_conn_task;
static bool s_nomem;   // gave up: the radio would starve the display
#define MIN_DMA_FREE (28 * 1024)   // 3 queued 8.6 KB display chunks (measured: radio up leaves ~35 KB)

static void ensure_sync(void)
{
    if (!s_ev) s_ev = xEventGroupCreate();
    if (!s_mx) s_mx = xSemaphoreCreateMutex();
    if (!s_rmx) s_rmx = xSemaphoreCreateMutex();
}

// ---------- NVS ----------
// Networks live in keys s0..s4 / p0..p4 (slot order = priority order). The older single network
// ("ssid"/"pass") is moved into slot 0 on the first boot of this firmware.
static void nets_save_locked(nvs_handle_t h)
{
    char k[4];
    for (int i = 0; i < MAX_NETS; i++) {
        snprintf(k, sizeof(k), "s%d", i);
        if (i < s_nn) nvs_set_str(h, k, s_nets[i].ssid); else nvs_erase_key(h, k);
        snprintf(k, sizeof(k), "p%d", i);
        if (i < s_nn) nvs_set_str(h, k, s_nets[i].pass); else nvs_erase_key(h, k);
    }
    nvs_commit(h);
}

static void load_settings(void)
{
    nvs_handle_t h;
    s_nn = 0;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
    char k[4];
    for (int i = 0; i < MAX_NETS; i++) {
        size_t l = sizeof(s_nets[0].ssid);
        snprintf(k, sizeof(k), "s%d", i);
        if (nvs_get_str(h, k, s_nets[s_nn].ssid, &l) != ESP_OK || !s_nets[s_nn].ssid[0]) continue;
        l = sizeof(s_nets[0].pass);
        snprintf(k, sizeof(k), "p%d", i);
        if (nvs_get_str(h, k, s_nets[s_nn].pass, &l) != ESP_OK) s_nets[s_nn].pass[0] = 0;
        s_nn++;
    }
    if (s_nn == 0) {
        size_t sl = sizeof(s_nets[0].ssid), pl = sizeof(s_nets[0].pass);
        if (nvs_get_str(h, "ssid", s_nets[0].ssid, &sl) == ESP_OK && s_nets[0].ssid[0]) {
            if (nvs_get_str(h, "pass", s_nets[0].pass, &pl) != ESP_OK) s_nets[0].pass[0] = 0;
            s_nn = 1;
            nets_save_locked(h);
            nvs_erase_key(h, "ssid");
            nvs_erase_key(h, "pass");
            nvs_commit(h);
            ESP_LOGI(TAG, "migrated the stored network \"%s\" to slot 0", s_nets[0].ssid);
        }
    }
    size_t kl = sizeof(s_keys);
    if (nvs_get_blob(h, "keys", s_keys, &kl) == ESP_OK && kl % KEY_LEN == 0) {
        s_nkeys = (int)(kl / KEY_LEN);
    } else {
        kl = KEY_LEN;   // older firmware kept one key: it becomes slot 0
        s_nkeys = nvs_get_blob(h, "key", s_keys[0], &kl) == ESP_OK && kl == KEY_LEN ? 1 : 0;
    }
    size_t ml = sizeof(s_meta);
    if (nvs_get_blob(h, "meta", s_meta, &ml) != ESP_OK || ml != sizeof(s_meta)) memset(s_meta, 0, sizeof(s_meta));
    size_t ol = sizeof(s_order);
    if (nvs_get_str(h, "order", s_order, &ol) != ESP_OK) snprintf(s_order, sizeof(s_order), "auto");
    if (nvs_get_u32(h, "gen", &s_gen) != ESP_OK) s_gen = 0;
    ESP_LOGI(TAG, "%d paired computer(s)", s_nkeys);
    nvs_close(h);
    ESP_LOGI(TAG, "%d saved network(s)", s_nn);
}

static void sd_save(void);

// Caller holds s_mx. Persists networks, keys, who the computers are and the link order: NVS always,
// the TF card too when there is one. False when NVS is unavailable.
static bool nets_persist(void)
{
    nvs_handle_t h;
    if (nvs_open(NVS_NS, NVS_READWRITE, &h) != ESP_OK) return false;
    nets_save_locked(h);
    if (s_nkeys) nvs_set_blob(h, "keys", s_keys, (size_t)s_nkeys * KEY_LEN);
    else nvs_erase_key(h, "keys");
    nvs_erase_key(h, "key");
    nvs_set_blob(h, "meta", s_meta, sizeof(s_meta));
    nvs_set_str(h, "order", s_order);
    nvs_set_u32(h, "gen", ++s_gen);
    nvs_commit(h);
    nvs_close(h);
    sd_save();
    return true;
}

// ---------- TF card record (#31) ----------
// /sd/knobpilot/link.json: readable names, sealed secrets (store.c). Written on every change, so a
// computer that plugs in once is on the card at once, no restart and no firmware change.
static void sd_save(void)
{
    if (!store_sd_ok()) return;
    char sealed[4 + 2 * (12 + 16 + 64) + 1];
    cJSON *r = cJSON_CreateObject();
    cJSON_AddNumberToObject(r, "v", 1);
    cJSON_AddStringToObject(r, "knob", s_id);
    cJSON_AddStringToObject(r, "order", s_order);
    cJSON_AddNumberToObject(r, "gen", s_gen);
    // Proof that this knob wrote it, even with no network or computer in it: its id, sealed.
    if (store_seal(s_id, strlen(s_id), sealed, sizeof(sealed))) cJSON_AddStringToObject(r, "seal", sealed);
    cJSON *nets = cJSON_AddArrayToObject(r, "nets");
    for (int i = 0; i < s_nn; i++) {
        cJSON *e = cJSON_CreateObject();
        cJSON_AddStringToObject(e, "ssid", s_nets[i].ssid);
        if (store_seal(s_nets[i].pass, strlen(s_nets[i].pass), sealed, sizeof(sealed)))
            cJSON_AddStringToObject(e, "pass", sealed);
        cJSON_AddItemToArray(nets, e);
    }
    cJSON *hosts = cJSON_AddArrayToObject(r, "hosts");
    for (int i = 0; i < s_nkeys; i++) {
        cJSON *e = cJSON_CreateObject();
        cJSON_AddStringToObject(e, "name", s_meta[i].name);
        cJSON_AddStringToObject(e, "os", s_meta[i].os);
        if (store_seal(s_keys[i], KEY_LEN, sealed, sizeof(sealed))) cJSON_AddStringToObject(e, "key", sealed);
        cJSON_AddItemToArray(hosts, e);
    }
    cJSON_AddStringToObject(r, "note", "Passwords and keys are sealed to this knob; the card alone cannot open them.");
    store_save(r);
    cJSON_Delete(r);
}

// The card wins when it holds a record this knob sealed: it is the copy that travels. A card from another
// knob (secrets do not open) or without a record gets this knob's NVS data written to it.
static void sd_load(void)
{
    if (!store_sd_ok()) return;
    cJSON *r = store_load();
    net_t *nets = calloc(MAX_NETS, sizeof(net_t));
    uint8_t (*keys)[KEY_LEN] = calloc(MAX_HOSTS, KEY_LEN);
    host_meta_t *meta = calloc(MAX_HOSTS, sizeof(host_meta_t));
    int nn = 0, nk = 0;
    bool ok = r && nets && keys && meta && cJSON_GetNumberValue(cJSON_GetObjectItem(r, "v")) == 1;
    char seal[16] = "";
    int sl = ok ? store_open(cJSON_GetStringValue(cJSON_GetObjectItem(r, "seal")), seal, sizeof(seal) - 1) : -1;
    if (sl >= 0) seal[sl] = 0;
    const char *knob = r ? cJSON_GetStringValue(cJSON_GetObjectItem(r, "knob")) : NULL;
    bool mine = ok && sl > 0 && strcmp(seal, s_id) == 0 && knob && strcmp(knob, s_id) == 0;
    double gen = mine ? cJSON_GetNumberValue(cJSON_GetObjectItem(r, "gen")) : 0;
    uint32_t nvs_gen = s_gen;
    bool newer = mine && gen >= (double)s_gen;   // changes made while the card was out stay (NVS is newer)
    ok = newer;
    const cJSON *e;
    const cJSON *jn = ok ? cJSON_GetObjectItem(r, "nets") : NULL, *jh = ok ? cJSON_GetObjectItem(r, "hosts") : NULL;
    cJSON_ArrayForEach(e, jn) {
        const char *ssid = cJSON_GetStringValue(cJSON_GetObjectItem(e, "ssid"));
        if (nn >= MAX_NETS || !ssid || !ssid[0] || strlen(ssid) > 32) continue;
        int pl = store_open(cJSON_GetStringValue(cJSON_GetObjectItem(e, "pass")), nets[nn].pass, 63);
        if (pl < 0) { ok = false; break; }
        nets[nn].pass[pl] = 0;
        snprintf(nets[nn].ssid, sizeof(nets[nn].ssid), "%s", ssid);
        nn++;
    }
    if (!ok) jh = NULL;   // a net that did not open: foreign card
    cJSON_ArrayForEach(e, jh) {
        if (nk >= MAX_HOSTS) break;
        if (store_open(cJSON_GetStringValue(cJSON_GetObjectItem(e, "key")), keys[nk], KEY_LEN) != KEY_LEN) {
            ok = false;
            break;
        }
        snprintf(meta[nk].name, sizeof(meta[nk].name), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(e, "name")) ?: "");
        snprintf(meta[nk].os, sizeof(meta[nk].os), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(e, "os")) ?: "");
        nk++;
    }
    const char *order = ok ? cJSON_GetStringValue(cJSON_GetObjectItem(r, "order")) : NULL;
    if (ok) {
        s_gen = (uint32_t)gen;
        memcpy(s_nets, nets, sizeof(net_t) * MAX_NETS);
        s_nn = nn;
        memcpy(s_keys, keys, (size_t)MAX_HOSTS * KEY_LEN);
        s_nkeys = nk;
        memcpy(s_meta, meta, sizeof(host_meta_t) * MAX_HOSTS);
        if (order && link_order_valid(order)) snprintf(s_order, sizeof(s_order), "%s", order);
        char who[96] = "";
        for (int i = 0, n = 0; i < s_nkeys && n < (int)sizeof(who) - 2; i++)
            n += snprintf(who + n, sizeof(who) - n, "%s%s", i ? ", " : "", s_meta[i].name[0] ? s_meta[i].name : "?");
        ESP_LOGI(TAG, "TF card: %d network(s), %d computer(s) [%s], order %s, save %u (flash %u)", s_nn, s_nkeys,
                 who, s_order, (unsigned)s_gen, (unsigned)nvs_gen);
    } else if (r) {
        if (mine && !newer) ESP_LOGW(TAG, "TF card record is older than the flash (%.0f < %u): rewritten", gen, (unsigned)s_gen);
        else ESP_LOGW(TAG, "TF card record is not this knob's (or damaged): rewritten from NVS");
    }
    free(nets);
    free(keys);
    free(meta);
    cJSON_Delete(r);
    // The same save on both (every boot and wake): nothing to write, spare the flash and the card.
    if (ok && gen == (double)nvs_gen) return;
    xSemaphoreTake(s_mx, portMAX_DELAY);
    nets_persist();   // NVS follows the card; the card gets NVS when it had nothing usable
    xSemaphoreGive(s_mx);
}

// ---------- crypto helpers ----------
static void to_hex(const uint8_t *in, size_t n, char *out)
{
    static const char hx[] = "0123456789abcdef";
    for (size_t i = 0; i < n; i++) {
        out[2 * i] = hx[in[i] >> 4];
        out[2 * i + 1] = hx[in[i] & 15];
    }
    out[2 * n] = 0;
}

static bool from_hex(const char *s, uint8_t *out, size_t n)
{
    if (!s || strlen(s) != 2 * n) return false;
    for (size_t i = 0; i < n; i++) {
        unsigned v;
        if (sscanf(s + 2 * i, "%2x", &v) != 1) return false;
        out[i] = (uint8_t)v;
    }
    return true;
}

// hex(HMAC-SHA256(key, prefix + nonce))
static void hmac_hex(const uint8_t *key, const char *prefix, const char *nonce, char out[65])
{
    char msg[96];
    snprintf(msg, sizeof(msg), "%s%s", prefix, nonce);
    uint8_t mac[32];
    mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), key, KEY_LEN, (const uint8_t *)msg,
                    strlen(msg), mac);
    to_hex(mac, 32, out);
}

static bool eq_const(const char *a, const char *b, size_t n)
{
    if (!a || !b || strlen(a) != n || strlen(b) != n) return false;
    uint8_t d = 0;
    for (size_t i = 0; i < n; i++) d |= (uint8_t)(a[i] ^ b[i]);
    return d == 0;
}

// ---------- Wi-Fi station ----------
// The access point of the last successful join, kept through deep sleep (and a restart): the next boot
// goes straight to it instead of scanning every channel (#29). Garbage after power-on, hence the magic.
#define AP_MAGIC 0x6b704150u
static RTC_NOINIT_ATTR struct { uint32_t magic; char ssid[33]; uint8_t bssid[6]; uint8_t channel; } s_last_ap;
static volatile bool s_fast;      // joining that AP without a scan; a failure falls back to the scan at once
static bool s_fast_used;          // one try per boot
// connect_best() drops the current attempt before starting the next one; that disconnect comes back as an
// event (reason 3/8/36) which must not arm the retry timer, or the timer aborts the new attempt 5 s later
// and a slow network (enterprise-grade APs, roaming) never gets joined.
static volatile int64_t s_self_leave_us;
static int s_fails;               // failed joins since the last success: the first ones retry after 1 s
static int retry_us(void) { return (s_fails++ < 3 ? 1 : 5) * 1000 * 1000; }

static void apply_ps(void);

static void retry_cb(void *arg)
{
    if (s_conn_task) xTaskNotifyGive(s_conn_task);
}

static void on_wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        if (s_conn_task) xTaskNotifyGive(s_conn_task);
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        const wifi_event_sta_disconnected_t *e = data;
        xEventGroupClearBits(s_ev, GOT_IP_BIT);
        apply_ps();
        bool own = esp_timer_get_time() - s_self_leave_us < 1000 * 1000 &&
                   (e->reason == WIFI_REASON_ASSOC_LEAVE || e->reason == WIFI_REASON_AUTH_LEAVE ||
                    e->reason == WIFI_REASON_STA_LEAVING);
        if (own) return;   // our own disconnect before the next attempt
        ESP_LOGW(TAG, "disconnected, reason %d", (int)e->reason);
        // reason 8 = we asked for it (rescan, forget, scan job): the caller reconnects by itself
        if (s_fast && e->reason != WIFI_REASON_ASSOC_LEAVE) {
            s_fast = false;
            s_last_ap.magic = 0;   // the AP moved or is gone
            if (s_conn_task) xTaskNotifyGive(s_conn_task);
        } else if (s_has_creds && e->reason != WIFI_REASON_ASSOC_LEAVE)
            esp_timer_start_once(s_retry, retry_us());   // then back off: no hot loop on battery
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        const ip_event_got_ip_t *e = data;
        ESP_LOGI(TAG, "up, ip " IPSTR, IP2STR(&e->ip_info.ip));
        s_bad = 0;
        s_fails = 0;
        s_fast = false;
        wifi_ap_record_t ap;
        if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) {
            memcpy(s_last_ap.ssid, ap.ssid, sizeof(s_last_ap.ssid));
            memcpy(s_last_ap.bssid, ap.bssid, sizeof(s_last_ap.bssid));
            s_last_ap.channel = ap.primary;
            s_last_ap.magic = AP_MAGIC;
        }
        xEventGroupSetBits(s_ev, GOT_IP_BIT);
        apply_ps();
    }
}

static void apply_ps(void)
{
    // Modem sleep only once joined: dozing through the authentication made busy APs time it out (reason 2).
    bool joined = s_ev && (xEventGroupGetBits(s_ev) & GOT_IP_BIT);
    if (s_started) esp_wifi_set_ps(s_on_battery && joined ? WIFI_PS_MIN_MODEM : WIFI_PS_NONE);
}

static void client_task(void *arg);
static void server_task(void *arg);
static void conn_task(void *arg);

// Netif, event handlers and the retry timer exist once for the life of the firmware.
static void init_once(void)
{
    if (s_inited) return;
    ESP_ERROR_CHECK(esp_netif_init());
    esp_err_t e = esp_event_loop_create_default();
    if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) ESP_ERROR_CHECK(e);
    s_netif = esp_netif_create_default_wifi_sta();
    esp_netif_set_hostname(s_netif, "knobpilot");
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi_event, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi_event, NULL));
    const esp_timer_create_args_t ta = { .callback = retry_cb, .name = "wifi_retry" };
    ESP_ERROR_CHECK(esp_timer_create(&ta, &s_retry));
    s_inited = true;
}

static void radio_down(void)
{
    esp_wifi_stop();
    esp_wifi_deinit();   // stop alone keeps the driver's buffers
}

// Driver init + start with the internal-RAM guard. The display streams its PSRAM frame through internal
// DMA bounce buffers (3 x 11.5 KB queued); if the radio leaves too little, the screen would stop updating.
static bool radio_up(void)
{
    ESP_LOGI(TAG, "before init: internal DMA free %u",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
    init_once();
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    // The radio comes and goes with the Bluetooth switch (#31): a failed start must not abort the firmware.
    esp_err_t e = esp_wifi_init(&cfg);
    if (e == ESP_OK) e = esp_wifi_set_storage(WIFI_STORAGE_RAM);   // our own NVS keys hold the credentials
    if (e == ESP_OK) e = esp_wifi_set_mode(WIFI_MODE_STA);
    if (e == ESP_OK) e = esp_wifi_start();
    if (e != ESP_OK) {
        ESP_LOGE(TAG, "radio start failed: %s", esp_err_to_name(e));
        radio_down();
        return false;
    }
    size_t dma = heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    ESP_LOGI(TAG, "started (internal DMA free %u, largest %u)", (unsigned)dma,
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
    if (dma < MIN_DMA_FREE) {
        ESP_LOGE(TAG, "not enough internal RAM left for the display (%u): Wi-Fi off", (unsigned)dma);
        radio_down();
        s_has_creds = false;
        s_nomem = true;
        return false;
    }
    return true;
}

static void wifi_begin(void)
{
    if (s_nomem || s_started) return;
    xSemaphoreTake(s_rmx, portMAX_DELAY);
    bool up = radio_up();
    if (up) s_started = true;
    xSemaphoreGive(s_rmx);
    if (!up) return;
    apply_ps();
    if (!s_tasks) {   // they outlive a radio switch (#31): they wait for an address / a client again
        s_tasks = true;
        // Stacks in PSRAM: internal RAM is the display's.
        xTaskCreatePinnedToCoreWithCaps(server_task, "wifi_srv", 4096, NULL, 4, NULL, 0, MALLOC_CAP_SPIRAM);
        xTaskCreatePinnedToCoreWithCaps(client_task, "wifi_cli", 4096, NULL, 5, &s_cli_task, 0, MALLOC_CAP_SPIRAM);
        xTaskCreatePinnedToCoreWithCaps(conn_task, "wifi_conn", 4096, NULL, 5, &s_conn_task, 0, MALLOC_CAP_SPIRAM);
    }
    xTaskNotifyGive(s_conn_task);   // STA_START may have fired before the task existed
}

bool wifi_link_usable(void) { return s_has_creds && !s_nomem && !s_crashed; }
bool wifi_link_is_up(void) { return s_started; }
bool wifi_link_linked(void) { return s_started && s_linked; }

void wifi_link_up(void)
{
    if (wifi_link_usable()) wifi_begin();
}

// The radio goes to Bluetooth (#31): drop the host, leave the network, free the driver's RAM.
void wifi_link_down(void)
{
    if (!s_started) return;
    xSemaphoreTake(s_rmx, portMAX_DELAY);   // not in the middle of a scan or a join
    s_started = false;
    esp_timer_stop(s_retry);
    wifi_link_kick();
    for (int i = 0; i < 50 && s_client >= 0; i++) vTaskDelay(pdMS_TO_TICKS(20));
    xEventGroupClearBits(s_ev, GOT_IP_BIT);
    s_self_leave_us = esp_timer_get_time();
    esp_wifi_disconnect();
    radio_down();
    xSemaphoreGive(s_rmx);
    ESP_LOGI(TAG, "radio off (internal DMA free %u)",
             (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
}

// Blocking scan (~2-3 s). Returns the number of records read, 0 on failure.
static int scan_raw(wifi_ap_record_t *ap, int max)
{
    wifi_scan_config_t sc = { 0 };
    if (esp_wifi_scan_start(&sc, true) != ESP_OK) return 0;
    uint16_t n = max;
    if (esp_wifi_scan_get_ap_records(&n, ap) != ESP_OK) return 0;
    return n;
}

// Joins the strongest saved network that is visible; with none visible (or a failed scan) the next one in
// saved order. A network that failed since the last successful join is skipped until all have failed.
static void connect_best(void)
{
    ensure_sync();
    if (!s_has_creds || !s_started) return;
    esp_timer_stop(s_retry);
    s_self_leave_us = esp_timer_get_time();
    esp_wifi_disconnect();
    int fast = -1;
    xSemaphoreTake(s_mx, portMAX_DELAY);
    if (!s_fast_used && s_last_ap.magic == AP_MAGIC && memchr(s_last_ap.ssid, 0, sizeof(s_last_ap.ssid)))
        for (int i = 0; i < s_nn; i++)
            if (strcmp(s_nets[i].ssid, s_last_ap.ssid) == 0) fast = i;
    s_fast_used = true;
    s_fast = fast >= 0;
    xSemaphoreGive(s_mx);
    wifi_ap_record_t *ap = fast < 0 ? heap_caps_malloc(MAX_SCAN_RAW * sizeof(*ap), MALLOC_CAP_SPIRAM) : NULL;
    int na = ap ? scan_raw(ap, MAX_SCAN_RAW) : 0;
    net_t pick;
    xSemaphoreTake(s_mx, portMAX_DELAY);
    if (s_nn == 0) {
        s_cur = -1;
        xSemaphoreGive(s_mx);
        free(ap);
        return;
    }
    unsigned all = (1u << s_nn) - 1;
    if ((s_bad & all) == all) s_bad = 0;
    int best = fast < s_nn ? fast : -1, best_rssi = -1000, first = -1;
    for (int i = 0; fast < 0 && i < s_nn; i++) {
        if (s_bad & (1u << i)) continue;
        if (first < 0) first = i;
        for (int j = 0; j < na; j++)
            if (strcmp((const char *)ap[j].ssid, s_nets[i].ssid) == 0 && ap[j].rssi > best_rssi) {
                best = i;
                best_rssi = ap[j].rssi;
            }
    }
    if (best < 0 && fast < 0) {
        // Every visible saved network failed once: try the strongest visible one again rather than one
        // that is not here at all (a home network at the office only costs a scan and 5 s each time).
        for (int i = 0; i < s_nn; i++)
            for (int j = 0; j < na; j++)
                if (strcmp((const char *)ap[j].ssid, s_nets[i].ssid) == 0 && ap[j].rssi > best_rssi) {
                    best = i;
                    best_rssi = ap[j].rssi;
                }
    }
    if (best < 0) best = first;
    if (best < 0) best = 0;
    if (fast < 0) s_bad |= 1u << best;
    s_cur = best;
    pick = s_nets[best];
    xSemaphoreGive(s_mx);
    free(ap);
    ESP_LOGI(TAG, "joining \"%s\" (%d seen, %s, pass len %d)", pick.ssid, na, fast >= 0 ? "last AP" : best_rssi > -1000 ? "strongest" : "saved order", (int)strlen(pick.pass));
    wifi_config_t wc = { 0 };
    memcpy(wc.sta.ssid, pick.ssid, strnlen(pick.ssid, sizeof(wc.sta.ssid)));   // 32 chars have no terminator
    snprintf((char *)wc.sta.password, sizeof(wc.sta.password), "%s", pick.pass);
    wc.sta.threshold.authmode = pick.pass[0] ? WIFI_AUTH_WPA_PSK : WIFI_AUTH_OPEN;
    wc.sta.pmf_cfg.capable = true;
    wc.sta.failure_retry_cnt = 3;   // the driver retries a timed-out authentication itself, no rescan in between
    wc.sta.scan_method = WIFI_ALL_CHANNEL_SCAN;   // best AP of that network, not the first one heard
    wc.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL;
    if (fast >= 0) {
        wc.sta.scan_method = WIFI_FAST_SCAN;
        wc.sta.channel = s_last_ap.channel;
        wc.sta.bssid_set = true;
        memcpy(wc.sta.bssid, s_last_ap.bssid, sizeof(wc.sta.bssid));
    }
    esp_wifi_set_config(WIFI_IF_STA, &wc);
    if (esp_wifi_connect() != ESP_OK) esp_timer_start_once(s_retry, retry_us());
}

static const char *auth_name(wifi_auth_mode_t a)
{
    switch (a) {
    case WIFI_AUTH_OPEN: return "open";
    case WIFI_AUTH_WEP: return "wep";
    case WIFI_AUTH_WPA_PSK: return "wpa";
    case WIFI_AUTH_WPA2_PSK: case WIFI_AUTH_WPA_WPA2_PSK: return "wpa2";
    case WIFI_AUTH_WPA3_PSK: case WIFI_AUTH_WPA2_WPA3_PSK: return "wpa3";
    case WIFI_AUTH_WPA2_ENTERPRISE: return "enterprise";
    default: return "other";
    }
}

// Scan reply: hidden SSIDs dropped, one entry per SSID (strongest), sorted by RSSI, at most MAX_SCAN_OUT.
static void send_scan(wifi_ap_record_t *ap, int n, const char *err)
{
    int out = 0;
    cJSON *o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "t", "wifi_scan");
    cJSON *arr = cJSON_AddArrayToObject(o, "aps");
    if (err) cJSON_AddStringToObject(o, "err", err);
    for (int i = 0; i < n; i++) {   // dedupe in place, keeping the strongest
        if (!ap[i].ssid[0]) continue;
        int k = 0;
        while (k < out && strcmp((char *)ap[k].ssid, (char *)ap[i].ssid) != 0) k++;
        if (k < out) { if (ap[i].rssi > ap[k].rssi) ap[k] = ap[i]; }
        else ap[out++] = ap[i];
    }
    for (int i = 1; i < out; i++) {   // insertion sort, strongest first
        wifi_ap_record_t t = ap[i];
        int j = i - 1;
        while (j >= 0 && ap[j].rssi < t.rssi) { ap[j + 1] = ap[j]; j--; }
        ap[j + 1] = t;
    }
    if (out > MAX_SCAN_OUT) out = MAX_SCAN_OUT;
    xSemaphoreTake(s_mx, portMAX_DELAY);
    for (int i = 0; i < out; i++) {
        cJSON *e = cJSON_CreateObject();
        cJSON_AddStringToObject(e, "ssid", (char *)ap[i].ssid);
        cJSON_AddNumberToObject(e, "rssi", ap[i].rssi);
        cJSON_AddStringToObject(e, "auth", auth_name(ap[i].authmode));
        for (int k = 0; k < s_nn; k++)
            if (strcmp(s_nets[k].ssid, (char *)ap[i].ssid) == 0) { cJSON_AddBoolToObject(e, "saved", true); break; }
        cJSON_AddItemToArray(arr, e);
    }
    xSemaphoreGive(s_mx);
    proto_send(o);
}

// Scan requested over USB while the station runs (this task owns the radio's connect state).
static void scan_job(void)
{
    s_scan_req = false;
    wifi_ap_record_t *ap = heap_caps_malloc(MAX_SCAN_RAW * sizeof(*ap), MALLOC_CAP_SPIRAM);
    if (!ap) { send_scan(NULL, 0, "nomem"); return; }
    if (!(xEventGroupGetBits(s_ev) & GOT_IP_BIT)) {   // not joined: a connect attempt in flight would abort the scan
        esp_timer_stop(s_retry);
        esp_wifi_disconnect();
    }
    int n = scan_raw(ap, MAX_SCAN_RAW);
    send_scan(ap, n, n ? NULL : "scan failed");
    free(ap);
}

// Wi-Fi is off (no network saved, crash guard): bring the radio up just for one scan.
static void scan_cold(void)
{
    if (s_nomem) { send_scan(NULL, 0, "nomem"); return; }
    // The radio is on Bluetooth (#31): both stacks together starve the display, so lend it for the scan.
    link_mgr_pause(true);   // nobody raises a radio meanwhile (waits for a switch in progress)
    if (s_started) {        // that switch just raised Wi-Fi: scan it the warm way
        link_mgr_pause(false);
        s_scan_req = true;
        xTaskNotifyGive(s_conn_task);
        return;
    }
    if (ble_link_on()) ble_link_stop();   // link_mgr raises it again on pause(false)
    wifi_ap_record_t *ap = heap_caps_malloc(MAX_SCAN_RAW * sizeof(*ap), MALLOC_CAP_SPIRAM);
    xSemaphoreTake(s_rmx, portMAX_DELAY);
    bool up = ap && radio_up();
    int n = up ? scan_raw(ap, MAX_SCAN_RAW) : 0;
    if (up) radio_down();
    xSemaphoreGive(s_rmx);
    send_scan(ap, n, !up ? "nomem" : n ? NULL : "scan failed");
    free(ap);
    link_mgr_pause(false);
}

static void conn_task(void *arg)
{
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        xSemaphoreTake(s_rmx, portMAX_DELAY);
        if (!s_started) {   // went to Bluetooth meanwhile
            if (s_scan_req) { s_scan_req = false; send_scan(NULL, 0, "radio off"); }
            xSemaphoreGive(s_rmx);
            continue;
        }
        if (s_scan_req) {
            bool was_up = xEventGroupGetBits(s_ev) & GOT_IP_BIT;
            scan_job();
            if (was_up && s_has_creds) { xSemaphoreGive(s_rmx); continue; }   // still joined: leave the link alone
        }
        connect_best();
        xSemaphoreGive(s_rmx);
    }
}

void wifi_link_init(void)
{
    ensure_sync();
    uint8_t mac[6] = { 0 };
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(s_id, sizeof(s_id), "kp-%02x%02x%02x", mac[3], mac[4], mac[5]);
    load_settings();
    sd_load();
    s_has_creds = s_nn > 0;
    if (!s_nn) ESP_LOGI(TAG, "no network stored");
    // Same guard as the style fallback: if the last boot crashed, no radio for this one (link_mgr.c).
    esp_reset_reason_t r = esp_reset_reason();
    if (r == ESP_RST_PANIC || r == ESP_RST_INT_WDT || r == ESP_RST_TASK_WDT || r == ESP_RST_WDT) {
        ESP_LOGW(TAG, "last boot crashed (%d): no radio for this boot", (int)r);
        s_crashed = true;
    }
}

bool wifi_link_crashed(void) { return s_crashed; }

const char *wifi_link_order(void) { return s_order; }

void wifi_link_set_order(const char *order)
{
    if (!link_order_valid(order) || strcmp(order, s_order) == 0) return;
    xSemaphoreTake(s_mx, portMAX_DELAY);
    snprintf(s_order, sizeof(s_order), "%s", order);
    nets_persist();
    xSemaphoreGive(s_mx);
    ESP_LOGI(TAG, "link order: %s", s_order);
}

int wifi_link_hosts(void) { return s_nkeys; }
const char *wifi_link_host_name(int i) { return i >= 0 && i < s_nkeys ? s_meta[i].name : ""; }

void wifi_link_power(bool on_battery)
{
    s_on_battery = on_battery;
    apply_ps();
}

const char *wifi_link_state(void)
{
    if (s_nomem) return "nomem";
    if (!s_started) return "off";
    if (s_linked) return "linked";
    return (xEventGroupGetBits(s_ev) & GOT_IP_BIT) ? "up" : "connecting";
}

void wifi_link_ip(char *out, int len)
{
    out[0] = 0;
    esp_netif_ip_info_t info;
    if (s_started && (xEventGroupGetBits(s_ev) & GOT_IP_BIT) && esp_netif_get_ip_info(s_netif, &info) == ESP_OK)
        snprintf(out, len, IPSTR, IP2STR(&info.ip));
}

const char *wifi_link_ssid(void)
{
    static char out[33];
    ensure_sync();
    xSemaphoreTake(s_mx, portMAX_DELAY);
    snprintf(out, sizeof(out), "%.32s", s_nn ? s_nets[s_cur >= 0 && s_cur < s_nn ? s_cur : 0].ssid : "");
    xSemaphoreGive(s_mx);
    return out;
}

void wifi_link_kick(void)
{
    int fd = s_client;
    if (fd >= 0) shutdown(fd, SHUT_RDWR);
}

static void send_status(void)
{
    char ip[16] = "";
    int rssi = 0;
    bool joined = s_started && (xEventGroupGetBits(s_ev) & GOT_IP_BIT);
    if (joined) {
        esp_netif_ip_info_t info;
        if (esp_netif_get_ip_info(s_netif, &info) == ESP_OK) snprintf(ip, sizeof(ip), IPSTR, IP2STR(&info.ip));
        wifi_ap_record_t ap;
        if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) rssi = ap.rssi;
    }
    cJSON *o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "t", "wifi");
    cJSON_AddStringToObject(o, "state", wifi_link_state());
    cJSON *arr = cJSON_AddArrayToObject(o, "nets");
    xSemaphoreTake(s_mx, portMAX_DELAY);
    int cur = (s_started && s_has_creds) ? s_cur : -1;
    // "ssid" (older hosts): the network in use, else the first saved one; never the password
    cJSON_AddStringToObject(o, "ssid", s_nn ? s_nets[cur >= 0 && cur < s_nn ? cur : 0].ssid : "");
    for (int i = 0; i < s_nn; i++) {
        cJSON *e = cJSON_CreateObject();
        cJSON_AddStringToObject(e, "ssid", s_nets[i].ssid);
        if (i == cur) cJSON_AddBoolToObject(e, "cur", true);
        cJSON_AddItemToArray(arr, e);
    }
    xSemaphoreGive(s_mx);
    cJSON_AddStringToObject(o, "ip", ip);
    cJSON_AddNumberToObject(o, "rssi", rssi);
    cJSON_AddStringToObject(o, "id", s_id);
    cJSON_AddBoolToObject(o, "paired", s_has_key);
    proto_send(o);
}

// Removes slot i (caller holds s_mx).
static void net_remove_locked(int i)
{
    for (int k = i; k + 1 < s_nn; k++) s_nets[k] = s_nets[k + 1];
    s_nn--;
    s_bad = 0;
}

void wifi_link_cmd(const cJSON *m)
{
    const char *t = cJSON_GetStringValue(cJSON_GetObjectItem(m, "t"));
    nvs_handle_t h;
    ensure_sync();
    if (strcmp(t, "pair") == 0) {
        uint8_t k[KEY_LEN];
        if (!from_hex(cJSON_GetStringValue(cJSON_GetObjectItem(m, "key")), k, KEY_LEN)) return;
        // Who it is (#31): shown on the knob, kept on the TF card. Older daemons send neither.
        host_meta_t who = { 0 };
        snprintf(who.name, sizeof(who.name), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(m, "name")) ?: "");
        snprintf(who.os, sizeof(who.os), "%s", cJSON_GetStringValue(cJSON_GetObjectItem(m, "os")) ?: "");
        // The daemon sends it on every cable connect. Move it to slot 0; a new one pushes out the oldest.
        xSemaphoreTake(s_mx, portMAX_DELAY);
        int at = s_nkeys < MAX_HOSTS ? s_nkeys : MAX_HOSTS - 1;
        for (int i = 0; i < s_nkeys; i++)
            if (memcmp(k, s_keys[i], KEY_LEN) == 0) { at = i; break; }
        bool fresh = at >= s_nkeys || memcmp(k, s_keys[at], KEY_LEN) != 0;
        if (!who.name[0] && !fresh) who = s_meta[at];
        bool changed = at != 0 || s_nkeys == 0 || memcmp(&who, &s_meta[0], sizeof(who)) != 0;
        if (changed) {
            memmove(s_keys[1], s_keys[0], (size_t)at * KEY_LEN);
            memmove(&s_meta[1], &s_meta[0], (size_t)at * sizeof(host_meta_t));
            memcpy(s_keys[0], k, KEY_LEN);
            s_meta[0] = who;
            if (fresh && s_nkeys < MAX_HOSTS) s_nkeys++;
            nets_persist();
            if (fresh) ESP_LOGI(TAG, "paired with a new computer: %s (%d remembered)", who.name, s_nkeys);
        }
        xSemaphoreGive(s_mx);
        if (changed) link_mgr_poke();   // the first key lets Bluetooth start
        proto_sendf("pair", "\"ok\":1,\"id\":\"%s\",\"hosts\":%d,\"sd\":%d", s_id, s_nkeys, store_sd_ok());
        return;
    }
    if (strcmp(t, "profile") == 0) {
        // The computer's settings travel with the knob: {put:{..},ts} stores them, {} reads them back.
        const cJSON *put = cJSON_GetObjectItem(m, "put");
        if (nvs_open(NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
        if (cJSON_IsObject(put)) {
            char *js = cJSON_PrintUnformatted(put);
            double ts = cJSON_GetNumberValue(cJSON_GetObjectItem(m, "ts"));
            bool ok = js && strlen(js) < PROFILE_MAX && ts > 0 &&
                      nvs_set_str(h, "profile", js) == ESP_OK && nvs_set_i64(h, "prof_ts", (int64_t)ts) == ESP_OK &&
                      nvs_commit(h) == ESP_OK;
            free(js);
            nvs_close(h);
            proto_sendf("profile", "\"ok\":%d,\"ts\":%lld", ok, ok ? (long long)ts : 0LL);
            return;
        }
        cJSON *o = cJSON_CreateObject();
        cJSON_AddStringToObject(o, "t", "profile");
        int64_t ts = 0;
        size_t l = 0;
        char *js = NULL;
        if (nvs_get_i64(h, "prof_ts", &ts) == ESP_OK && nvs_get_str(h, "profile", NULL, &l) == ESP_OK &&
            l > 0 && (js = malloc(l)) && nvs_get_str(h, "profile", js, &l) == ESP_OK) {
            cJSON *d = cJSON_Parse(js);
            if (d) cJSON_AddItemToObject(o, "data", d);
            else ts = 0;
        } else {
            ts = 0;
        }
        free(js);
        nvs_close(h);
        cJSON_AddNumberToObject(o, "ts", (double)ts);
        proto_send(o);
        return;
    }
    // "wifi": {scan:1} scan (reply wifi_scan) | {off:1} forget all + Wi-Fi off | {forget:ssid} | {ssid,pass} add/update | {} status.
    const char *ssid = cJSON_GetStringValue(cJSON_GetObjectItem(m, "ssid"));
    const char *forget = cJSON_GetStringValue(cJSON_GetObjectItem(m, "forget"));
    const cJSON *scan = cJSON_GetObjectItem(m, "scan");
    if (cJSON_IsTrue(scan) || cJSON_GetNumberValue(scan) == 1) {
        if (s_started) {
            s_scan_req = true;
            xTaskNotifyGive(s_conn_task);   // the reply comes from that task
        } else {
            scan_cold();
        }
        return;
    }
    if (cJSON_IsTrue(cJSON_GetObjectItem(m, "off")) || cJSON_GetNumberValue(cJSON_GetObjectItem(m, "off")) == 1) {
        xSemaphoreTake(s_mx, portMAX_DELAY);
        s_nn = 0;
        s_cur = -1;
        s_bad = 0;
        nets_persist();
        xSemaphoreGive(s_mx);
        s_has_creds = false;
        if (s_started) { esp_timer_stop(s_retry); esp_wifi_disconnect(); }
        wifi_link_kick();
        ESP_LOGI(TAG, "all networks forgotten");
        link_mgr_poke();
    } else if (forget && forget[0]) {
        bool was_cur = false, found = false;
        xSemaphoreTake(s_mx, portMAX_DELAY);
        for (int i = 0; i < s_nn; i++)
            if (strcmp(s_nets[i].ssid, forget) == 0) {
                was_cur = (i == s_cur);
                if (i < s_cur) s_cur--;
                net_remove_locked(i);
                found = true;
                break;
            }
        if (found) { if (was_cur) s_cur = -1; nets_persist(); }
        s_has_creds = s_nn > 0;
        xSemaphoreGive(s_mx);
        if (found) {
            ESP_LOGI(TAG, "network forgotten: %s", forget);
            if (was_cur) wifi_link_kick();
            if (s_started && was_cur) {
                if (s_nn) xTaskNotifyGive(s_conn_task);
                else { esp_timer_stop(s_retry); esp_wifi_disconnect(); }
            }
        }
    } else if (ssid && ssid[0] && strlen(ssid) <= 32) {
        const char *pass = cJSON_GetStringValue(cJSON_GetObjectItem(m, "pass"));
        if (!pass) pass = "";
        if (strlen(pass) > 63) return;
        xSemaphoreTake(s_mx, portMAX_DELAY);
        for (int i = 0; i < s_nn; i++)   // same name: update the password, move to the front
            if (strcmp(s_nets[i].ssid, ssid) == 0) { net_remove_locked(i); break; }
        if (s_nn == MAX_NETS) s_nn--;   // full: the oldest goes
        for (int k = s_nn; k > 0; k--) s_nets[k] = s_nets[k - 1];
        snprintf(s_nets[0].ssid, sizeof(s_nets[0].ssid), "%s", ssid);
        snprintf(s_nets[0].pass, sizeof(s_nets[0].pass), "%s", pass);
        s_nn++;
        s_bad = 0;
        s_cur = -1;
        bool ok = nets_persist();
        s_has_creds = true;
        xSemaphoreGive(s_mx);
        if (!ok) return;
        ESP_LOGI(TAG, "network stored: %s (%d saved)", ssid, s_nn);
        if (s_started) xTaskNotifyGive(s_conn_task);
        else link_mgr_poke();   // the radio may be on Bluetooth: link_mgr.c decides
    }
    send_status();
}

// ---------- TCP ----------
static bool send_line(int fd, const char *s)
{
    size_t n = strlen(s);
    return send(fd, s, n, 0) == (int)n && send(fd, "\n", 1, 0) == 1;
}

// Reads one line (without the newline) into buf; false on error, timeout or overflow.
static bool recv_line(int fd, char *buf, size_t cap)
{
    size_t len = 0;
    for (;;) {
        char c;
        int n = recv(fd, &c, 1, 0);
        if (n <= 0) return false;
        if (c == '\n') break;
        if (c == '\r') continue;
        if (len + 1 >= cap) return false;
        buf[len++] = c;
    }
    buf[len] = 0;
    return true;
}

static void set_timeout(int fd, int opt, int secs)
{
    struct timeval tv = { .tv_sec = secs, .tv_usec = 0 };
    setsockopt(fd, SOL_SOCKET, opt, &tv, sizeof(tv));
}

// ---------- handshake (shared with ble_link.c) ----------
const char *link_knob_id(void) { return s_id; }
bool link_paired(void) { return s_has_key; }

void link_challenge(char nonce[33], char *line, size_t cap)
{
    uint8_t rnd[16];
    esp_fill_random(rnd, sizeof(rnd));
    to_hex(rnd, sizeof(rnd), nonce);
    snprintf(line, cap, "{\"t\":\"auth\",\"v\":1,\"id\":\"%s\",\"n\":\"%s\"}", s_id, nonce);
}

int link_verify(const char *nonce, const char *reply, char *ok_line, size_t cap)
{
    cJSON *m = cJSON_Parse(reply);
    if (!m) return -1;
    const char *h = cJSON_GetStringValue(cJSON_GetObjectItem(m, "h"));
    const char *hn = cJSON_GetStringValue(cJSON_GetObjectItem(m, "n"));
    char want[65], mine[65];
    // Any remembered computer may link: find the key whose proof matches.
    int who = -1;
    for (int i = 0; h && hn && strlen(hn) == 32 && i < s_nkeys && who < 0; i++) {
        hmac_hex(s_keys[i], "host:", nonce, want);
        if (eq_const(h, want, 64)) who = i;
    }
    if (who >= 0) {
        hmac_hex(s_keys[who], "knob:", hn, mine);
        snprintf(ok_line, cap, "{\"t\":\"auth_ok\",\"h\":\"%s\"}", mine);
    }
    cJSON_Delete(m);
    return who;
}

static bool authenticate(int fd)
{
    char nonce[33], line[256], ok[128];
    link_challenge(nonce, line, sizeof(line));
    if (!send_line(fd, line) || !recv_line(fd, line, sizeof(line))) return false;
    return link_verify(nonce, line, ok, sizeof(ok)) >= 0 && send_line(fd, ok);
}

// Serves one client at a time; the server task hands it over through the task notification value.
static void client_task(void *arg)
{
    char *buf = malloc(LINE_MAX_TCP);   // PSRAM (bigger than the internal-only threshold)
    uint8_t chunk[512];
    for (;;) {
        uint32_t v = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        bool preauth = v & PREAUTH_BIT;   // the server task already ran the challenge
        int fd = (int)(v & ~PREAUTH_BIT) - 1;
        if (fd < 0) continue;
        s_client = fd;
        int one = 1;
        setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
        setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &one, sizeof(one));
        set_timeout(fd, SO_RCVTIMEO, AUTH_TIMEOUT_S);
        set_timeout(fd, SO_SNDTIMEO, 1);
        if (!s_has_key || !buf || (!preauth && !authenticate(fd))) {   // also while on the cable: a standby link
            ESP_LOGW(TAG, "client refused");
            goto done;
        }
        ESP_LOGI(TAG, "host linked over Wi-Fi");
        set_timeout(fd, SO_RCVTIMEO, IDLE_TIMEOUT_S);
        s_linked = true;
        proto_set_tcp(fd);
        size_t len = 0;
        bool overflow = false;
        for (;;) {
            int n = recv(fd, chunk, sizeof(chunk), 0);
            if (n <= 0) break;
            for (int i = 0; i < n; i++) {
                char c = (char)chunk[i];
                if (c == '\n' || c == '\r') {
                    if (len && !overflow) proto_push_line(buf, len, SRC_TCP);
                    len = 0;
                    overflow = false;
                } else if (len < LINE_MAX_TCP - 1) {
                    buf[len++] = c;
                } else {
                    overflow = true;
                }
            }
        }
        ESP_LOGI(TAG, "host link closed");
        proto_set_tcp(-1);
        s_linked = false;
    done:
        s_client = -1;
        shutdown(fd, SHUT_RDWR);
        close(fd);
    }
}

static void beacon(int udp)
{
    char msg[96];
    int n = snprintf(msg, sizeof(msg), "{\"t\":\"beacon\",\"id\":\"%s\",\"port\":%d,\"fw\":1}", s_id, WIFI_LINK_TCP_PORT);
    struct sockaddr_in to = { .sin_family = AF_INET, .sin_port = htons(WIFI_LINK_BEACON_PORT),
                              .sin_addr.s_addr = htonl(INADDR_BROADCAST) };
    sendto(udp, msg, n, 0, (struct sockaddr *)&to, sizeof(to));
}

static bool beacon_wanted(void) { return s_client < 0 && s_has_key && s_has_creds; }

static void server_task(void *arg)
{
    for (;;) {
        xEventGroupWaitBits(s_ev, GOT_IP_BIT, pdFALSE, pdTRUE, portMAX_DELAY);
        int ls = socket(AF_INET, SOCK_STREAM, IPPROTO_IP);
        int udp = socket(AF_INET, SOCK_DGRAM, IPPROTO_IP);
        int one = 1;
        setsockopt(ls, SOL_SOCKET, SO_REUSEADDR, &one, sizeof(one));
        setsockopt(udp, SOL_SOCKET, SO_BROADCAST, &one, sizeof(one));
        struct sockaddr_in addr = { .sin_family = AF_INET, .sin_port = htons(WIFI_LINK_TCP_PORT),
                                    .sin_addr.s_addr = htonl(INADDR_ANY) };
        if (ls < 0 || udp < 0 || bind(ls, (struct sockaddr *)&addr, sizeof(addr)) != 0 || listen(ls, 2) != 0) {
            ESP_LOGE(TAG, "listen failed");
            if (ls >= 0) close(ls);
            if (udp >= 0) close(udp);
            vTaskDelay(pdMS_TO_TICKS(5000));
            continue;
        }
        // Say where we are as soon as we have an address, and a few times quickly after that (#29).
        int quick = 4;
        if (beacon_wanted()) beacon(udp);
        while (xEventGroupGetBits(s_ev) & GOT_IP_BIT) {
            fd_set rf;
            FD_ZERO(&rf);
            FD_SET(ls, &rf);
            struct timeval tv = { .tv_sec = quick ? 0 : 2, .tv_usec = quick ? 500000 : 0 };
            int r = select(ls + 1, &rf, NULL, NULL, &tv);
            if (r == 0) {
                // Nobody linked and the cable is quiet: tell the daemon where we are.
                static int skip;
                // On the battery every beacon wakes the radio: one in three (6 s) is enough to be found.
                bool q = quick > 0;
                if (q) quick--;
                if (beacon_wanted() && (q || !s_on_battery || ++skip % 3 == 1)) beacon(udp);
                continue;
            }
            if (r < 0) break;
            int fd = accept(ls, NULL, NULL);
            if (fd < 0) continue;
            if (!s_has_key) {   // unpaired knobs talk to nobody
                close(fd);
                continue;
            }
            // A new connection replaces the old one (the daemon reconnects after it lost the link), but only
            // once it proved it holds a key: another computer's daemon that heard our beacon must not
            // knock the linked (or standby) host off.
            bool preauth = false;
            if (s_client >= 0) {
                set_timeout(fd, SO_RCVTIMEO, AUTH_TIMEOUT_S);
                set_timeout(fd, SO_SNDTIMEO, 1);
                if (!authenticate(fd)) {
                    ESP_LOGW(TAG, "client refused");
                    close(fd);
                    continue;
                }
                preauth = true;
            }
            wifi_link_kick();
            for (int i = 0; i < 50 && s_client >= 0; i++) vTaskDelay(pdMS_TO_TICKS(20));
            if (s_client >= 0) {
                close(fd);
                continue;
            }
            xTaskNotify(s_cli_task, (uint32_t)(fd + 1) | (preauth ? PREAUTH_BIT : 0), eSetValueWithOverwrite);
        }
        close(ls);
        close(udp);
    }
}
