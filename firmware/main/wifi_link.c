// Wireless host link (#18). The knob joins the stored Wi-Fi network, listens on TCP 7720 and, while no
// host is connected (and none is on the cable), broadcasts a small UDP beacon on 7721 so the daemon can
// find it without mDNS. A client must pass a mutual HMAC-SHA256 challenge with the key the daemon paired
// over USB before any line reaches the UI: the link carries approval answers, so a stranger on the LAN
// must neither drive the knob nor pose as it.
#include "wifi_link.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "mbedtls/md.h"
#include "nvs.h"

#include "proto.h"

static const char *TAG = "wifi";

#define NVS_NS        "kplink"
#define KEY_LEN       32
#define LINE_MAX_TCP  4096
#define AUTH_TIMEOUT_S 5
#define IDLE_TIMEOUT_S 20     // host sends something every second or two; silence = dead peer
#define GOT_IP_BIT    BIT0

static EventGroupHandle_t s_ev;
static bool s_started, s_has_creds, s_on_battery = true;
static uint8_t s_key[KEY_LEN];
static bool s_has_key;
static char s_id[16];
static volatile int s_client = -1;     // socket being served (authenticating or linked)
static volatile bool s_linked;
static esp_timer_handle_t s_retry;
static esp_netif_t *s_netif;
static TaskHandle_t s_cli_task;
static bool s_nomem;   // gave up: the radio would starve the display
#define MIN_DMA_FREE (28 * 1024)   // 3 queued 8.6 KB display chunks (measured: radio up leaves ~35 KB)

// ---------- NVS ----------
static void load_settings(char *ssid, size_t ssid_len, char *pass, size_t pass_len)
{
    nvs_handle_t h;
    ssid[0] = pass[0] = 0;
    if (nvs_open(NVS_NS, NVS_READONLY, &h) != ESP_OK) return;
    if (nvs_get_str(h, "ssid", ssid, &ssid_len) != ESP_OK) ssid[0] = 0;
    if (nvs_get_str(h, "pass", pass, &pass_len) != ESP_OK) pass[0] = 0;
    size_t kl = KEY_LEN;
    s_has_key = nvs_get_blob(h, "key", s_key, &kl) == ESP_OK && kl == KEY_LEN;
    nvs_close(h);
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
static void hmac_hex(const char *prefix, const char *nonce, char out[65])
{
    char msg[96];
    snprintf(msg, sizeof(msg), "%s%s", prefix, nonce);
    uint8_t mac[32];
    mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256), s_key, KEY_LEN, (const uint8_t *)msg,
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
static void retry_cb(void *arg) { esp_wifi_connect(); }

static void on_wifi_event(void *arg, esp_event_base_t base, int32_t id, void *data)
{
    if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
        esp_wifi_connect();
    } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
        xEventGroupClearBits(s_ev, GOT_IP_BIT);
        if (s_has_creds) esp_timer_start_once(s_retry, 5 * 1000 * 1000);   // back off: no hot loop on battery
    } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
        const ip_event_got_ip_t *e = data;
        ESP_LOGI(TAG, "up, ip " IPSTR, IP2STR(&e->ip_info.ip));
        xEventGroupSetBits(s_ev, GOT_IP_BIT);
    }
}

static void apply_ps(void)
{
    if (s_started) esp_wifi_set_ps(s_on_battery ? WIFI_PS_MIN_MODEM : WIFI_PS_NONE);
}

static void client_task(void *arg);
static void server_task(void *arg);

static void wifi_begin(const char *ssid, const char *pass)
{
    if (s_nomem) return;
    if (!s_started) {
        ESP_LOGI(TAG, "before init: internal DMA free %u",
                 (unsigned)heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
        ESP_ERROR_CHECK(esp_netif_init());
        esp_err_t e = esp_event_loop_create_default();
        if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) ESP_ERROR_CHECK(e);
        s_netif = esp_netif_create_default_wifi_sta();
        esp_netif_set_hostname(s_netif, "knobpilot");
        wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
        ESP_ERROR_CHECK(esp_wifi_init(&cfg));
        ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));   // our own NVS keys hold the credentials
        ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_wifi_event, NULL));
        ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_wifi_event, NULL));
        const esp_timer_create_args_t ta = { .callback = retry_cb, .name = "wifi_retry" };
        ESP_ERROR_CHECK(esp_timer_create(&ta, &s_retry));
        ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    }
    wifi_config_t wc = { 0 };
    snprintf((char *)wc.sta.ssid, sizeof(wc.sta.ssid), "%s", ssid);
    snprintf((char *)wc.sta.password, sizeof(wc.sta.password), "%s", pass);
    wc.sta.threshold.authmode = pass[0] ? WIFI_AUTH_WPA_PSK : WIFI_AUTH_OPEN;
    wc.sta.pmf_cfg.capable = true;
    s_has_creds = true;
    if (s_started) {
        esp_timer_stop(s_retry);
        esp_wifi_disconnect();
        esp_wifi_set_config(WIFI_IF_STA, &wc);
        esp_wifi_connect();   // explicit: after "off" the station is idle and no event would retry
        return;
    }
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_STA, &wc));
    ESP_ERROR_CHECK(esp_wifi_start());
    // The display streams its PSRAM frame through internal DMA bounce buffers (3 x 11.5 KB queued).
    // If the radio left too little of that RAM, the screen would stop updating: give up on Wi-Fi.
    size_t dma = heap_caps_get_free_size(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    ESP_LOGI(TAG, "started (internal DMA free %u, largest %u)", (unsigned)dma,
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL));
    if (dma < MIN_DMA_FREE) {
        ESP_LOGE(TAG, "not enough internal RAM left for the display (%u): Wi-Fi off", (unsigned)dma);
        esp_wifi_stop();
        esp_wifi_deinit();   // stop alone keeps the driver's buffers
        s_has_creds = false;
        s_nomem = true;
        return;
    }
    s_started = true;
    apply_ps();
    // Stacks in PSRAM: internal RAM is the display's.
    xTaskCreatePinnedToCoreWithCaps(server_task, "wifi_srv", 4096, NULL, 4, NULL, 0, MALLOC_CAP_SPIRAM);
    xTaskCreatePinnedToCoreWithCaps(client_task, "wifi_cli", 4096, NULL, 5, &s_cli_task, 0, MALLOC_CAP_SPIRAM);
}

void wifi_link_start(void)
{
    s_ev = xEventGroupCreate();
    uint8_t mac[6] = { 0 };
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    snprintf(s_id, sizeof(s_id), "kp-%02x%02x%02x", mac[3], mac[4], mac[5]);
    char ssid[33], pass[65];
    load_settings(ssid, sizeof(ssid), pass, sizeof(pass));
    if (!ssid[0]) {
        ESP_LOGI(TAG, "no network stored: USB only");
        return;
    }
    // Same guard as the style fallback: if the last boot crashed, stay on the cable for this one.
    esp_reset_reason_t r = esp_reset_reason();
    if (r == ESP_RST_PANIC || r == ESP_RST_INT_WDT || r == ESP_RST_TASK_WDT || r == ESP_RST_WDT) {
        ESP_LOGW(TAG, "last boot crashed (%d): Wi-Fi off for this boot", (int)r);
        return;
    }
    wifi_begin(ssid, pass);
}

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

void wifi_link_kick(void)
{
    int fd = s_client;
    if (fd >= 0) shutdown(fd, SHUT_RDWR);
}

static void send_status(void)
{
    char ssid[33], pass[65], ip[16] = "";
    load_settings(ssid, sizeof(ssid), pass, sizeof(pass));
    int rssi = 0;
    if (s_started && (xEventGroupGetBits(s_ev) & GOT_IP_BIT)) {
        esp_netif_ip_info_t info;
        if (esp_netif_get_ip_info(s_netif, &info) == ESP_OK) snprintf(ip, sizeof(ip), IPSTR, IP2STR(&info.ip));
        wifi_ap_record_t ap;
        if (esp_wifi_sta_get_ap_info(&ap) == ESP_OK) rssi = ap.rssi;
    }
    cJSON *o = cJSON_CreateObject();
    cJSON_AddStringToObject(o, "t", "wifi");
    cJSON_AddStringToObject(o, "state", wifi_link_state());
    cJSON_AddStringToObject(o, "ssid", ssid);   // never the password
    cJSON_AddStringToObject(o, "ip", ip);
    cJSON_AddNumberToObject(o, "rssi", rssi);
    cJSON_AddStringToObject(o, "id", s_id);
    cJSON_AddBoolToObject(o, "paired", s_has_key);
    proto_send(o);
}

void wifi_link_cmd(const cJSON *m)
{
    const char *t = cJSON_GetStringValue(cJSON_GetObjectItem(m, "t"));
    nvs_handle_t h;
    if (strcmp(t, "pair") == 0) {
        uint8_t k[KEY_LEN];
        if (!from_hex(cJSON_GetStringValue(cJSON_GetObjectItem(m, "key")), k, KEY_LEN)) return;
        if (!s_has_key || memcmp(k, s_key, KEY_LEN) != 0) {   // the daemon sends it on every cable connect
            if (nvs_open(NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
            nvs_set_blob(h, "key", k, KEY_LEN);
            nvs_commit(h);
            nvs_close(h);
            memcpy(s_key, k, KEY_LEN);
            s_has_key = true;
            ESP_LOGI(TAG, "paired with a new host key");
        }
        proto_sendf("pair", "\"ok\":1,\"id\":\"%s\"", s_id);
        return;
    }
    // "wifi": {ssid, pass} store + connect, {off:1} forget, {} status only.
    const char *ssid = cJSON_GetStringValue(cJSON_GetObjectItem(m, "ssid"));
    if (cJSON_IsTrue(cJSON_GetObjectItem(m, "off")) || cJSON_GetNumberValue(cJSON_GetObjectItem(m, "off")) == 1) {
        if (nvs_open(NVS_NS, NVS_READWRITE, &h) == ESP_OK) {
            nvs_erase_key(h, "ssid");
            nvs_erase_key(h, "pass");
            nvs_commit(h);
            nvs_close(h);
        }
        s_has_creds = false;
        if (s_started) esp_wifi_disconnect();
        wifi_link_kick();
        ESP_LOGI(TAG, "network forgotten");
    } else if (ssid && ssid[0] && strlen(ssid) <= 32) {
        const char *pass = cJSON_GetStringValue(cJSON_GetObjectItem(m, "pass"));
        if (!pass) pass = "";
        if (strlen(pass) > 63) return;
        if (nvs_open(NVS_NS, NVS_READWRITE, &h) != ESP_OK) return;
        nvs_set_str(h, "ssid", ssid);
        nvs_set_str(h, "pass", pass);
        nvs_commit(h);
        nvs_close(h);
        ESP_LOGI(TAG, "network stored: %s", ssid);
        if (!s_ev) s_ev = xEventGroupCreate();
        wifi_begin(ssid, pass);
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

static bool authenticate(int fd)
{
    uint8_t rnd[16];
    char nonce[33], line[256], want[65], mine[65];
    esp_fill_random(rnd, sizeof(rnd));
    to_hex(rnd, sizeof(rnd), nonce);
    snprintf(line, sizeof(line), "{\"t\":\"auth\",\"v\":1,\"id\":\"%s\",\"n\":\"%s\"}", s_id, nonce);
    if (!send_line(fd, line) || !recv_line(fd, line, sizeof(line))) return false;
    cJSON *m = cJSON_Parse(line);
    if (!m) return false;
    const char *h = cJSON_GetStringValue(cJSON_GetObjectItem(m, "h"));
    const char *hn = cJSON_GetStringValue(cJSON_GetObjectItem(m, "n"));
    hmac_hex("host:", nonce, want);
    bool ok = h && hn && strlen(hn) == 32 && eq_const(h, want, 64);
    if (ok) {
        hmac_hex("knob:", hn, mine);
        snprintf(line, sizeof(line), "{\"t\":\"auth_ok\",\"h\":\"%s\"}", mine);
        ok = send_line(fd, line);
    }
    cJSON_Delete(m);
    return ok;
}

// Serves one client at a time; the server task hands it over through the task notification value.
static void client_task(void *arg)
{
    char *buf = malloc(LINE_MAX_TCP);   // PSRAM (bigger than the internal-only threshold)
    uint8_t chunk[512];
    for (;;) {
        int fd = (int)ulTaskNotifyTake(pdTRUE, portMAX_DELAY) - 1;
        if (fd < 0) continue;
        s_client = fd;
        int one = 1;
        setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &one, sizeof(one));
        setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &one, sizeof(one));
        set_timeout(fd, SO_RCVTIMEO, AUTH_TIMEOUT_S);
        set_timeout(fd, SO_SNDTIMEO, 1);
        if (!s_has_key || !buf || proto_usb_alive() || !authenticate(fd)) {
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
        while (xEventGroupGetBits(s_ev) & GOT_IP_BIT) {
            fd_set rf;
            FD_ZERO(&rf);
            FD_SET(ls, &rf);
            struct timeval tv = { .tv_sec = 2, .tv_usec = 0 };
            int r = select(ls + 1, &rf, NULL, NULL, &tv);
            if (r == 0) {
                // Nobody linked and the cable is quiet: tell the daemon where we are.
                if (s_client < 0 && s_has_key && s_has_creds && !proto_usb_alive()) beacon(udp);
                continue;
            }
            if (r < 0) break;
            int fd = accept(ls, NULL, NULL);
            if (fd < 0) continue;
            if (proto_usb_alive() || !s_has_key) {   // the cable wins; unpaired knobs talk to nobody
                close(fd);
                continue;
            }
            // A new connection replaces the old one (the daemon reconnects after it lost the link).
            wifi_link_kick();
            for (int i = 0; i < 50 && s_client >= 0; i++) vTaskDelay(pdMS_TO_TICKS(20));
            if (s_client >= 0) {
                close(fd);
                continue;
            }
            xTaskNotify(s_cli_task, (uint32_t)(fd + 1), eSetValueWithOverwrite);
        }
        close(ls);
        close(udp);
    }
}
