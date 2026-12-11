#pragma once
// Host link: newline-delimited JSON over USB-Serial-JTAG or an authenticated TCP socket over Wi-Fi
// (wifi_link.c). See docs/PROTOCOL.md.
#include <stdbool.h>
#include <stddef.h>
#include "cJSON.h"
#include "esp_err.h"

typedef void (*proto_rx_cb_t)(const cJSON *msg);
typedef enum { SRC_USB, SRC_TCP } proto_src_t;
typedef enum { LINK_NONE, LINK_USB, LINK_WIFI } proto_link_t;

esp_err_t proto_init(proto_rx_cb_t cb);
// Sends one JSON object as a line. Takes ownership of msg (deletes it).
void proto_send(cJSON *msg);
// Convenience: builds {"t":type, ...} from a printf-style JSON fragment of extra fields, e.g.
// proto_sendf("enc", "\"page\":\"%s\",\"d\":%d", page, d)
void proto_sendf(const char *type, const char *fields_fmt, ...);
bool proto_host_alive(void);   // true if a host message arrived in the last few seconds (either link)
bool proto_usb_alive(void);    // same, over the cable only
proto_link_t proto_link(void);
const char *proto_link_name(void);   // "usb" / "wifi" / "none"

// For wifi_link.c: hand over a received line / the authenticated socket (-1 = gone).
void proto_push_line(const char *line, size_t len, proto_src_t src);
void proto_set_tcp(int fd);
