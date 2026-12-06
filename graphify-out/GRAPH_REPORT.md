# Graph Report - KnobPilot  (2026-12-06)

## Corpus Check
- 61 files · ~30,673 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 8 file(s) not represented in the graph (top: (none) 4, .toml 2, .lock 1)

## Summary
- 724 nodes · 1432 edges · 50 communities (31 shown, 19 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 86 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `6e5bf354`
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
- haptic.c
- idle_refresh
- dependencies
- project.yaml
- knobpilot
- notifications.py
- ui-fit-snap.sh
- NotificationReader
- knob.c
- test_linux_parsers.py
- ui_on_knob
- parse_wpctl_volume
- parse_sonora_queue
- wtype_args

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 31 edges
3. `label()` - 23 edges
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

## Communities (50 total, 19 thin omitted)

### Community 0 - "anim_run"
Cohesion: 0.16
Nodes (15): display_get_brightness(), anim_run(), art_fade_in(), bright_ramp(), idle_dim_level(), idle_is_media(), idle_media_action(), idle_orbit() (+7 more)

### Community 1 - "app_main"
Cohesion: 0.22
Nodes (5): battery_init(), app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 3 - "linux.py"
Cohesion: 0.19
Nodes (17): get_volume(), media_key(), now_playing(), open_app(), _osd(), parse_players(), pick_player(), play_queue_item() (+9 more)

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
Cohesion: 0.09
Nodes (28): build_launcher_app(), cmd_hook(), cmd_install_hooks(), cmd_install_service(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap() (+20 more)

### Community 9 - "ui.c"
Cohesion: 0.09
Nodes (19): anim_bright_cb(), art_xfade_done(), ask_remove(), bright_hide_cb(), build_chrome(), cat_set_cpu(), cat_tick_cb(), idle_art_xfade_done() (+11 more)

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
Cohesion: 0.26
Nodes (23): Host → knob, display_set_brightness(), art_begin(), art_chunk(), art_end(), ask_find(), focus_mark(), home_art_colors() (+15 more)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 17 - "proto.c"
Cohesion: 0.16
Nodes (8): battery_mv(), battery_task(), log_vprintf(), proto_host_alive(), proto_send(), proto_sendf(), tx_raw(), snap_send()

### Community 19 - "display.c"
Cohesion: 0.15
Nodes (3): backlight_init(), display_init(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "sessions.py"
Cohesion: 0.05
Nodes (30): device_kind(), _newest_live(), _read_header_and_tail(), sample(), focus_pid(), hypr_clients(), ago(), _agy_file_reset() (+22 more)

### Community 23 - "touch.c"
Cohesion: 0.18
Nodes (4): on_host_msg(), on_knob(), lv_touch_read_cb(), touch_read()

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "haptic_play"
Cohesion: 0.36
Nodes (9): haptic_play(), btn_event_cb(), key_event_cb(), keys_center_cb(), queue_tap_cb(), send_btn(), session_tap_cb(), sleep_tap_cb() (+1 more)

### Community 26 - "label"
Cohesion: 0.16
Nodes (26): bt_color(), bt_icon(), bt_idle_fill(), bt_set(), build_bt(), build_claude(), build_home(), build_idle() (+18 more)

### Community 30 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

### Community 31 - "idle_refresh"
Cohesion: 0.39
Nodes (8): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render(), usage_select(), usage_text()

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 40 - "notifications.py"
Cohesion: 0.15
Nodes (4): DbusNotificationReader, match_app(), parse_notify(), parse_record()

### Community 45 - "test_linux_parsers.py"
Cohesion: 0.15
Nodes (8): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_notify_parse(), test_upower_peripheral_battery()

### Community 46 - "ui_on_knob"
Cohesion: 0.29
Nodes (7): build_keys(), home_render_volume(), keys_focus(), keys_set(), list_focus_move(), sym_from_name(), ui_on_knob()

### Community 47 - "parse_wpctl_volume"
Cohesion: 0.50
Nodes (3): parse_wpctl_volume(), toggle_mic(), test_wpctl_volume()

### Community 48 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 49 - "wtype_args"
Cohesion: 0.50
Nodes (3): key_combo(), wtype_args(), test_wtype_args()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 294 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **19 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `sessions.py`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Daemon` be split into smaller, more focused modules?**
  _Cohesion score 0.11498257839721254 - nodes in this community are weakly interconnected._
- **Why does `haptic_play()` connect `haptic_play` to `anim_run`, `app_main`, `ui.c`, `ui_on_host_msg`, `ui_on_knob`, `haptic.c`?**
  _High betweenness centrality (0.034) - this node is a cross-community bridge._
- **Should `resources` be split into smaller, more focused modules?**
  _Cohesion score 0.047619047619047616 - nodes in this community are weakly interconnected._
- **Why does `Device` connect `Device` to `cli.py`, `Daemon`, `sessions.py`?**
  _High betweenness centrality (0.020) - this node is a cross-community bridge._