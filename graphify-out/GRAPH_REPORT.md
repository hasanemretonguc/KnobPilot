# Graph Report - KnobPilot  (2026-12-08)

## Corpus Check
- 83 files · ~68,527 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 8 file(s) not represented in the graph (top: (none) 4, .toml 2, .lock 1)

## Summary
- 930 nodes · 1904 edges · 60 communities (39 shown, 21 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 100 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `9177de8d`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- anim_run
- main.c
- Daemon
- linux.py
- resources
- resources
- macos.py
- ui-fit-gate.sh
- cli.py
- gen_r1.py
- theme.py
- test_linux_parsers.py
- resources
- Issue #6 — Game Modu · görev listesi
- KnobPilot
- graphify-bootstrap.sh
- proto.c
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- os
- boot_anim.c
- resources
- gen_r2.py
- ui.c
- statusline-tee.sh
- notifications.py
- battery.c
- haptic.c
- daemon.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- cJSON
- Issue #6 — Game Modu · tasarım özeti
- DbusNotificationReader
- NotificationReader
- ui-fit-snap.sh
- app_main
- label
- parse_sonora_queue
- claude_meta
- stats.py
- ui_on_knob
- KnobPilot wire protocol
- os
- idle_refresh

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 37 edges
2. `ui_on_host_msg()` - 35 edges
3. `label()` - 25 edges
4. `haptic_play()` - 22 edges
5. `ui_init()` - 18 edges
6. `anim_run()` - 17 edges
7. `json_str()` - 17 edges
8. `_run()` - 15 edges
9. `main()` - 15 edges
10. `resources` - 15 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Uygulamada yapılacak cila (Tur 2 bulgularından)` --references--> `proto_host_alive()`  [INFERRED]
  design/issue-6/OZET.md → firmware/main/proto.c
- `Host → knob` --references--> `sym_from_name()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `anim_bright_cb()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c

## Import Cycles
- None detected.

## Communities (60 total, 21 thin omitted)

### Community 0 - "anim_run"
Cohesion: 0.12
Nodes (23): display_get_brightness(), anim_run(), art_end(), art_fade_in(), boot_done(), bright_ramp(), game_badge_render(), game_open() (+15 more)

### Community 1 - "main.c"
Cohesion: 0.13
Nodes (4): on_host_msg(), on_knob(), lv_touch_read_cb(), touch_read()

### Community 2 - "Daemon"
Cohesion: 0.08
Nodes (5): Daemon, device_kind(), short_device_name(), Device, find_port()

### Community 3 - "linux.py"
Cohesion: 0.16
Nodes (19): get_volume(), media_key(), now_playing(), open_app(), _osd(), parse_players(), parse_wpctl_volume(), pick_player() (+11 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.06
Nodes (20): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), _applescript_now_playing(), battery_devices(), get_volume() (+12 more)

### Community 8 - "cli.py"
Cohesion: 0.15
Nodes (21): cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status(), cmd_test() (+13 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.14
Nodes (16): current(), _derive(), from_alacritty(), from_colors_toml(), _hex(), load_path(), _load_toml(), luminance() (+8 more)

### Community 11 - "test_linux_parsers.py"
Cohesion: 0.18
Nodes (7): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_upower_peripheral_battery()

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Issue #6 — Game Modu · görev listesi"
Cohesion: 0.29
Nodes (6): Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #6 — Game Modu · görev listesi, Ortak sahte durum, Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 17 - "proto.c"
Cohesion: 0.16
Nodes (6): Uygulamada yapılacak cila (Tur 2 bulgularından), log_vprintf(), proto_host_alive(), proto_send(), tx_raw(), link_timer_cb()

### Community 19 - "display.c"
Cohesion: 0.15
Nodes (3): backlight_init(), display_init(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "os"
Cohesion: 0.13
Nodes (15): focus_pid(), hypr_clients(), context_percent(), focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name() (+7 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.15
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "ui.c"
Cohesion: 0.07
Nodes (26): display_backlight_on(), proto_sendf(), anim_bright_cb(), art_xfade_done(), ask_remove(), backlight_on_cb(), bright_hide_cb(), cat_set_cpu() (+18 more)

### Community 28 - "notifications.py"
Cohesion: 0.15
Nodes (7): key_combo(), wtype_args(), match_app(), parse_notify(), parse_record(), test_notify_parse(), test_wtype_args()

### Community 29 - "battery.c"
Cohesion: 0.22
Nodes (3): battery_init(), battery_mv(), battery_task()

### Community 30 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

### Community 31 - "daemon.py"
Cohesion: 0.10
Nodes (7): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), ensure_home(), ago(), read_status()

### Community 32 - "_hypr_window"
Cohesion: 0.06
Nodes (33): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+25 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "cJSON"
Cohesion: 0.28
Nodes (22): display_set_brightness(), art_begin(), art_chunk(), ask_find(), bt_set(), game_render_media(), json_has(), json_int() (+14 more)

### Community 38 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.29
Nodes (6): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Yönler, Öneri: v1 Üst kat

### Community 43 - "app_main"
Cohesion: 0.20
Nodes (5): knob_init(), app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 44 - "label"
Cohesion: 0.15
Nodes (29): bt_color(), bt_icon(), bt_idle_fill(), build_bt(), build_claude(), build_game(), build_home(), build_idle() (+21 more)

### Community 45 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 46 - "claude_meta"
Cohesion: 0.25
Nodes (3): claude_meta(), context_window(), _scan_transcript()

### Community 51 - "ui_on_knob"
Cohesion: 0.17
Nodes (22): haptic_play(), btn_event_cb(), build_chrome(), game_badge_cb(), game_card_set(), game_chrome(), game_drop(), game_end() (+14 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.33
Nodes (5): Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol, sym_from_name()

### Community 57 - "os"
Cohesion: 0.10
Nodes (17): write(), write(), duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker (+9 more)

### Community 61 - "idle_refresh"
Cohesion: 0.23
Nodes (13): arc_glide(), ctx_render(), ctx_value(), focus_mark(), idle_refresh(), keys_focus(), list_focus_move(), on_msg_gone() (+5 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 356 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **21 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `stats.py`, `daemon.py`?**
  _High betweenness centrality (0.051) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `anim_run` be split into smaller, more focused modules?**
  _Cohesion score 0.12 - nodes in this community are weakly interconnected._
- **Why does `haptic_play()` connect `ui_on_knob` to `anim_run`, `cJSON`, `app_main`, `ui.c`, `idle_refresh`, `haptic.c`?**
  _High betweenness centrality (0.026) - this node is a cross-community bridge._
- **Should `main.c` be split into smaller, more focused modules?**
  _Cohesion score 0.13450292397660818 - nodes in this community are weakly interconnected._
- **Why does `Device` connect `Daemon` to `daemon.py`?**
  _High betweenness centrality (0.016) - this node is a cross-community bridge._