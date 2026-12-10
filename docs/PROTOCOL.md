# KnobPilot wire protocol

Transport: ESP32-S3 USB-Serial-JTAG (`303A:1001`, macOS `/dev/cu.usbmodem*`). One JSON object per line (`\n`).
Lines that do not start with `{` (ROM boot text) are ignored by the host. Firmware `ESP_LOG` output is wrapped as `{"t":"log","m":"..."}`.

## Host → knob

| t | fields | effect |
|---|---|---|
| `hello` | | knob replies `hello` (and `theme_mode`) |
| `ping` | | knob replies `pong` with `bat_mv` |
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
| `hello` | `fw`, `bat_mv`, `page` | boot / reply |
| `enc` | `page`, `d` (+cw / −ccw steps), `vol` (home) | knob turned |
| `btn` | `page`, `id` | button tapped |
| `answer` | `id`, `decision` allow/deny/terminal | approval answered |
| `page` | `name` theme/home/system/inbox/claude/bt | page changed |
| `menu` | `open` 1 | main menu opened (informational; the host ignores it) |
| `theme_mode` | `auto` bool, `id` (stock theme id when `auto` is false) | theme picked on the knob's Theme page; also sent after `hello` |
| `bat` / `pong` | `mv` / `bat_mv` | battery |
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
