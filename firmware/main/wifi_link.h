#pragma once
// Wireless host link (#18): Wi-Fi station + one authenticated TCP client. See docs/PROTOCOL.md "Wi-Fi".
#include <stdbool.h>
#include "cJSON.h"

#define WIFI_LINK_TCP_PORT    7720   // knob listens
#define WIFI_LINK_BEACON_PORT 7721   // knob broadcasts {"t":"beacon"} here while nobody is connected

void wifi_link_start(void);              // no-op until credentials are stored (a fresh flash stays USB-only)
void wifi_link_cmd(const cJSON *msg);    // "wifi" / "pair" messages; the caller makes sure they came over USB
void wifi_link_kick(void);               // drop the TCP client (the host came back on the cable)
void wifi_link_power(bool on_battery);   // modem sleep on battery, full power on the cable
const char *wifi_link_state(void);       // "off" / "nomem" / "connecting" / "up" (has an IP) / "linked" (host connected)
void wifi_link_ip(char *out, int len);   // current IP ("" when not up)
