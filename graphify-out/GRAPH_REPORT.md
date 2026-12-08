# Graph Report - KnobPilot  (2026-12-08)

## Corpus Check
- 57 files · ~39,174 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 1347 nodes · 3006 edges · 76 communities (61 shown, 15 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 166 edges (avg confidence: 0.78)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `ba807cbe`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- [[_COMMUNITY_Community 0|Community 0]]
- [[_COMMUNITY_Community 1|Community 1]]
- [[_COMMUNITY_Community 2|Community 2]]
- [[_COMMUNITY_Community 3|Community 3]]
- [[_COMMUNITY_Community 4|Community 4]]
- [[_COMMUNITY_Community 5|Community 5]]
- [[_COMMUNITY_Community 6|Community 6]]
- [[_COMMUNITY_Community 7|Community 7]]
- [[_COMMUNITY_Community 8|Community 8]]
- [[_COMMUNITY_Community 9|Community 9]]
- [[_COMMUNITY_Community 10|Community 10]]
- [[_COMMUNITY_Community 11|Community 11]]
- [[_COMMUNITY_Community 12|Community 12]]
- [[_COMMUNITY_Community 13|Community 13]]
- [[_COMMUNITY_Community 14|Community 14]]
- [[_COMMUNITY_Community 15|Community 15]]
- [[_COMMUNITY_Community 16|Community 16]]
- [[_COMMUNITY_Community 17|Community 17]]
- [[_COMMUNITY_Community 18|Community 18]]
- [[_COMMUNITY_Community 19|Community 19]]
- [[_COMMUNITY_Community 20|Community 20]]
- [[_COMMUNITY_Community 21|Community 21]]
- [[_COMMUNITY_Community 22|Community 22]]
- [[_COMMUNITY_Community 23|Community 23]]
- [[_COMMUNITY_Community 24|Community 24]]
- [[_COMMUNITY_Community 25|Community 25]]
- [[_COMMUNITY_Community 26|Community 26]]
- [[_COMMUNITY_Community 27|Community 27]]
- [[_COMMUNITY_Community 28|Community 28]]
- [[_COMMUNITY_Community 29|Community 29]]
- [[_COMMUNITY_Community 30|Community 30]]
- [[_COMMUNITY_Community 31|Community 31]]
- [[_COMMUNITY_Community 32|Community 32]]
- [[_COMMUNITY_Community 33|Community 33]]
- [[_COMMUNITY_Community 34|Community 34]]
- [[_COMMUNITY_Community 36|Community 36]]
- [[_COMMUNITY_Community 37|Community 37]]
- [[_COMMUNITY_Community 38|Community 38]]
- [[_COMMUNITY_Community 39|Community 39]]
- [[_COMMUNITY_Community 40|Community 40]]
- [[_COMMUNITY_Community 41|Community 41]]
- [[_COMMUNITY_Community 43|Community 43]]
- [[_COMMUNITY_Community 44|Community 44]]
- [[_COMMUNITY_Community 45|Community 45]]
- [[_COMMUNITY_Community 46|Community 46]]
- [[_COMMUNITY_Community 47|Community 47]]
- [[_COMMUNITY_Community 48|Community 48]]
- [[_COMMUNITY_Community 49|Community 49]]
- [[_COMMUNITY_Community 50|Community 50]]
- [[_COMMUNITY_Community 51|Community 51]]
- [[_COMMUNITY_Community 52|Community 52]]
- [[_COMMUNITY_Community 53|Community 53]]
- [[_COMMUNITY_Community 54|Community 54]]
- [[_COMMUNITY_Community 55|Community 55]]
- [[_COMMUNITY_Community 56|Community 56]]
- [[_COMMUNITY_Community 57|Community 57]]
- [[_COMMUNITY_Community 58|Community 58]]
- [[_COMMUNITY_Community 59|Community 59]]
- [[_COMMUNITY_Community 60|Community 60]]
- [[_COMMUNITY_Community 61|Community 61]]
- [[_COMMUNITY_Community 62|Community 62]]
- [[_COMMUNITY_Community 63|Community 63]]
- [[_COMMUNITY_Community 64|Community 64]]
- [[_COMMUNITY_Community 65|Community 65]]
- [[_COMMUNITY_Community 66|Community 66]]
- [[_COMMUNITY_Community 67|Community 67]]
- [[_COMMUNITY_Community 68|Community 68]]
- [[_COMMUNITY_Community 69|Community 69]]
- [[_COMMUNITY_Community 70|Community 70]]
- [[_COMMUNITY_Community 71|Community 71]]
- [[_COMMUNITY_Community 72|Community 72]]
- [[_COMMUNITY_Community 73|Community 73]]

## God Nodes (most connected - your core abstractions)
1. `lv_obj_t` - 42 edges
2. `Daemon` - 41 edges
3. `Daemon` - 36 edges
4. `ui_on_host_msg()` - 32 edges
5. `ui_on_host_msg()` - 32 edges
6. `label()` - 23 edges
7. `label()` - 23 edges
8. `lv_color_t` - 20 edges
9. `cJSON` - 19 edges
10. `lv_event_t` - 18 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `sym_from_name()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (76 total, 15 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.20
Nodes (11): lv_anim_completed_cb_t, lv_anim_exec_xcb_t, lv_anim_path_cb_t, proto_sendf(), anim_run(), art_end(), art_fade_in(), boot_done() (+3 more)

### Community 1 - "Community 1"
Cohesion: 0.12
Nodes (18): esp_log, esp_timer, cJSON, on_host_msg(), on_knob(), lv_touch_read_cb(), touch_read(), freertos (+10 more)

### Community 2 - "Community 2"
Cohesion: 0.08
Nodes (13): Daemon, device_kind(), Icon on the knob: kb / mouse / hs (headset) / bt (anything else). The name…, Peripheral batteries every 60 s (and at once after the knob (re)boots: sig…, Idle-face label: drop a leading vendor word, keep it under ~8 chars ("Logitech…, Hook sessions whose terminal is gone (killed, SessionEnd never fired) must not…, True when an alert (toast + haptic) fired moments ago: a burst of notifications…, short_device_name() (+5 more)

### Community 3 - "Community 3"
Cohesion: 0.06
Nodes (52): glob, battery_devices(), get_volume(), key_combo(), media_key(), now_playing(), open_app(), _osd() (+44 more)

### Community 4 - "Community 4"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "Community 5"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "Community 6"
Cohesion: 0.06
Nodes (43): argparse, fetch(), _music_art(), bytes, str, Album art for the Home page background: fetch, crop, blur, darken, encode as…, MPRIS mpris:artUrl: file:// (browsers, local players) or http(s) (Spotify)., _spotify_art() (+35 more)

### Community 8 - "Community 8"
Cohesion: 0.15
Nodes (30): cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status(), cmd_test() (+22 more)

### Community 9 - "Community 9"
Cohesion: 0.09
Nodes (25): base64, esp_heap_caps, esp_system, idle_gone_cb(), ov_gone_cb(), toast_gone_cb(), lv_anim_t, art_xfade_done() (+17 more)

### Community 10 - "Community 10"
Cohesion: 0.09
Nodes (45): hashlib, current(), _derive(), from_alacritty(), from_colors_toml(), _hex(), load_path(), _load_toml() (+37 more)

### Community 11 - "Community 11"
Cohesion: 0.11
Nodes (36): bool, float, int, str, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude C, ago(), _agy_file_reset(), agy_usage() (+28 more)

### Community 12 - "Community 12"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Community 13"
Cohesion: 0.11
Nodes (41): bool, float, int, str, battery_devices(), focus_pid(), get_volume(), hypr_clients() (+33 more)

### Community 14 - "Community 14"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 15 - "Community 15"
Cohesion: 0.50
Nodes (3): PATH, graphify-bootstrap.sh script, graphify-bootstrap.sh script

### Community 16 - "Community 16"
Cohesion: 0.19
Nodes (5): esp_err, i2c_master, lvgl, stdbool, stdint

### Community 17 - "Community 17"
Cohesion: 0.15
Nodes (18): cJSON, log_vprintf(), proto_host_alive(), proto_send(), tx_raw(), link_timer_cb(), log_vprintf(), proto_host_alive() (+10 more)

### Community 19 - "Community 19"
Cohesion: 0.16
Nodes (17): esp_err_t, esp_lcd_panel_io, esp_lcd_panel_ops, esp_lcd_st77916, esp_lvgl_port, backlight_init(), esp_err_t, lv_display_t (+9 more)

### Community 20 - "Community 20"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "Community 22"
Cohesion: 0.09
Nodes (26): dataclasses, focus_pid(), hypr_clients(), claude_meta(), context_window(), focus(), _host_app(), _hypr_window() (+18 more)

### Community 23 - "Community 23"
Cohesion: 0.09
Nodes (60): esp_random, boot_anim_start(), lv_event_t, lv_font_t, lv_obj_t, lv_timer_t, cl(), cyber_build() (+52 more)

### Community 24 - "Community 24"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "Community 25"
Cohesion: 0.26
Nodes (12): haptic_t, haptic_play(), btn_event_cb(), idle_is_media(), idle_media_action(), idle_tap_cb(), key_event_cb(), keys_center_cb() (+4 more)

### Community 26 - "Community 26"
Cohesion: 0.05
Nodes (116): cJSON, Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol, display_backlight_on(), display_get_brightness(), display_set_brightness() (+108 more)

### Community 28 - "Community 28"
Cohesion: 0.22
Nodes (12): Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-…, parse_record(), Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.…, html, Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTA, Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.  Re, logging, plistlib (+4 more)

### Community 29 - "Community 29"
Cohesion: 0.18
Nodes (10): adc_cali, adc_cali_scheme, adc_oneshot, battery_init(), battery_mv(), esp_err_t, battery_task(), battery_init() (+2 more)

### Community 30 - "Community 30"
Cohesion: 0.25
Nodes (14): esp_err_t, i2c_master_bus_handle_t, haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr() (+6 more)

### Community 31 - "Community 31"
Cohesion: 0.11
Nodes (21): asyncio, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude…, ago(), agy_usage(), context_percent(), _pct(), plan_usage(), Newest rate_limits any session reported: {"h5": %, "d7": %} (keys only when… (+13 more)

### Community 32 - "Community 32"
Cohesion: 0.06
Nodes (33): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+25 more)

### Community 33 - "Community 33"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "Community 34"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "Community 37"
Cohesion: 0.34
Nodes (20): cJSON, art_begin(), art_chunk(), ask_find(), bt_set(), json_has(), json_int(), json_str() (+12 more)

### Community 38 - "Community 38"
Cohesion: 0.08
Nodes (34): str, bool, float, int, str, build_launcher_app(), cmd_hook(), cmd_install_hooks() (+26 more)

### Community 39 - "Community 39"
Cohesion: 0.11
Nodes (29): appkit, bool, float, int, str, _applescript_now_playing(), battery_devices(), get_volume() (+21 more)

### Community 40 - "Community 40"
Cohesion: 0.32
Nodes (4): Connection, NotificationReader, Returns new notifications from allowed apps since the previous poll., Notifications on the knob that were cleared on the Mac (their record left the…

### Community 43 - "Community 43"
Cohesion: 0.19
Nodes (17): esp_err_t, knob_init(), app_main(), esp_err_t, proto_init(), esp_err_t, i2c_master_bus_handle_t, lv_display_t (+9 more)

### Community 44 - "Community 44"
Cohesion: 0.17
Nodes (31): lv_display_t, lv_font_t, lv_obj_t, idle_label(), lv_align_t, lv_color_t, bt_color(), bt_icon() (+23 more)

### Community 46 - "Community 46"
Cohesion: 0.27
Nodes (4): signal, spawn, unistd, wait

### Community 51 - "Community 51"
Cohesion: 0.18
Nodes (7): bool, Hook sessions whose terminal is gone (killed, SessionEnd never fired) must not l, True when an alert (toast + haptic) fired moments ago: a burst of notifications, SessionTracker, Stats, StreamReader, StreamWriter

### Community 53 - "Community 53"
Cohesion: 0.17
Nodes (8): bool, str, Device, find_port(), The chip came up in the ROM download mode (no firmware running, blank screen)., Returns (port, warning)., Owns the serial port, reconnects on unplug, and delivers parsed messages to on_m, Serial

### Community 54 - "Community 54"
Cohesion: 0.16
Nodes (9): int, str, DbusNotificationReader, match_app(), parse_notify(), apps keys are lowercase names (\"discord\", \"vesktop\", \"telegram\"); substrin, body = Notify(app_name, replaces_id, app_icon, summary, body, actions, hints, ex, Same interface as NotificationReader: poll() returns new items, .error says why (+1 more)

### Community 55 - "Community 55"
Cohesion: 0.17
Nodes (13): display_backlight_on(), display_set_brightness(), anim_bright_cb(), backlight_on_cb(), focus_mark(), home_render_volume(), idle_wake(), keys_focus() (+5 more)

### Community 56 - "Community 56"
Cohesion: 0.21
Nodes (9): build_launcher_app(), cmd_install_service(), _install_systemd(), Runs the daemon at login and keeps it alive (launchd agent on macOS, systemd…, Builds /Applications/KnobPilot.app around host/macos/launcher.c so macOS…, load(), User config at ~/.knobpilot/config.json (created with defaults on first run)., ensure_home() (+1 more)

### Community 57 - "Community 57"
Cohesion: 0.24
Nodes (9): _newest_live(), In-game performance (FPS, frame time, GPU load) from MangoHud's live CSV log.…, {"game", "fps", "frametime_ms", "gpu_load", "gpu_temp", "vram_gb"} of the…, _read_header_and_tail(), sample(), _agy_file_reset(), Latest quota reset time (epoch) any 429 line of this log announces; 0 if none., test_mangohud_sample_live_and_stale() (+1 more)

### Community 58 - "Community 58"
Cohesion: 0.24
Nodes (6): str, device_kind(), Icon on the knob: kb / mouse / hs (headset) / bt (anything else). The name beats, Peripheral batteries every 60 s (and at once after the knob (re)boots: sig reset, Idle-face label: drop a leading vendor word, keep it under ~8 chars ("Logitech G, short_device_name()

### Community 60 - "Community 60"
Cohesion: 0.31
Nodes (9): display_get_brightness(), bright_ramp(), idle_dim_level(), idle_orbit(), idle_relight(), idle_show(), idle_timer_cb(), on_control() (+1 more)

### Community 61 - "Community 61"
Cohesion: 0.32
Nodes (5): bytes, NotificationReader, parse_record(), Returns new notifications from allowed apps since the previous poll., Notifications on the knob that were cleared on the Mac (their record left the DB

### Community 62 - "Community 62"
Cohesion: 0.39
Nodes (8): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render(), usage_select(), usage_text()

### Community 63 - "Community 63"
Cohesion: 0.25
Nodes (7): detail, focus, id, project, t, timeout, tool

### Community 64 - "Community 64"
Cohesion: 0.25
Nodes (7): detail, focus, id, project, t, timeout, tool

### Community 65 - "Community 65"
Cohesion: 0.48
Nodes (6): str, _newest_live(), In-game performance (FPS, frame time, GPU load) from MangoHud's live CSV log.  M, {"game", "fps", "frametime_ms", "gpu_load", "gpu_temp", "vram_gb"} of the runnin, _read_header_and_tail(), sample()

### Community 66 - "Community 66"
Cohesion: 0.38
Nodes (4): _agy_log(), Antigravity quota from CLI logs, MangoHud FPS from its CSV log, ring track colou, test_agy_quota_reached_then_reset(), test_agy_without_quota_error_reports_nothing()

### Community 67 - "Community 67"
Cohesion: 0.33
Nodes (5): hooks, PreToolUse, SessionStart, Stop, SubagentStop

### Community 68 - "Community 68"
Cohesion: 0.33
Nodes (5): d7, h5, r5, r7, t

### Community 69 - "Community 69"
Cohesion: 0.40
Nodes (4): fps, gauges, net, t

### Community 70 - "Community 70"
Cohesion: 0.50
Nodes (3): float, str, _rate()

### Community 71 - "Community 71"
Cohesion: 0.50
Nodes (3): gauges, net, t

## Knowledge Gaps
- **202 isolated node(s):** `Hardware notes`, `Firmware`, `Host daemon (macOS)`, `Claude usage on the knob`, `Claude Code hooks` (+197 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **15 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 48` to `Community 38`, `Community 11`, `Community 51`, `Community 53`, `Community 54`, `Community 58`, `Community 61`?**
  _High betweenness centrality (0.049) - this node is a cross-community bridge._
- **Why does `Daemon` connect `Community 2` to `Community 8`, `Community 56`, `Community 31`?**
  _High betweenness centrality (0.042) - this node is a cross-community bridge._
- **Why does `NotificationReader` connect `Community 61` to `Community 11`, `Community 48`, `Community 51`, `Community 54`, `Community 58`, `Community 28`?**
  _High betweenness centrality (0.027) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `Daemon` (e.g. with `str` and `Device`) actually correct?**
  _`Daemon` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `Hardware notes`, `Firmware`, `Host daemon (macOS)` to the rest of the system?**
  _323 weakly-connected nodes found - possible documentation gaps or missing edges._