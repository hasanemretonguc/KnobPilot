# KnobPilot wire protocol

Transport: ESP32-S3 USB-Serial-JTAG (`303A:1001`, macOS `/dev/cu.usbmodem*`), TCP over Wi-Fi (see **Wi-Fi link** below) or Bluetooth LE (see **Direct link (BLE)**). One JSON object per line (`\n`), the same messages on all three.
Lines that do not start with `{` (ROM boot text) are ignored by the host. Firmware `ESP_LOG` output is wrapped as `{"t":"log","m":"..."}`.

## Host → knob

| t | fields | effect |
|---|---|---|
| `pages` | `off`? (page names) | which pages the knob shows: `off` replaces the switched-off set (kept in NVS; `home` cannot be switched off; a switched-off page leaves the swipe row, the menu and `goto`). The knob answers `pages` with `items: [[name, title, 0\|1], …]` |
| `hello` | `name`? | knob replies `hello` (and `theme_mode`); `name` is the computer's host name, shown while it syncs after a wake |
| `connect` | | debug: show the wake-from-sleep connection ring (below) |
| `link` | `order`? auto/wifi/ble | Any link. The radio order off the cable (#31, below): `order` sets it (kept in NVS and on the TF card); nothing just reports. Reply `link` (below) |
| `ping` | | knob replies `pong` with `bat_mv` |
| `pair` | `key` 64 hex chars, `name`? (host name, ≤31), `os`? darwin/linux | **USB only.** This computer's link key (`~/.knobpilot/link.key`, used by the Wi-Fi and Bluetooth links). The daemon sends it on every cable connect; the knob keeps the last 8 computers' keys with their name and system in NVS and on the TF card (slot 0 = most recently plugged in; one key from older firmware becomes slot 0), at once, without a restart, and replies `pair` `ok`, `id`, `hosts` (keys kept), `sd` 1 when the TF card holds the record |
| `profile` | `put` {..}, `ts` epoch s · or nothing | **USB only.** The daemon's settings travel with the knob (host/knobpilot/autosetup.py): `put` stores them (at most 3 KB of JSON, NVS) and replies `profile` `ok`, `ts`; nothing replies `profile` `ts` (0 = none stored), `data`. Content: `{"v":1,"common":{config keys that differ from the defaults},"plat":{"darwin"\|"linux":{notifications}}}`; never secrets. On every cable connect the daemon reads it, then takes it (a computer with no changes of its own, or an older local copy; the old file stays as config.json.bak) or writes its own back |
| `wifi` | `ssid`, `pass` · or `forget` (ssid) · or `off` 1 · or `scan` 1 · or nothing | **USB only** (refused over TCP, so listing is USB-only too; the daemon caches the last `nets` list for the Wi-Fi case). The knob keeps up to 5 networks (slot 0 = newest). `ssid`+`pass`: add, or update the password of a saved ssid; either way it moves to the front and the knob reconnects. `forget`: remove that one network. `off` 1: **forget all networks and turn Wi-Fi off** (unchanged meaning). Nothing: just report. Reply `wifi`: `state` off/connecting/up/linked, `nets` `[{ssid, cur?:true}]` (`cur` = the network joined or being joined; never passwords), `ssid` (current, else first saved; kept for older hosts), `ip`, `rssi`, `id`, `paired`. `scan` 1: reply `wifi_scan` instead (below) |
| `wifi_scan` | `aps` `[{ssid, rssi, auth, saved?:true}]`, `err` on failure | Reply to `wifi` `scan`. Works while joined (the link is untouched), while connecting or with Wi-Fi off (the radio is raised just for the scan, same RAM guard). Hidden SSIDs dropped, one entry per SSID (strongest), sorted by `rssi`, max 20. `auth` open/wep/wpa/wpa2/wpa3/enterprise/other. Takes 2-4 s |
| `state` | `vol` 0-100, `muted`, `time` "HH:MM", `title`, `artist`, `playing` | Home page |
| `stats` | `gauges`: `[{"l":"CPU","v":23}, …]` (3), `net` string, `fps`? | System page. `fps` > 0 (a game is running, from MangoHud) replaces the cat with a big FPS number; absent/0 brings the cat back |
| `game` | `on` 1: `name` (≤18), `fps`, `ms` string, `cpu`, `gpu`, `ram` % (-1 unknown), `temp` GPU °C (-1 unknown), every second. `on` 0 (once): `name`, `dur` | Game mode. A curtain (FPS, load bars, music, knob = volume) opens when the game starts; swipe down for the pages, pull up from the purple bottom band to return (automatic after 30 s untouched). No idle face meanwhile; after 10 min the game face dims to 40 %. `on` 0 goes Home with a 3 s "Game closed" card. Host silent for 2 min also leaves game mode |
| `ask` | `id`, `tool`, `detail`, `project`, `timeout` s, optional `focus`=1 (question: single FOCUS button) | Approval overlay, queued |
| `dismiss` | `id`, `reason` | Remove a queued approval |
| `notify` | `id`?, `title`, `body`, `kind` info/attention/done, `silent`? | Inbox row + toast. The daemon keeps one row per Claude session and takes it back (`msg_gone`) once the user answers that session or it ends |
| `claude` | `status` | Claude page status line |
| `msg` | `id`, `app`, `title`, `body`, `color` hex, `silent`? | Inbox page feed + toast |
| `msg_gone` | `ids`: [..] | Remove Inbox rows: notifications cleared on the computer, or Claude rows that are stale |
| `inbox` | `status` | Inbox page status line |
| `sessions` | `items`: `[{"id":"s:<pid>","name","app","state","age","ctx"?,"u5"?,"u7"?,"ul"?}]` | Claude page rows; `ctx` % feeds the inner ring for the selected row. `u5`/`u7`/`ul` (5h %, 7d %, provider label) are that session's own usage, e.g. an Antigravity row; a row without them shows the account-wide `usage` |
| `usage` | `h5`?, `d7`? (% of the 5-hour / 7-day plan limits), `r5`?, `r7`? (time until that window resets, e.g. `2h13`, `3d4h`) | Claude page outer ring + idle face |
| `brightness` | `v` 0-100 | Backlight |
| `haptic` | `e` 1-123 | DRV2605 library effect |
| `theme` | `name` (theme id, e.g. `gruvbox`), `src`? (`Omarchy`/`macOS`: what Auto follows), `c`: `{"bg":"1a1b26","surf",…}` hex rgb; keys: bg surf surf2 track text dim accent claude amber blue teal green red mail game bar (missing = default; `mail` defaults to `blue`). `amber` = volume and music, `game` (purple) only ever means a game is running, `mail` messages, `bar` neutral load bars | What the knob's **Auto** theme shows. Kept in NVS. On Auto the knob recolours in place (0.4 s dip, none over the game face; no restart); on a pinned (Manual) theme it only notes the name and, when the name changes, shows a 6 s "Use Auto" card (game face: a short line instead). Meaning colours fall back to KnobPilot's tones when the theme's own is not of that hue, and are darkened on light themes (`theme.semantic()`) |
| `art_begin` / `art` / `art_end` | `id`, `w`/`h` 360 · `o` offset, `d` base64 RGB565 LE · `id` | Album cover (cross-fades on track change) |
| `art_clear` | | Remove the cover |
| `queue` | `items`: `[{"u","t","a","c"?}]` (max 20; last 5 played, then the playing track with `c`=1, then upcoming; `t` title ≤40, `a` artist ≤30) | Queue tile below Home (swipe up). Tapping a row sends `btn` page `home` id `q:<u>` |
| `audio` | `items`: `[{"id","n","k","on"?}]` (max 8; `id` short host id (sink index), `n` output name ≤28, `k` kind USB/HDMI/Bluetooth/Built-in/Virtual, `on` 1 = current default) | Output sheet: swipe down on Home, or pull from the top or bottom edge (80 px, centre) on any page, to open it over the page; tap a row = make it the default output (`btn` page `audio` id `a:<id>`), knob moves the highlight, swipe up or down, or 10 s untouched, closes it. Not while a game runs (game mode), nor over the idle face or an approval. Host polls every 3 s (Linux: `pactl` list/get/set-default-sink, WirePlumber moves the streams; macOS: `SwitchAudioSource` if installed, else empty). Debug: `{"t":"goto","page":"audio"}` |
| `bt` | `items`: `[{"n","s","p","chg"?}]` (max 6; `n` full name, `s` short name ≤8 for idle faces, `p` battery %, `chg` charging / cable plugged in: green bolt next to the percent on the page, idle row and Battery sleep face) | Battery page (last page) + a line with the three emptiest devices at the top of every idle face. Host polls every 60 s (Linux: upower (`chg` from state charging/pending-charge/fully-charged) + bluetoothctl + headsetcontrol, macOS: system_profiler, no charge state) |
| `idle` | `s` seconds (0 = never), `off`? seconds idle before the backlight turns off (default 600, 0 = never) | Idle face timeout; the face drifts 2 px per minute |

## Knob → host

| t | fields | meaning |
|---|---|---|
| `hello` | `fw`, `bat_mv`, `pct`, `ext`, `page` | boot / reply (`pct`/`ext` as in `bat`) |
| `enc` | `page`, `d` (+cw / −ccw steps), `vol` (home) | knob turned |
| `btn` | `page`, `id` | button tapped |
| `answer` | `id`, `decision` allow/deny/terminal | approval answered |
| `page` | `name` theme/home/system/inbox/claude/bt | page changed |
| `dark` | `on` 1/0 | Backlight went off / came back (idle face on the battery). The daemon sends its periodic stats and state pushes every 5-10 s instead of 1-2 s meanwhile (#20) |
| `pwr` | `dt` ms, `mhz`, `c0`/`c1` core busy per mille, `top` [[task,per mille]x3], `fps` frames/s, `touch` reads/s, `knob` timer ticks/s, `hap` effects, `txb`/`rxb` B/s, `rxm` msg/s, `scr` lit/dim/dark/game, `bl` %, `ref` refresh ms, `mv`/`avg`, `ext`, `link`, `rssi`, `heap` internal free, `page` | Power analysis sample (#20), only while the host asked for it with `{"t":"pwr","on":1,"s":5}` (1-60 s; `on` 0 stops). `knobpilot power on/watch/mark/report` drives it; samples go to `~/.knobpilot/power.jsonl` |
| `menu` | `open` 1 | main menu opened (informational; the host ignores it) |
| `theme_mode` | `auto` bool, `id` (stock theme id when `auto` is false) | theme picked on the knob's Theme page; also sent after `hello` |
| `bat` | `mv`, `pct` (-1 = unknown), `ext` 1 = on external power, `ext_s` seconds on it, `link` usb/wifi/ble, `ip` Wi-Fi address or "" | knob battery, every 30 s and on change |
| `pong` | `bat_mv` | reply to `ping` |
| `link` | `order` auto/wifi/ble, `radio` wifi/ble/off (the one running), `via` usb/wifi/ble/none, `wifi` (as `wifi` `state`), `ble` off/adv/linked/nomem, `sd` 1/0, `dma` internal DMA bytes free | reply to `link`, and on every radio switch |
| `log` | `m` | firmware log line |
| `art_retry` | `id` | cover arrived incomplete; host resends |

## Claude Code approval flow

```
Claude Code ──PermissionRequest hook──▶ knobpilot hook ──unix socket──▶ daemon ──ask──▶ knob
                                                                              ◀─answer─
            ◀── {"decision":{"behavior":"allow"|"deny"}} or nothing (fall back to terminal prompt)
```

Fail-open: daemon not running, knob unplugged, timeout or "Terminal" → the hook prints nothing and Claude Code shows its own prompt. The knob never approves by itself. The overlay opens on **Terminal** (order Allow · Terminal · Deny, Allow and Deny each one detent away; knob turns in the first 300 ms are ignored), so an accidental tap decides nothing.

## Themes

The Theme page (left of Home) lists **Auto** and the stock themes of `host/knobpilot/builtin_themes.py`,
compiled into the firmware as `firmware/main/themes_builtin.h` (`python3 tools/gen_themes.py`; a host test
fails when it is stale). Auto follows the host's `theme` message; picking a stock theme pins it (**Manual**)
until Auto is picked again. Turning the knob recolours the page; tapping the small preview opens a
full-size Home / Game preview. Leaving the page without Apply keeps the theme in use. Light themes sleep on
a dark face (Catppuccin Latte → Catppuccin, others swap background and text).
Debug: `{"t":"goto","page":"theme"|"preview"}` (`"target":1` opens the preview on the Game face), `{"t":"theme_pick","i":N}` applies entry N (0 = Auto, 1.. = the stock themes in table order).

## Display styles

The Theme page has two tabs, **Colors** (above) and **Style**. A style is the drawing language of every
screen: Home, System, Inbox, the approval screen, the game face and the sleep face are its own layouts;
Claude, Battery, Queue, the toast and the Theme page are shared layouts drawn with the style's kit
(header, rows, fonts, bars). The palette stays independent.
Styles, in id order: 0 Halo (rings, the original), 1 Headline, 2 Bento, 3 Dot Matrix, 4 Hi-Fi, 5 Tuner,
6 Orbit. The choice lives in NVS (`knobpilot` / `style`, u8). Apply fades out and restarts the knob (about
2 s); the host sees a fresh `hello` and sends everything again (the Inbox history on the knob is lost). A
crash or watchdog reset right after boot falls back to Halo for that boot.
Debug: `{"t":"style","i":N}` applies style N (restart), `{"t":"style","tab":1,"show":N}` opens the Style tab
on style N. No host change is needed: styles only redraw the existing messages.

## Pages (#13)
Every swipe page is one entry of the page table (`firmware/main/pages.inc`): its wire `name` (the `page`
event, `btn` page and `goto`), tile column, knob behaviour, menu bubble, sleep face line and the host
message it owns all come from there, and a page built from the kit blocks is drawn by every style.
Adding one: docs/ADDING-A-PAGE.md.

## Main menu (#15)
Apple Watch style honeycomb over the pages (`firmware/main/menu.inc`). Opened by the small honeycomb button at the
bottom of every page (where the page dots were) or a long press on an empty spot. Ten bubbles: Home, Inbox, Claude,
Battery, Queue, System, Audio (Output sheet), Colors, Style (Theme page tabs), Sleep (idle face), then one per
page-table page that has a menu symbol (up to 5, in the outer ring's free top slots). The knob moves the
focus one bubble per notch and the honeycomb glides toward it; a tap on any bubble opens it; ✕, the same spot again
or 5 s untouched (1 s dim first) closes it on the page it came from. The knob never changes volume/backlight while it
is up, and a turn in the first second after closing it without a pick is ignored. Badges: unread count (Inbox),
`!` (a Claude session waiting or an approval), the lowest battery % when ≤ 15 % and not charging. The menu
button shows one dot per waiting kind, and a side swipe shows the new page's name in it for a second. Not over
the game curtain (the band hides the button; a long press still works), the idle face, an approval or the theme
preview. Debug: `{"t":"goto","page":"menu"}` opens it; `tools/sim/menu.sh <style> <name> [worst]` renders it.

## Wake from deep sleep (#29)
A wake is a reboot, but it skips the boot animation (power-on still plays it) and shows the connection ring
(`firmware/main/connect.inc`): radio (Wi-Fi joined or Bluetooth advertising), computer, data. Since #31 it closes as
soon as the computer is linked; a turn changes nothing until its first `state` with `vol` arrives (the volume is
not known before). The ring also opens whenever the computer is lost and stays until
it is back (#31): without one the knob has nothing to do. A tap (after 2 s) switches the radio (`tap: use
Bluetooth` / `tap: use Wi-Fi`, when the other one could run) and keeps that as the order. Only on the battery does
it give up after 60 s so the knob can sleep; Home then shows `--`, "Not connected" and a badge that reopens it.
To be quick the knob keeps the last access point's channel and BSSID across sleep (no scan; a failure falls back
to the scan), asks DHCP for its last address and beacons as soon as it has one; the daemon connects the moment
a knob that was silent announces itself. Where a firewall eats beacons it keeps knocking on the last address about
every 2 s.

## Wi-Fi link and battery (#18)

**Links.** The knob joins the network stored with `wifi` (`knobpilot wifi set`, over the cable) and listens on
TCP **7720**. While no host is linked and nothing talks on the cable it broadcasts
`{"t":"beacon","id":"kp-xxxxxx","port":7720}` on UDP **7721** every 2 s (6 s on the battery; at once and every
0.5 s for the first seconds after joining); the daemon connects to the sender. Without a
beacon (a firewall such as ufw drops it) it tries `knob_host` from `config.json`, else the address the knob last
reported in `bat` while on the cable (`~/.knobpilot/knob_ip`). A fresh flash without a stored network never turns
Wi-Fi on; a boot after a crash skips it once. **Several networks:** the knob scans and joins the strongest saved network
it can see; if the scan finds none it tries them in saved order, and after a failed join or a drop it retries the same
way (a network that just failed is skipped until all have failed). A knob flashed before this existed has one network
in the old `ssid`/`pass` NVS keys; it is moved to slot 0 on first boot.

**The cable wins, Wi-Fi stands by.** While a host talks over USB the knob sends nothing over TCP and ignores TCP
lines, but it keeps (and accepts) an authenticated TCP client: the daemon opens one while on the cable and keeps it
warm with `{"t":"ping"}` every 5 s ("Wi-Fi standby ready" in its log). USB counts as alive only while the cable is
plugged (USB start-of-frame) and a line arrived in the last 6 s, so pulling the cable hands over at once: the
daemon carries on over the standby socket (sends `hello`, the knob answers on TCP). One event never travels on
both links. Firmware `log` lines stay on USB. A new TCP connection replaces a linked client only after it passed
the handshake, so another computer's daemon hearing the beacon cannot knock the standby off.

**Handshake** (every TCP connection, before any line reaches the UI; `key` = the paired 32-byte key):

```
knob → {"t":"auth","v":1,"id":"kp-xxxxxx","n":<32 hex>}
host → {"t":"auth","h":hex(HMAC-SHA256(key,"host:"+n_knob)),"n":<32 hex>}
knob → {"t":"auth_ok","h":hex(HMAC-SHA256(key,"knob:"+n_host))}
```

Wrong proof on either side closes the socket. `pair` and `wifi` are refused over TCP, so a LAN peer can neither
drive the knob nor pose as it (approval answers ride on this link). The traffic itself is not encrypted: it carries
notification text and song titles, keep the knob on a network you trust. Any of the last 8 computers that paired over
USB can link over Wi-Fi (the knob tries each kept key against the host's proof).

**Battery.** `BATT_ADC` (GPIO1, 10k/10k) halves the board's 5V rail (schematic R62/R63): measured about 4.7 V on
the cable; on the battery it is expected to be the cell voltage (3.3-4.2 V). Not measured on battery yet: if it still
reads ~4.7 V without the cable, the battery board boosts the rail and the percentage cannot work. So ≥ 4.45 V (hysteresis 4.35 V) = external power (any USB source or charger); below it
the knob estimates the charge from a LiPo curve (smoothed, only falls). It cannot measure the cell while plugged in.
On the battery: Wi-Fi modem sleep, CPU 160 MHz, backlight capped at 60 %, idle face after 15 s and backlight off after 1 min at most, display refresh 10 fps on the idle face (1 fps once dark), a toast at 20 % and 10 %, a **KnobPilot**
row on the Battery page (and in the idle-face line / menu badge), and below 3.4 V for 30 s a "Battery empty" card and
deep sleep (turn the knob to wake). On the cable Wi-Fi runs at full power and nothing sleeps.
On the cable the **KnobPilot** row stays with the last known percent and the green charging bolt (the cell cannot be
measured there, so the value is an estimate: the one from before plugging in plus a climb of 100 % in 120 min). With no
value from before (never on the battery since it was cleared) the row shows the least it can be after that time
on the cable (`12%+`), and `~100%` once the 120 min are over.

**History and report (#19).** The daemon appends the knob's `bat` (at most once a minute unless the percent, cable state or
page changed, with the page shown and the link) and every peripheral percent change to `~/.knobpilot/battery.jsonl`
(90 days kept). `knobpilot battery [--days N] [--json]` (or socket op `battery_report`) sums each on-battery step's
percent drop per page and per link (where the cell goes), the %/h rate, an estimated time left and plug-in count, plus
drain rate / time left per peripheral.
Debug (sim): `kbat <pct> <ext>`, `linkev <0|1>`, `batempty`, `radio <wifi|ble|off> [can_wifi can_ble]`.

## Direct link (BLE) and the TF card (#31)

**Why BLE.** ESP-IDF has no Wi-Fi Direct (P2P) and macOS offers no API for it (nor for Wi-Fi Aware). A knob
SoftAP would take the computer off its own network. Bluetooth LE leaves the computer's Wi-Fi alone and hops
around a crowded 2.4 GHz band. Firmware: NimBLE (`firmware/main/ble_link.c`); host: `bleak` (`host/knobpilot/ble.py`).

**One radio at a time** (`firmware/main/link_mgr.c`). Wi-Fi and Bluetooth together left the display 16.6 KB of
internal DMA RAM (needs 28 KB; SPI transfers failed), so the knob runs one: measured free with Wi-Fi up ~54 KB,
with Bluetooth ~50 KB. The **order** (`link` `order`): `auto` (nobody chose: Wi-Fi first), `wifi`, `ble`. The
first possible radio runs (Wi-Fi needs a saved network, Bluetooth a paired computer); without a host over it
for 30 s (Wi-Fi) / 20 s (Bluetooth) the knob switches to the other and back, until a host links. A linked radio
stays. A tap on the connection ring and the daemon's settings (`knobpilot link auto|wifi|ble`, Settings →
General → Knob connects) set the order. A Wi-Fi scan over the cable borrows the radio from Bluetooth.

**GATT.** Service `a3c87500-8ed3-4bdf-8a39-a01bebede295`; RX `…7501…` (host writes, with or without response),
TX `…7502…` (knob notifies). Advertising: the service UUID, scan response name `KnobPilot kp-xxxxxx`, 100 ms on
the cable, 500 ms on the battery, only while no host is connected. JSON lines cut into MTU−3 pieces both ways
(MTU 247 preferred). After the host subscribes to TX the knob sends the same `auth` challenge as over TCP and
needs the same proof within 5 s; `pair`, `wifi`, `profile` are refused (cable only). No OS pairing/bonding; the
traffic is not encrypted (like the TCP link). The daemon connects when the knob advertises (it only does while
its radio is on Bluetooth), keeps a standby link while on the cable like the Wi-Fi standby, and sends no album
art over Bluetooth (260 KB would hold the link for seconds). macOS kills a process that touches Bluetooth when
its app lacks `NSBluetoothAlwaysUsageDescription`: the daemon only starts the scan when the app it runs under
declares it (`knobpilot install-service` builds KnobPilot.app with it). Config `bluetooth`: false turns it off.
Test on the desk's cable: socket op `{"op":"usb_hold","s":120,"wireless":"ble"}` (or `wifi`, `any`) lets go of the port and
carries on over that link as if the cable were out; `s` 0 takes the cable back.

**Connection ring.** It opens when no computer is linked (cable or radio) and there is something to connect to (a saved
network or a paired computer); linked, it closes at once; with nothing to connect to it does not open.

**TF card.** The slot is on the S3 (SDMMC 4-bit: CLK 4, CMD 3, D0 5, D1 6, D2 42, D3 2). `/sd/knobpilot/link.json`
holds the saved networks, the paired computers (name, system) and the order; Wi-Fi passwords and link keys are
sealed with AES-256-GCM under a per-knob key in NVS (`"enc:" + hex(iv|tag|ciphertext)`), so the card alone gives
nothing away. Written on every change (a `pair` on the cable, a network saved, the order) next to NVS; at boot the
card's record wins when this knob sealed it (its id, sealed, is in it) and it is not older than NVS (a save
counter in both: changes made while the card was out stay); a foreign, older or damaged one is rewritten from
NVS. No card: NVS only. The handshake nonce is new for every Bluetooth connection and good for one answer.

## KnobOS port (append-only)

### Jog Dial (`jog` page)

Page `jog` (last swipe page, menu bubble "Jog"; build option `CONFIG_KP_PORT_JOG`, default on). Tap = next mode, long press = mode
list, the mode is stored on the knob (NVS `knobpilot`/`jog_mode`). It works only while the host daemon runs: the
knob sends the turns, the daemon injects the input (`host/knobpilot/ports/jog.py`, macOS Quartz CGEvent).

| direction | t | fields | effect |
|---|---|---|---|
| knob → host | `jog` | `mode`, `d` (+cw / −ccw notches), `x`? (speed multiplier 1/2/4/7/12, scroll modes only, default 1) | `scroll_v` wheel `-d*x` lines (clockwise = down) · `scroll_h` · `zoom` Cmd+`=` / Cmd+`-` (`|d|` times, max 8) · `frames` Right / Left arrow · `volume` ±2 % per notch through the daemon's volume path. Linux: uinput, Ctrl + keypad `+` / `-` for zoom |

Injection needs the Accessibility permission for the app that runs the daemon (`/Applications/KnobPilot.app`). Without it the daemon
drops `jog` input (volume still works), logs one error line and reports `"jog": {"accessibility": false}` in `knobpilot status`.

### Home Assistant (`ha` page) and 3D printer (`printer` page)

Pages `ha` (menu "Smart home") and `printer`, after `jog`; build options `CONFIG_KP_PORT_HA` / `CONFIG_KP_PORT_PRINTER`
(default on). The knob has no HTTP, TLS or token: the daemon (`host/knobpilot/ports/ha.py`) talks to Home Assistant with a
long-lived token from the Keychain (`knobpilot ha set-token`; 0600 `~/.knobpilot/secrets.json` on Linux) and **polls only while
one of these pages is the visible one** (it follows the knob's `page` events and the `page` field of `hello`, every 3 s,
`ha.poll_s`). Config in `config.json`: `ha: {url, entities:[{id,name,kind}], poll_s, printer:{enabled, label, entities}}`.
Only configured entity ids can be driven from the knob.

| direction | t | fields | effect |
|---|---|---|---|
| host → knob | `ha` | `st` (`ok` · `noconf` no URL/token · `auth` 401/403 · `offline` · `error`), `items` (max 12): `{id, n, k, s, v, t?}` | `k` = `light`·`switch`·`climate`·`sensor`; `s` = `on`·`off`·`unavail`; `v` = value text ("62%", "On", "21.5°", "230 W", "offline"); `t` = climate target. Colours: on amber (lights, climate) / green, off and unavailable dim; sensors are not tappable. When HA is unreachable every row is `unavail` with `v` = the reason. The knob rebuilds its list only when the content changed. |
| host → knob | `printer` | `st` (as above, plus `nodev` = no device carries the label), then with `ok`: `state` (Printing/Paused/Preparing/Heating/Finished/Failed/Cancelled/Idle/Offline), `name` (job or printer), `busy`, `pct` (−1 unknown), `eta` ("1h 30m left"), `nozzle`, `bed` ("210/220°"), `layer` ("12/240"), `can` (subset of `pause`·`resume`·`stop`) | progress row + Nozzle/Bed/Layer rows + action rows for what `can` lists |
| knob → host | `btn` page `ha` | `t:<entity>` | toggle (`toggle`; scene/script `turn_on`; climate `turn_on`/`turn_off`) |
| knob → host | `btn` page `ha` | `c:<entity>:<delta>` | climate target += `delta` × the entity's `target_temp_step` (±10 max, clamped to min/max). Sent per knob step while a climate row is in adjust mode (long press on the row; it leaves the mode after 5 s idle). The host answers at once with an updated `ha` and sends one `climate.set_temperature` after 0.6 s without turns. |
| knob → host | `btn` page `printer` | `p:pause` · `p:resume` · `p:stop` | `button.press` on the printer's button entity. `p:stop` is sent only on the second tap of the Stop row within 4 s (the first tap shows "Tap again to stop"). |

The printer is found like in KnobOS: one `/api/template` call over the devices and entities that carry the HA label
`ha.printer.label` (default `knob_printer`) plus `ha.printer.entities`, entities tagged by name (progress, remaining time, nozzle/bed
temperature and target, layer, job name, status, pause/resume/stop buttons), so Bambu Lab (HA integration), Moonraker and OctoPrint work
without a mapping. Entity states come from one `/api/template` call as well, for the configured ids only.
Debug: `knobpilot ha status` checks URL, token and the link; `knobpilot status` shows an `ha` block.
