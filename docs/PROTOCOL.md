# KnobPilot wire protocol

Transport: ESP32-S3 USB-Serial-JTAG (`303A:1001`, macOS `/dev/cu.usbmodem*`). One JSON object per line (`\n`).
Lines that do not start with `{` (ROM boot text) are ignored by the host. Firmware `ESP_LOG` output is wrapped as `{"t":"log","m":"..."}`.

## Host → knob

| t | fields | effect |
|---|---|---|
| `hello` | | knob replies `hello` |
| `ping` | | knob replies `pong` with `bat_mv` |
| `state` | `vol` 0-100, `muted`, `time` "HH:MM", `title`, `artist`, `playing` | Home page |
| `stats` | `gauges`: `[{"l":"CPU","v":23}, …]` (3), `net` string, `fps`? | System page. `fps` > 0 (a game is running, from MangoHud) replaces the cat with a big FPS number; absent/0 brings the cat back |
| `game` | `on` 1: `name` (≤18), `fps`, `ms` string, `cpu`, `gpu`, `ram` % (-1 unknown), `temp` GPU °C (-1 unknown), every second. `on` 0 (once): `name`, `dur` | Game mode. A curtain (FPS, load bars, music, knob = volume) opens when the game starts; swipe down for the pages, pull up from the purple bottom band to return (automatic after 30 s untouched). No idle face meanwhile; after 10 min the game face dims to 40 %. `on` 0 goes Home with a 3 s "Game closed" card. Host silent for 2 min also leaves game mode |
| `keys` | `items`: `[{"id","icon","label"}]` (max 8) | Keys page ring. Icons: see `sym_from_name()` in `firmware/main/ui.c` |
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
| `theme` | `name`, `c`: `{"bg":"1a1b26","surf",…}` hex rgb; keys: bg surf surf2 track text dim accent claude amber blue teal green red game (missing = default). `amber` = volume and music, `game` (purple) only ever means a game is running | Saved in NVS; knob restarts once if it changed |
| `art_begin` / `art` / `art_end` | `id`, `w`/`h` 360 · `o` offset, `d` base64 RGB565 LE · `id` | Album cover (cross-fades on track change) |
| `art_clear` | | Remove the cover |
| `queue` | `items`: `[{"u","t","a","c"?}]` (max 20; last 5 played, then the playing track with `c`=1, then upcoming; `t` title ≤40, `a` artist ≤30) | Queue tile below Home (swipe up). Tapping a row sends `btn` page `home` id `q:<u>` |
| `bt` | `items`: `[{"n","s","p","chg"?}]` (max 6; `n` full name, `s` short name ≤8 for idle faces, `p` battery %, `chg` charging) | Battery page (last page) + a line with the two emptiest devices at the top of every idle face. Host polls every 60 s (Linux: upower + bluetoothctl, macOS: system_profiler) |
| `idle` | `s` seconds (0 = never), `off`? seconds idle before the backlight turns off (default 600, 0 = never) | Idle face timeout; the face drifts 2 px per minute |

## Knob → host

| t | fields | meaning |
|---|---|---|
| `hello` | `fw`, `bat_mv`, `page` | boot / reply |
| `enc` | `page`, `d` (+cw / −ccw steps), `vol` (home) | knob turned |
| `btn` | `page`, `id` | button tapped |
| `answer` | `id`, `decision` allow/deny/terminal | approval answered |
| `page` | `name` home/system/keys/inbox/claude/bt | page changed |
| `bat` / `pong` | `mv` / `bat_mv` | battery |
| `log` | `m` | firmware log line |
| `art_retry` | `id` | cover arrived incomplete; host resends |

## Claude Code approval flow

```
Claude Code ──PermissionRequest hook──▶ knobpilot hook ──unix socket──▶ daemon ──ask──▶ knob
                                                                              ◀─answer─
            ◀── {"decision":{"behavior":"allow"|"deny"}} or nothing (fall back to terminal prompt)
```

Fail-open: daemon not running, knob unplugged, timeout or "Terminal" → the hook prints nothing and Claude Code shows its own prompt. The knob never approves by itself. Default choice on the overlay is **Deny**, so an accidental tap is safe.
