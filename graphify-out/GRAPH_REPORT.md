# Graph Report - KnobPilot  (2026-12-08)

## Corpus Check
- 72 files · ~154,404 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 1524 nodes · 3291 edges · 94 communities (80 shown, 14 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 166 edges (avg confidence: 0.78)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `4b173326`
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
- [[_COMMUNITY_Community 76|Community 76]]
- [[_COMMUNITY_Community 77|Community 77]]
- [[_COMMUNITY_Community 78|Community 78]]
- [[_COMMUNITY_Community 79|Community 79]]
- [[_COMMUNITY_Community 80|Community 80]]
- [[_COMMUNITY_Community 81|Community 81]]
- [[_COMMUNITY_Community 82|Community 82]]
- [[_COMMUNITY_Community 83|Community 83]]
- [[_COMMUNITY_Community 84|Community 84]]
- [[_COMMUNITY_Community 85|Community 85]]
- [[_COMMUNITY_Community 86|Community 86]]
- [[_COMMUNITY_Community 87|Community 87]]
- [[_COMMUNITY_Community 88|Community 88]]
- [[_COMMUNITY_Community 89|Community 89]]
- [[_COMMUNITY_Community 90|Community 90]]
- [[_COMMUNITY_Community 91|Community 91]]
- [[_COMMUNITY_Community 92|Community 92]]
- [[_COMMUNITY_Community 93|Community 93]]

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

## Communities (94 total, 14 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.17
Nodes (16): display_get_brightness(), anim_run(), art_fade_in(), boot_done(), bright_ramp(), idle_dim_level(), idle_orbit(), idle_relight() (+8 more)

### Community 1 - "Community 1"
Cohesion: 0.27
Nodes (8): cJSON, on_host_msg(), on_knob(), freertos, on_host_msg(), on_knob(), nvs_flash, task

### Community 3 - "Community 3"
Cohesion: 0.06
Nodes (53): battery_devices(), focus_pid(), get_volume(), hypr_clients(), key_combo(), media_key(), now_playing(), open_app() (+45 more)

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
Cohesion: 0.21
Nodes (22): cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status(), cmd_test() (+14 more)

### Community 9 - "Community 9"
Cohesion: 0.14
Nodes (29): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+21 more)

### Community 10 - "Community 10"
Cohesion: 0.09
Nodes (45): hashlib, current(), _derive(), from_alacritty(), from_colors_toml(), _hex(), load_path(), _load_toml() (+37 more)

### Community 11 - "Community 11"
Cohesion: 0.17
Nodes (21): int, str, focus_pid(), hypr_clients(), ago(), claude_meta(), context_percent(), context_window() (+13 more)

### Community 12 - "Community 12"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Community 13"
Cohesion: 0.11
Nodes (40): glob, bool, float, int, str, battery_devices(), get_volume(), key_combo() (+32 more)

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
Nodes (16): battery_task(), esp_err_t, log_vprintf(), proto_host_alive(), proto_init(), tx_raw(), link_timer_cb(), log_vprintf() (+8 more)

### Community 19 - "Community 19"
Cohesion: 0.15
Nodes (18): esp_err_t, esp_lcd_panel_io, esp_lcd_panel_ops, esp_lcd_st77916, esp_log, esp_lvgl_port, backlight_init(), esp_err_t (+10 more)

### Community 20 - "Community 20"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "Community 22"
Cohesion: 0.16
Nodes (15): dataclasses, focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude(), _osascript() (+7 more)

### Community 23 - "Community 23"
Cohesion: 0.07
Nodes (64): esp_random, boot_anim_start(), lv_event_t, lv_font_t, lv_obj_t, lv_timer_t, cl(), cyber_build() (+56 more)

### Community 24 - "Community 24"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "Community 25"
Cohesion: 0.15
Nodes (30): math, arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell() (+22 more)

### Community 26 - "Community 26"
Cohesion: 0.08
Nodes (43): base64, esp_heap_caps, esp_system, firmware_main_proto, art_xfade_done(), bt_color(), bt_icon(), bt_idle_fill() (+35 more)

### Community 28 - "Community 28"
Cohesion: 0.19
Nodes (14): Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-…, parse_record(), Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.…, html, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude C, Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTA, Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.  Re, logging (+6 more)

### Community 29 - "Community 29"
Cohesion: 0.21
Nodes (9): adc_cali, adc_cali_scheme, adc_oneshot, battery_init(), esp_err_t, battery_init(), battery_mv(), app_main() (+1 more)

### Community 30 - "Community 30"
Cohesion: 0.25
Nodes (14): esp_err_t, i2c_master_bus_handle_t, haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr() (+6 more)

### Community 31 - "Community 31"
Cohesion: 0.13
Nodes (14): asyncio, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude…, Hook sessions whose terminal is gone (killed, SessionEnd never fired) must not…, ago(), claude_meta(), context_percent(), _pct(), plan_usage() (+6 more)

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
Cohesion: 0.31
Nodes (21): cJSON, art_begin(), art_chunk(), art_end(), ask_find(), home_art_colors(), json_has(), json_int() (+13 more)

### Community 38 - "Community 38"
Cohesion: 0.11
Nodes (21): str, bool, float, build_launcher_app(), cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run() (+13 more)

### Community 39 - "Community 39"
Cohesion: 0.11
Nodes (29): appkit, bool, float, int, str, _applescript_now_playing(), battery_devices(), get_volume() (+21 more)

### Community 40 - "Community 40"
Cohesion: 0.32
Nodes (4): Connection, NotificationReader, Returns new notifications from allowed apps since the previous poll., Notifications on the knob that were cleared on the Mac (their record left the…

### Community 43 - "Community 43"
Cohesion: 0.20
Nodes (15): battery_mv(), app_main(), esp_err_t, i2c_master_bus_handle_t, lv_display_t, i2c_bus_init(), lv_touch_read_cb(), touch_init() (+7 more)

### Community 44 - "Community 44"
Cohesion: 0.05
Nodes (121): bright_hide_cb(), cJSON, lv_font_t, lv_obj_t, lv_timer_t, cat_tick_cb(), idle_label(), haptic_t (+113 more)

### Community 46 - "Community 46"
Cohesion: 0.10
Nodes (19): agent, created_at, issue, live, machine, max_rounds, recommendation, recommended (+11 more)

### Community 48 - "Community 48"
Cohesion: 0.05
Nodes (31): bool, str, bool, str, The chip came up in the ROM download mode (no firmware running, blank screen).…, bytes, int, Daemon (+23 more)

### Community 51 - "Community 51"
Cohesion: 0.19
Nodes (19): haptic_play(), cJSON, proto_send(), proto_sendf(), btn_event_cb(), lv_event_t, idle_is_media(), idle_media_action() (+11 more)

### Community 53 - "Community 53"
Cohesion: 0.21
Nodes (7): esp_timer, esp_err_t, knob_init(), gpio, knob_cb_t, knob_init(), queue

### Community 54 - "Community 54"
Cohesion: 0.17
Nodes (11): Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol, build_keys(), focus_mark(), keys_focus(), keys_set() (+3 more)

### Community 55 - "Community 55"
Cohesion: 0.39
Nodes (8): describe_tool(), handle(), main(), Claude Code hook entry point: `knobpilot hook` reads the hook JSON on stdin.…, _short(), _tool_title(), socket, sys

### Community 56 - "Community 56"
Cohesion: 0.27
Nodes (8): build_launcher_app(), cmd_install_service(), _install_systemd(), Runs the daemon at login and keeps it alive (launchd agent on macOS, systemd…, Builds /Applications/KnobPilot.app around host/macos/launcher.c so macOS…, load(), User config at ~/.knobpilot/config.json (created with defaults on first run)., ensure_home()

### Community 57 - "Community 57"
Cohesion: 0.18
Nodes (14): _newest_live(), str, In-game performance (FPS, frame time, GPU load) from MangoHud's live CSV log.…, {"game", "fps", "frametime_ms", "gpu_load", "gpu_temp", "vram_gb"} of the…, _read_header_and_tail(), sample(), test_mangohud_sample_live_and_stale(), _newest_live() (+6 more)

### Community 58 - "Community 58"
Cohesion: 0.42
Nodes (8): int, str, describe_tool(), handle(), main(), Claude Code hook entry point: `knobpilot hook` reads the hook JSON on stdin.  Fa, _short(), _tool_title()

### Community 59 - "Community 59"
Cohesion: 0.12
Nodes (7): str, match_app(), parse_notify(), apps keys are lowercase names (\"discord\", \"vesktop\", \"telegram\"); substrin, body = Notify(app_name, replaces_id, app_icon, summary, body, actions, hints, ex, Off-Linux tests for the Omarchy backend parsers (run: python -m pytest host/test, test_notify_parse()

### Community 60 - "Community 60"
Cohesion: 0.31
Nodes (8): _agy_file_reset(), agy_usage(), Latest quota reset time (epoch) any 429 line of this log announces; 0 if none., Antigravity exposes no usage percentage locally; the only quota fact it logs is…, _agy_log(), Antigravity quota from CLI logs, MangoHud FPS from its CSV log, ring track…, test_agy_quota_reached_then_reset(), test_agy_without_quota_error_reports_nothing()

### Community 61 - "Community 61"
Cohesion: 0.39
Nodes (8): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render(), usage_select(), usage_text()

### Community 62 - "Community 62"
Cohesion: 0.32
Nodes (8): ask_remove(), claude_add_event(), feed_add(), ov_answer(), ov_btn_cb(), ov_render_choice(), ov_show_current(), ov_tick_cb()

### Community 63 - "Community 63"
Cohesion: 0.25
Nodes (7): detail, focus, id, project, t, timeout, tool

### Community 64 - "Community 64"
Cohesion: 0.25
Nodes (7): detail, focus, id, project, t, timeout, tool

### Community 65 - "Community 65"
Cohesion: 0.29
Nodes (4): Device, find_port(), Returns (port, warning)., Owns the serial port, reconnects on unplug, and delivers parsed messages to…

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
Cohesion: 0.12
Nodes (9): float, str, _rate(), System stats for the System page., Stats, _rate(), System stats for the System page., Platform backend: macos.py on a Mac, linux.py elsewhere (Omarchy / Hyprland). (+1 more)

### Community 71 - "Community 71"
Cohesion: 0.50
Nodes (3): gauges, net, t

### Community 76 - "Community 76"
Cohesion: 0.46
Nodes (7): bool, _host_app(), _is_agy(), _is_agy_name(), _is_claude(), An interactive Antigravity CLI (`agy` / `antigravity`). Its language server and, Process

### Community 77 - "Community 77"
Cohesion: 0.36
Nodes (8): float, _agy_file_reset(), agy_usage(), plan_usage(), Newest rate_limits any session reported: {"h5": %, "d7": %} (keys only when know, Latest quota reset time (epoch) any 429 line of this log announces; 0 if none., Antigravity exposes no usage percentage locally; the only quota fact it logs is, _span()

### Community 78 - "Community 78"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 79 - "Community 79"
Cohesion: 0.36
Nodes (6): cmd_install_service(), _install_systemd(), Runs the daemon at login and keeps it alive (launchd agent on macOS, systemd use, load(), User config at ~/.knobpilot/config.json (created with defaults on first run)., ensure_home()

### Community 80 - "Community 80"
Cohesion: 0.29
Nodes (6): Cihaz bağlamı (persona'ya ek), Görevler, Issue #6 — Game Modu · görev listesi, İstek (issue), Ortak sahte durum, Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

### Community 81 - "Community 81"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 82 - "Community 82"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 83 - "Community 83"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 84 - "Community 84"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 85 - "Community 85"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 86 - "Community 86"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 87 - "Community 87"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 88 - "Community 88"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 89 - "Community 89"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 90 - "Community 90"
Cohesion: 0.29
Nodes (6): akis_bulgulari, akis_puani, ekranlar, gorev_puanlari, inceleyici, ozet

### Community 91 - "Community 91"
Cohesion: 0.33
Nodes (5): device_kind(), Icon on the knob: kb / mouse / hs (headset) / bt (anything else). The name…, Peripheral batteries every 60 s (and at once after the knob (re)boots: sig…, Idle-face label: drop a leading vendor word, keep it under ~8 chars ("Logitech…, short_device_name()

### Community 92 - "Community 92"
Cohesion: 0.40
Nodes (4): context_window(), Denominator matching Claude Code's own context %: on 1M-window models (Claude…, Latest title (custom-title from /rename, else ai-title) and the main thread's…, _scan_transcript()

### Community 93 - "Community 93"
Cohesion: 0.50
Nodes (4): display_backlight_on(), display_set_brightness(), anim_bright_cb(), backlight_on_cb()

## Knowledge Gaps
- **292 isolated node(s):** `Puanlar (akış puanı · görev ortalaması, 1–5)`, `Yönler`, `Öneri: v1 Üst kat`, `Uygulamada yapılacak cila (Tur 2 bulgularından)`, `Uygulama notları` (+287 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **14 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 2` to `Community 8`, `Community 91`, `Community 70`, `Community 31`?**
  _High betweenness centrality (0.032) - this node is a cross-community bridge._
- **Why does `Daemon` connect `Community 48` to `Community 28`, `Community 38`?**
  _High betweenness centrality (0.024) - this node is a cross-community bridge._
- **Why does `haptic_play()` connect `Community 51` to `Community 0`, `Community 37`, `Community 43`, `Community 44`, `Community 30`, `Community 62`?**
  _High betweenness centrality (0.015) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `Daemon` (e.g. with `str` and `Device`) actually correct?**
  _`Daemon` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `Puanlar (akış puanı · görev ortalaması, 1–5)`, `Yönler`, `Öneri: v1 Üst kat` to the rest of the system?**
  _415 weakly-connected nodes found - possible documentation gaps or missing edges._