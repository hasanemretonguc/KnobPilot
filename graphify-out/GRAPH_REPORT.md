# Graph Report - KnobPilot  (2026-12-06)

## Corpus Check
- 63 files · ~33,880 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 8 file(s) not represented in the graph (top: (none) 4, .toml 2, .lock 1)

## Summary
- 768 nodes · 1529 edges · 49 communities (30 shown, 19 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 89 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `67251242`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- ui_on_knob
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
- boot_anim.c
- resources
- haptic_play
- label
- statusline-tee.sh
- notifications.py
- battery.c
- haptic.c
- main.c
- dependencies
- project.yaml
- knobpilot
- ui-fit-snap.sh
- knob.c
- anim_run
- lv_timer_t

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 32 edges
3. `label()` - 23 edges
4. `haptic_play()` - 17 edges
5. `ui_init()` - 17 edges
6. `json_str()` - 16 edges
7. `_run()` - 15 edges
8. `anim_run()` - 15 edges
9. `main()` - 15 edges
10. `resources` - 15 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `sym_from_name()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c
- `on_ask()` --calls--> `display_get_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c

## Import Cycles
- None detected.

## Communities (49 total, 19 thin omitted)

### Community 0 - "ui_on_knob"
Cohesion: 0.20
Nodes (14): display_get_brightness(), bright_ramp(), focus_mark(), home_render_volume(), idle_dim_level(), idle_orbit(), idle_relight(), idle_show() (+6 more)

### Community 1 - "app_main"
Cohesion: 0.28
Nodes (4): app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 2 - "Daemon"
Cohesion: 0.11
Nodes (3): Daemon, device_kind(), short_device_name()

### Community 3 - "linux.py"
Cohesion: 0.08
Nodes (34): battery_devices(), get_volume(), key_combo(), media_key(), now_playing(), open_app(), _osd(), parse_bluetoothctl_info() (+26 more)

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
Cohesion: 0.10
Nodes (16): arc_glide(), art_xfade_done(), build_chrome(), cat_set_cpu(), ctx_render(), ctx_value(), idle_art_xfade_done(), idle_gone_cb() (+8 more)

### Community 10 - "theme.py"
Cohesion: 0.15
Nodes (14): current(), _derive(), from_alacritty(), from_colors_toml(), _hex(), load_path(), _load_toml(), luminance() (+6 more)

### Community 11 - "KnobPilot wire protocol"
Cohesion: 0.50
Nodes (3): Claude Code approval flow, Knob → host, KnobPilot wire protocol

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "ui_on_host_msg"
Cohesion: 0.34
Nodes (19): art_begin(), art_chunk(), ask_find(), bt_set(), json_has(), json_int(), json_str(), on_app_msg() (+11 more)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 17 - "proto.c"
Cohesion: 0.18
Nodes (5): log_vprintf(), proto_host_alive(), proto_send(), tx_raw(), link_timer_cb()

### Community 19 - "display.c"
Cohesion: 0.17
Nodes (3): backlight_init(), display_init(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "sessions.py"
Cohesion: 0.05
Nodes (31): _newest_live(), _read_header_and_tail(), sample(), focus_pid(), hypr_clients(), ago(), _agy_file_reset(), agy_usage() (+23 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.14
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "haptic_play"
Cohesion: 0.23
Nodes (14): haptic_play(), btn_event_cb(), idle_is_media(), idle_media_action(), idle_tap_cb(), key_event_cb(), keys_center_cb(), on_control() (+6 more)

### Community 26 - "label"
Cohesion: 0.16
Nodes (26): bt_color(), bt_icon(), bt_idle_fill(), build_bt(), build_claude(), build_home(), build_idle(), build_inbox() (+18 more)

### Community 28 - "notifications.py"
Cohesion: 0.06
Nodes (8): Device, find_port(), DbusNotificationReader, match_app(), NotificationReader, parse_notify(), parse_record(), test_notify_parse()

### Community 29 - "battery.c"
Cohesion: 0.22
Nodes (3): battery_init(), battery_mv(), battery_task()

### Community 30 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

### Community 31 - "main.c"
Cohesion: 0.18
Nodes (4): on_host_msg(), on_knob(), lv_touch_read_cb(), touch_read()

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 46 - "anim_run"
Cohesion: 0.18
Nodes (9): Host → knob, proto_sendf(), anim_run(), art_end(), art_fade_in(), boot_done(), home_art_colors(), snap_send() (+1 more)

### Community 51 - "lv_timer_t"
Cohesion: 0.15
Nodes (13): display_backlight_on(), display_set_brightness(), anim_bright_cb(), ask_remove(), backlight_on_cb(), bright_hide_cb(), cat_tick_cb(), ov_answer() (+5 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 305 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **19 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `sessions.py`?**
  _High betweenness centrality (0.062) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `Daemon` be split into smaller, more focused modules?**
  _Cohesion score 0.10676532769556026 - nodes in this community are weakly interconnected._
- **Why does `haptic_play()` connect `haptic_play` to `ui_on_knob`, `app_main`, `ui_on_host_msg`, `lv_timer_t`, `haptic.c`?**
  _High betweenness centrality (0.030) - this node is a cross-community bridge._
- **Should `linux.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07535460992907801 - nodes in this community are weakly interconnected._
- **Why does `ui_on_host_msg()` connect `ui_on_host_msg` to `ui_on_knob`, `ui.c`, `anim_run`, `lv_timer_t`, `boot_anim.c`, `battery.c`, `haptic.c`, `main.c`?**
  _High betweenness centrality (0.021) - this node is a cross-community bridge._