#pragma once
// Host link: newline-delimited JSON over USB-Serial-JTAG. See docs/PROTOCOL.md.
#include <stdbool.h>
#include "cJSON.h"
#include "esp_err.h"

typedef void (*proto_rx_cb_t)(const cJSON *msg);

esp_err_t proto_init(proto_rx_cb_t cb);
// Sends one JSON object as a line. Takes ownership of msg (deletes it).
void proto_send(cJSON *msg);
// Convenience: builds {"t":type, ...} from a printf-style JSON fragment of extra fields, e.g.
// proto_sendf("enc", "\"page\":\"%s\",\"d\":%d", page, d)
void proto_sendf(const char *type, const char *fields_fmt, ...);
bool proto_host_alive(void);   // true if a host message arrived in the last few seconds
