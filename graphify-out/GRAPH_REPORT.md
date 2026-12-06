# Graph Report - KnobPilot  (2026-12-06)

## Corpus Check
- 60 files · ~30,126 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 8 file(s) not represented in the graph (top: (none) 4, .toml 2, .lock 1)

## Summary
- 717 nodes · 1414 edges · 50 communities (29 shown, 21 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 86 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `90b18291`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- anim_run
- app_main
- Daemon
- linux.py
- resources
- resources
- macos.py
- ui-fit-gate.sh
- cli.py
- ui.c
- theme.py
- KnobPilot wire protocol
- resources
- ui_on_host_msg
- KnobPilot
- graphify-bootstrap.sh
- hw.h
- proto.c
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- sessions.py
- touch.c
- resources
- haptic_play
- label
- statusline-tee.sh
- Device
- battery.c
- haptic.c
- idle_refresh
- dependencies
- project.yaml
- knobpilot
- notifications.py
- ui-fit-snap.sh
- NotificationReader
- knob.c
- battery_devices
- DbusNotificationReader
- now_playing
- parse_sonora_queue
- wtype_args

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 31 edges
3. `label()` - 21 edges
4. `haptic_play()` - 17 edges
5. `json_str()` - 16 edges
6. `ui_init()` - 16 edges
7. `_run()` - 15 edges
8. `main()` - 15 edges
9. `resources` - 15 edges
10. `actions` - 15 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `sym_from_name()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `anim_bright_cb()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (50 total, 21 thin omitted)

### Community 0 - "anim_run"
Cohesion: 0.17
Nodes (13): Host → knob, display_get_brightness(), anim_run(), art_end(), art_fade_in(), bright_ramp(), home_art_colors(), idle_dim_level() (+5 more)

### Community 1 - "app_main"
Cohesion: 0.32
Nodes (4): battery_init(), app_main(), i2c_bus_init(), touch_init()

### Community 3 - "linux.py"
Cohesion: 0.19
Nodes (15): get_volume(), media_key(), open_app(), _osd(), parse_wpctl_volume(), play_queue_item(), _run(), run_shell() (+7 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.08
Nodes (18): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), _applescript_now_playing(), battery_devices(), get_volume() (+10 more)

### Community 8 - "cli.py"
Cohesion: 0.08
Nodes (28): build_launcher_app(), cmd_hook(), cmd_install_hooks(), cmd_install_service(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap() (+20 more)

### Community 9 - "ui.c"
Cohesion: 0.08
Nodes (22): anim_bright_cb(), art_xfade_done(), ask_remove(), bright_hide_cb(), build_chrome(), build_keys(), cat_set_cpu(), cat_tick_cb() (+14 more)

### Community 10 - "theme.py"
Cohesion: 0.15
Nodes (15): current(), _derive(), from_alacritty(), from_colors_toml(), _hex(), load_path(), _load_toml(), luminance() (+7 more)

### Community 11 - "KnobPilot wire protocol"
Cohesion: 0.50
Nodes (3): Claude Code approval flow, Knob → host, KnobPilot wire protocol

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "ui_on_host_msg"
Cohesion: 0.30
Nodes (21): display_set_brightness(), art_begin(), art_chunk(), ask_find(), bt_set(), focus_mark(), json_has(), json_int() (+13 more)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 19 - "display.c"
Cohesion: 0.17
Nodes (3): backlight_init(), display_init(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "sessions.py"
Cohesion: 0.05
Nodes (31): _newest_live(), _read_header_and_tail(), sample(), focus_pid(), hypr_clients(), ago(), _agy_file_reset(), agy_usage() (+23 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "haptic_play"
Cohesion: 0.14
Nodes (21): haptic_play(), proto_send(), proto_sendf(), tx_raw(), btn_event_cb(), home_render_volume(), idle_is_media(), idle_media_action() (+13 more)

### Community 26 - "label"
Cohesion: 0.18
Nodes (22): build_bt(), build_claude(), build_home(), build_idle(), build_inbox(), build_overlay(), build_queue(), build_system() (+14 more)

### Community 29 - "battery.c"
Cohesion: 0.22
Nodes (4): battery_mv(), battery_task(), proto_host_alive(), link_timer_cb()

### Community 30 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

### Community 31 - "idle_refresh"
Cohesion: 0.29
Nodes (10): arc_glide(), bt_color(), bt_idle_text(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render() (+2 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 40 - "notifications.py"
Cohesion: 0.20
Nodes (4): match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 45 - "battery_devices"
Cohesion: 0.25
Nodes (5): battery_devices(), parse_bluetoothctl_info(), parse_upower(), test_bluetoothctl_battery(), test_upower_peripheral_battery()

### Community 47 - "now_playing"
Cohesion: 0.50
Nodes (5): now_playing(), parse_players(), pick_player(), _rank(), test_player_pick_prefers_music_over_browser()

### Community 48 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 49 - "wtype_args"
Cohesion: 0.50
Nodes (3): key_combo(), wtype_args(), test_wtype_args()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 291 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **21 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `theme.py`, `sessions.py`?**
  _High betweenness centrality (0.065) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Daemon` be split into smaller, more focused modules?**
  _Cohesion score 0.11875843454790823 - nodes in this community are weakly interconnected._
- **Why does `haptic_play()` connect `haptic_play` to `app_main`, `ui_on_host_msg`, `haptic.c`, `ui.c`?**
  _High betweenness centrality (0.034) - this node is a cross-community bridge._
- **Should `resources` be split into smaller, more focused modules?**
  _Cohesion score 0.047619047619047616 - nodes in this community are weakly interconnected._
- **Why does `Device` connect `Device` to `cli.py`, `Daemon`, `sessions.py`?**
  _High betweenness centrality (0.020) - this node is a cross-community bridge._