# Porting KnobOS features onto KnobPilot

Status: PLAN, nothing ported yet. Branch `knobos-port`, remote `upstream` = hasanemretonguc/KnobPilot.
Source of the features: `~/Desktop/Code/knob-firmware` (KnobOS, untouched).

## 1. KnobPilot architecture (what we build on)

**Firmware** (`firmware/`, ESP-IDF 5.5.6, LVGL 9.4.0 via `lvgl/lvgl ~9.4.0`, esp_lvgl_port, 16 MB flash, 8 MB octal PSRAM; factory app partition 6 MB, no OTA, no spiffs, no coredump partition).
- Everything UI is in one big `main/ui.c` (4.5k lines) plus textual includes: `menu.inc` (honeycomb main menu), `pages.inc` (page table + page kit), `styles/st_*.inc` (7 styles), `themes_builtin.h` (generated). Other files: `proto.c` (JSON line parser/dispatcher), `wifi_link.c` (STA + TCP 7720 + UDP beacon + HMAC handshake), `battery.c`, `knob.c` (quadrature on GPIO, no push button), `touch.c`, `haptic.c`, `display.c`, `boot_anim.c`, `main.c`.
- **Pages**: `PG_*` enum in ui.c = tile column in a tileview (Theme, Home, System, Inbox, Claude, Battery, + queue tile under Home + overlays: approval, audio sheet, game curtain, idle face, menu). `PAGES[]` in pages.inc: `name`, `title`, `accent`, `build`, `knob`, `enter/leave`, `menu_sym/live/badge`, `idle_line`, `msg`/`on_msg` (host message type routed to the page). A page built from the `kp_*` kit (`kp_list_page`, `kp_list_add` with `kp_row_t` {title, sub, value, bar 0-100, color, tap id}) is drawn in all 7 styles and all themes with no per-style code. The kit only offers LIST pages with rows and a bar. Anything else (gauges, grids, big numbers) needs custom drawing, i.e. per-style work or one generic layout using `KIT->` fields and palette roles.
- **Styles/themes**: `st_kit_t` per style (header, row chrome, fonts, bars, ring geometry); style id in NVS, applying restarts the knob (~2 s). Home, System, Inbox, approval, game and sleep faces are each style's own layout; Claude, Battery, Queue, toast, Theme use shared layouts via the kit. Themes: 12 stock + Auto (host pushes palette, `theme` message). Colours MUST be palette roles (`C_*`/`c_*`, `dc()`), no hard-coded colours (theme change recolours by matching exact palette colours).
- **Input**: rotary encoder (turn only; board has no knob button and NEVER enable TinyUSB, USB-Serial-JTAG is the only bootloader entry), capacitive touch (LVGL pointer indev): taps on rows, swipe left/right between pages, swipe down/up for sheets, edge pulls for the audio sheet, long press on empty spot opens the menu. `knob` callback per page; `{"t":"enc","page","d","vol"}` and `{"t":"btn","page","id"}` events go to host.
- **Protocol** (docs/PROTOCOL.md): JSON lines, same over USB-CDC and TCP/7720. Host->knob: hello, ping, pair, wifi, state, stats, game, ask, dismiss, notify, claude, msg, msg_gone, inbox, sessions, usage, brightness, haptic, theme, art_begin/art/art_end (base64 RGB565 360x360), art_clear, queue, audio, bt, idle, goto, style, theme_pick. Knob->host: hello, enc, btn, answer, page, menu, theme_mode, bat, pong, log, art_retry. New page = new message type + `btn` ids; the knob is a thin client, all logic lives on the host.
- **Wi-Fi/pairing**: one network stored in NVS over USB (`wifi` message / `knobpilot wifi set`), 32-byte pair key over USB only, UDP beacon (no mDNS), TCP handshake with HMAC-SHA256 mutual proof, traffic NOT encrypted. Cable wins over Wi-Fi. No BSSID avoidance, no multi-network.
- **Battery**: `battery.c` BATT_ADC GPIO1, >= 4.45 V = external power, LiPo curve, smoothed; toasts at 20/10 %, deep sleep < 3.4 V; shown on the Battery page, idle line and menu badge (Battery page also lists host BT devices).

**Host** (`host/knobpilot/`, Python 3, asyncio, pyserial, psutil, pillow, pyobjc Quartz/Cocoa on macOS, jeepney on Linux): `daemon.py` (Daemon: loops for state, stats, battery, notifications, sessions, audio; unix socket for Claude hooks), `device.py` (serial + TCP transport, reconnect), `link.py` (pair key + HMAC), `macos.py`/`linux.py` (volume, media keys via `media-control` or NSEvent/CGEventPost, now playing, queue, BT batteries, audio outputs), `stats.py` (CPU/RAM/disk/net via psutil + `gaming.py` MangoHud), `notifications.py`, `sessions.py` (Claude Code sessions, ctx %, plan usage), `hooks.py` (PermissionRequest -> approval), `theme.py`, `artwork.py`, `cli.py` (`knobpilot snap/send/wifi/...`), `config.py` (`~/.knobpilot/config.json`, defaults + user merge, no secrets store). Runs as launchd agent (macos/launcher.c wraps Python so TCC permissions are granted to a named app).
- **Claude limits** come ONLY from the Claude Code statusline JSON (`rate_limits` h5/d7 of whichever session reported last; `plan_usage()` in sessions.py) plus Antigravity quota-reached heuristics. One account, no Codex, no hub, no per-account selection.
- **LVGL version/arc leak**: KnobPilot is on LVGL 9.4.0. Checked `managed_components/lvgl__lvgl/src/draw/sw/lv_draw_sw_arc.c`: the rounded-cap `circle_mask` is `lv_free`d at the end (line ~236), so the 9.2.x leak is FIXED in 9.4. KnobPilot already uses rounded arcs (`ui.c` ~540, boot_anim) with no workaround, only Orbit uses non-rounded. So rounded caps are fine for us; no need to carry our "not rounded" workaround. (KnobOS is on 9.2.x, which is why it has that workaround. Port must adapt to 9.4 API differences, e.g. text/draw-descriptor names.)

## 2. Baseline build

Clean `idf.py build` of upstream `main` (ESP-IDF 5.5.6, no warnings checked beyond success): `knobpilot.bin` = 0x242a10 bytes (about 2.36 MB), 6 MB app partition, 62 % free. Not flashed.

## 3. Feature gap table

Effort: S < 1 day, M 1-3 days, L > 3 days (one dev, incl. all 7 styles check + ui-fit review which is mandatory in this repo).

| KnobOS feature | KnobPilot has it? | Port | Notes |
|---|---|---|---|
| Tally counters (NVS, icons, goal, long-press menu) | No | M | New page `PG_TALLY`. Counter list fits the kp list kit (row = icon-less title + value + bar toward goal), knob = +/- on focused counter, tap row = +1 (host not needed, NVS on knob). Long-press menu (reset, goal, rename, delete) is custom UI: one generic style-agnostic sheet built with `kit_*` helpers. Icons: needs an icon font (see below) or LVGL symbols only. No host change. |
| Jog Dial (scroll/pan/zoom/frames/volume) | No | M | KnobOS injects BLE-HID from the knob. Here: new page `PG_JOG`, knob turns send `enc` page `jog` with a mode (mode switch by tap/cycle row), host injects via CGEvent (scroll wheel, pinch/zoom via Cmd+scroll or `+/-`, arrow keys for frames, volume already exists). Needs Accessibility permission for the daemon's launcher app. Knob side is small (mode chooser kit list + per-notch haptic), host side is the real work. |
| Home Assistant: Home app (entities, toggles, climate) | No | L | Fits a list page for toggles (row tap -> `btn` id), climate needs a custom detail view (target temp via knob). KnobOS talks HTTPS directly from the knob (ha.c 805 lines, token in NVS). On KnobPilot do NOT port ha.c: the host proxies HA (REST via urllib/aiohttp) and sends `ha` messages with entity rows + state; knob only sends `btn`/`enc`. Removes TLS RAM/flash cost from firmware and keeps the token off the device. |
| Printer app (Bambu via HA template, pause/resume/stop) | No | M | After HA proxy exists: host renders the HA template (state, %, layer, remaining, temps) into a `printer` message; page = header + progress ring/bar + 3 buttons (pause/resume, stop with confirm). Stop confirm reuses the approval-overlay pattern or a two-tap row. |
| HA config / token storage; direct HTTPS vs host proxy | No | S (host) | Token in macOS Keychain (`security` CLI or `keyring`), URL in `~/.knobpilot/config.json`. Direct HTTPS from firmware: not recommended (RAM, cert bundle, ~150 KB flash). |
| Overview home: CPU/RAM ring gauges | Partly | M | System page has CPU/RAM/disk/net gauges (3 `gauges` from host) in every style; Overview-style concentric multi-ring home does not exist. Reuse System page for CPU/RAM; do not recreate our home. |
| AI limits per tool+account (Claude/Codex, 5h+week, concentric rings, hub `/api/limits/latest`, `limits:read` token, account selection) | Partly | L | KnobPilot: one Claude 5h/7d pair from the local statusline, shown on the Claude page outer ring and idle face (`usage` message). Missing: Codex, multiple accounts, hub fetch, selection. Plan: host fetches hub `/api/limits/latest`, produces a generic `limits` message `{"items":[{"tool","acct","h5","d7","r5","r7"}]}`; firmware shows a list page (one row per tool+account, value = 5h %, bar = week %, sub = reset times), plus concentric rings only where a style already has ring geometry (Halo, Orbit, Tuner). Selection of which accounts to show moves to host config / CLI (no companion UI). Keep `usage` as fallback when no hub token. |
| Long-press Limits overlay | No | S-M | Maps to a tap on the limits row detail or a sheet; reuse audio-sheet pattern. Low priority once the limits page exists. |
| Printer gauge on Overview | No | S | A ring/bar on the System page or a row on the limits page; low value. |
| USB screensaver | Yes (better) | none | KnobPilot's idle/sleep face (7 style faces, drifting, media face, battery face, `idle` message). Not ported. |
| Settings pages (Pair with Mac, Forget, Wi-Fi state, etc.) | Partly | M | No on-device Settings page. Wi-Fi/pair done from the host CLI over USB (`knobpilot wifi set`); Theme page covers colours/style. Add one `PG_SETTINGS` list page (link state, Wi-Fi, pairing state, brightness, firmware, forget Wi-Fi/pair, factory reset) using kp list rows. |
| Secure link (HMAC auth + AES-GCM; mDNS) | Partly | M | KnobPilot has HMAC mutual auth with USB-only pairing, UDP beacon, no encryption, no mDNS. Our AES-GCM framing (link.c/pairing.c) would need a protocol v2 (framed binary or encrypted lines), changing both transports and upstream's protocol: HIGH merge friction. Recommended: skip encryption (accept upstream's stated "trusted network" model) unless the user wants it; optionally add mDNS advertise as a fallback to the beacon (S). |
| Wi-Fi multi-network + BSSID avoidance | No (single network) | M (not recommended) | Did not fix our drops. Low value; skip. A simple second saved SSID fallback is S if wanted. |
| Media now-playing with artwork | Yes (better) | none | art_begin/art/art_end, queue, cross-fade, idle media face, host artwork.py. |
| Battery widget | Yes | S | Same board, same ADC/curve idea (both derived on the same hardware). KnobPilot already shows % on Battery page, menu badge, idle line, toasts. Only a glyph/% in the page header of every style is missing (small kit change). |
| Core dump to flash | No | S | Add `coredump` partition (0x40000) to partitions.csv (shrinks nothing: 16 MB flash, 6 MB app + room), `CONFIG_ESP_COREDUMP_ENABLE_TO_FLASH=y`, ELF format. Partition table change moves nothing that holds data if appended after factory (NVS offsets unchanged) but needs a one-time full flash. |
| Custom icon font (tools/icons/icons.py) | No (LVGL symbols + per-style fonts via `tools/gen_style_fonts.py`) | S-M | Port icons.py to emit an LVGL 9.4 compatible font file into `firmware/main/fonts/`; reuse for Tally icons, HA entity icons, printer. Check against KnobPilot's own glyph fonts (`kp_font_*`, `st_*`) so codepoint ranges do not clash. |

### What KnobPilot has that KnobOS lacks (the gain)
- 7 drawing styles x 12 themes + Auto theme following Omarchy/macOS, in-place recolour, theme preview.
- Honeycomb main menu, page table framework, sim/screenshot tooling (`knobpilot snap`, `tools/sim/*.sh`, UI-fit review gate).
- Claude Code integration: PermissionRequest approval overlay (Allow/Terminal/Deny), Claude sessions page with context ring, focus window on tap, Inbox of chat notifications (Discord/WhatsApp/Slack...) with toasts.
- Album art, queue tile, audio output switcher sheet, now-playing idle face with gesture next/prev.
- System page with MangoHud-based game mode (FPS curtain), BT device battery page, GPU/CPU/RAM/net.
- Linux (Omarchy) support next to macOS; Python host with tests (`host/tests`), launchd agent, CLI.
- Idle/sleep faces per style, haptic effects (DRV2605), boot animation, USB + Wi-Fi with "cable wins".
- LVGL 9.4 (arc leak fixed), upstream-maintained, active development by the colleague.
Gaps KnobPilot has vs KnobOS beyond the table: no BLE at all (fine: host link only), no HID from the knob (jog needs host injection), no on-device settings, no core dump.

## 4. Porting plan

Principle: keep each feature in its OWN files so upstream merges stay trivial. Touch shared files (`ui.c` enum, `pages.inc` table, `docs/PROTOCOL.md`, `partitions.csv`) with the smallest one-line edits. Suggested layout: `firmware/main/ports/` (new dir, one `.inc`/`.c` per feature, included from `pages.inc` the same way `menu.inc` is) and `host/knobpilot/ports/` (`ha.py`, `limits.py`, `jog.py`, `secrets.py`). Add every protocol message to docs/PROTOCOL.md in a separate "KnobOS port" section at the end (append only).

### Phase 1: Tally + Jog Dial (about 4-6 days)
- Firmware: `ports/tally.inc` (page `PG_TALLY`, NVS namespace `tally`: name, count, goal, icon id), `ports/jog.inc` (page `PG_JOG`). Edit: `ui.c` enum (+2 ids before PAGE_COUNT), `pages.inc` (2 table entries + `#include`), `CMakeLists` if new .c.
- Host: `ports/jog.py` (CGEventCreateScrollWheelEvent, key events for frames, pinch via Cmd+scroll; mode state per knob page), wired in `daemon._on_encoder`/`_on_button` by page name `jog`.
- Protocol: `enc`/`btn` already exist (page `jog`, id `mode:<n>`); new knob->host `jog` `{mode, d}` is optional. Tally needs no host messages. `idle_line` for tally: total today.
- Styles: Tally = kp list (title, value "7/10", bar = goal progress); one generic layout, accepted in all 7. Counter big-number detail view (tap row) = ONE generic sheet using style fonts `KIT->f1/big`; check Headline/Dot Matrix (big numbers) first. Jog = kp list of modes with the active one marked + haptic per notch; generic.
- Icons: initially LVGL symbols; swap to icon font in phase 4.
- Menu: both get `menu_sym` bubbles (max 5 extra in outer ring: Tally, Jog, HA, Printer, Limits = exactly 5, plan the ring accordingly; Settings goes inside the existing Style/Colors area or replaces nothing).

### Phase 2: HA Home + Printer (about 6-9 days)
- Host: `ports/ha.py` (aiohttp or urllib in executor; token from Keychain; poll `/api/states` for configured entity ids every 2-5 s while the page is visible, call `/api/services/<domain>/<service>`; Bambu printer via template POST `/api/template`). Config: `ha: {url, entities:[{id, name, kind}], printer:{...}}` in config.json; token via `knobpilot ha set-token` (Keychain). Daemon sends `ha` / `printer` messages, handles `btn` page `ha` ids `t:<entity>` (toggle), `enc` page `ha` for climate target.
- Firmware: `ports/ha.inc` (list page; toggle rows with value "on/off", colour = state; climate = detail sheet with target temp, knob adjusts), `ports/printer.inc` (progress bar row + status rows + pause/resume/stop rows, stop needs 2-tap confirm). No TLS, no `ha.c`, no HA config in NVS.
- Protocol: `ha` `{items:[{id,n,k:light|switch|climate|sensor,s,v,t?}]}`, `printer` `{state,pct,layer,eta,nozzle,bed}`; knob->host `btn` ids `t:<id>`, `c:<id>:<delta>`, `p:pause|resume|stop`.
- Styles: rows generic; printer progress as a big-number + bar via kit bar. Acceptable single generic layout (rings optional later).
- Risk: HA latency/offline states need an "unavailable" row look (dim colour via `c_dim`).

### Phase 3: AI limits multi-account + gauges (about 6-8 days)
- Host: `ports/limits.py` fetches hub `/api/limits/latest` (Bearer `limits:read` token in Keychain), merges with the local statusline `plan_usage`, config `limits: {hub_url, accounts: [..selected..]}`, CLI `knobpilot limits select/set-token`. Poll 30-60 s.
- Firmware: new message `limits` -> page `PG_LIMITS` (kp list, one row per tool+account: title "Claude / name", value "5h 42%", bar = week %, color red/amber/green by threshold, sub = reset). Existing Claude page keeps its single ring (`usage`) untouched. Concentric rings: only as an optional second view in Halo/Orbit/Tuner where ring geometry exists; other 4 styles use the list. CPU/RAM gauges already exist on System, skip our Overview.
- Long-press Limits overlay: skip, the list page replaces it (note this in the PR).
- Risks: ring drawing cost on ESP32-S3 (see RAM); each concentric arc redraw allocates a draw task, keep redraws event-driven (only on message), rounded caps are safe on 9.4.

### Phase 4: The rest (about 4-7 days, each item independent)
1. Core dump to flash (S): partitions.csv + sdkconfig.defaults, plus `knobpilot coredump` CLI pulling via `idf.py coredump-info`.
2. Icon font generator (S-M): port `tools/icons/icons.py` to `tools/icons/`, output to `firmware/main/fonts/`.
3. Settings page `PG_SETTINGS` (M): link state, Wi-Fi SSID/IP, pair state, forget Wi-Fi, forget pair, brightness, fw version.
4. Battery glyph in page header, all 7 kits (S-M; touches each style file, so higher merge friction; alternative: idle line only, already exists).
5. mDNS fallback beacon (S, optional). AES-GCM link (M-L, optional, probably skip). Wi-Fi multi-network/BSSID (skip).

Total: roughly 20-30 working days for everything above; phases 1-3 (the user-visible value) about 16-23 days.

## 5. Risks

1. **RAM**: LVGL 9.4.0 arc-cap leak is fixed (verified in source), so concentric rings are safe. KnobPilot already budgets internal heap carefully (Wi-Fi/lwIP buffers in PSRAM, `SPIRAM_MALLOC_ALWAYSINTERNAL=32` (was 512: LVGL objects of 33-512 B sat in internal RAM, about 55 KB), DMA draw buffers). Every added page builds LVGL objects at boot (`build` runs once), so watch internal free heap after boot with all pages; keep list rows count capped (~10-20) and rebuild lists from messages only on change. Measure free internal heap and largest block before/after each phase (the link log has heap fields in KnobOS; add equivalent in the `bat`/log line).
2. **Flash size**: factory app partition is 6 MB and the style fonts are already large; baseline image is 2.36 MB of 6 MB (section 2). Our additions (no TLS, no BLE, no HA client) should be small (< 150 KB each phase), but the icon font and any extra big-number fonts count. Core dump partition (256 KB) fits in the 16 MB flash after the 6 MB app. No OTA partition exists, so no layout pressure.
3. **Merge friction with upstream**: `ui.c` (4.5k lines) and `pages.inc` are hot files the colleague edits. Mitigate: new files under `firmware/main/ports/` and `host/knobpilot/ports/`, 1-line edits in shared files, append-only PROTOCOL.md section, rebase on `upstream/main` before each phase, keep our changes upstream-able (the colleague has given permission and may want some features back).
4. UI-fit gate: every on-screen change requires the `ui-fit-reviewer` run + `scripts/ui-fit-gate.sh mark` (Stop hook), across 7 styles. This multiplies UI effort; budget included above.
5. macOS permissions: CGEvent injection needs Accessibility granted to the launcher app (`host/macos/launcher.c`), and Keychain access for the hub/HA tokens. Re-granting after rebuilds of the launcher is a known pain.
6. Feature loss: the knob has no HID and no BLE, so Jog only works while the daemon runs (host-side injection); the knob alone cannot scroll a computer.

## 6. Companion (Swift) -> Python host: what must move

| KnobLink capability | Python host status | Work |
|---|---|---|
| Mac stats (CPU/RAM/etc.) | Present (`stats.py`, psutil) | none |
| Media/now playing/volume/media keys | Present (`macos.py`, media-control + NSEvent) | none |
| HA proxy (REST, template for Bambu) | Missing | new `ports/ha.py` (phase 2) |
| AI limits fetch from hub + per-account selection | Missing (only statusline `plan_usage`) | new `ports/limits.py` + config + CLI (phase 3) |
| Secret storage (hub token, HA token) in Keychain | Missing (config.json is plaintext, no secrets store) | `ports/secrets.py` using `security` CLI / `keyring`; Linux fallback to a 0600 file or libsecret |
| HID injection (scroll/zoom/frames) via CGEvent | Partial (Quartz is already a dependency; media keys only) | `ports/jog.py`; Accessibility permission for the launcher app, not for bare Python |
| Wi-Fi setup UI, pairing UI, Accessibility prompt | CLI only (`knobpilot wifi set`) | keep CLI, optionally add `knobpilot ha/limits` setup commands; no menu-bar UI planned |
| Secure link (AES-GCM) | HMAC auth only | see table, probably skipped |

The Swift companion is no longer needed once phases 1-3 are done; no Swift code is carried over.

## 7. Open questions for the user
1. Is dropping AES-GCM (keep upstream's HMAC-only, trusted-LAN model) acceptable? It avoids a protocol v2.
2. Concentric limit rings: required in all 7 styles, or list page + rings in Halo/Orbit/Tuner only?
3. Do you want our Overview/home replaced, or kept as an extra page (we recommend: KnobPilot's Home stays, System page covers CPU/RAM)?
4. Jog needs the daemon running on the Mac: OK?
5. Should changes be kept upstream-able (feature flags via Kconfig/`#ifdef KP_PORT_*`) so the colleague can adopt them?

## 8. Native menu bar + Settings app (macOS)

The old KnobLink Companion's look is back as `macos/KnobPilotMenu/` (SwiftPM, SwiftUI grouped Forms, menu bar item, `./build.sh install`). It carries no BLE/KnobLink code: it only talks to the daemon socket. The daemon is headless when `"menubar": false` (set by `install`); the PyObjC `ports/menubar.py` and `settings_window.py` stay as the fallback for users without Swift.

Socket ops added for it (`ports/settings_logic.py`, tested in `tests/test_settings_logic.py`): `apply_config` (re-read config.json, apply HA live), `secret` (`has`/`set`/`delete` for `ha-token` and `hub-token` only; never returns a value, the daemon writes the Keychain so `security` keeps access), `test` (`kind` ha or hub, GET with Bearer and User-Agent KnobPilot/1.0; falls back to the stored token), `hub_import` (copies the old companion's hub token). The app writes the `ha` / `hub` config sections itself and preserves other keys. Existing ops used: `status` (link, battery, HA, Accessibility of the daemon) and `wifi`.
