# Graph Report - KnobPilot  (2026-12-06)

## Corpus Check
- 63 files · ~33,880 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 8 file(s) not represented in the graph (top: (none) 4, .toml 2, .lock 1)

## Summary
- 767 nodes · 1529 edges · 53 communities (33 shown, 20 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 89 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `ee74628a`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- anim_run
- touch.c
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
- os
- boot_anim.c
- resources
- haptic_play
- label
- statusline-tee.sh
- notifications.py
- battery.c
- haptic.c
- daemon.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- sessions.py
- NotificationReader
- ui-fit-snap.sh
- idle_refresh
- knob.c
- keys_set
- claude_meta
- ui_on_knob

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 32 edges
3. `label()` - 23 edges
4. `ui_init()` - 17 edges
5. `haptic_play()` - 17 edges
6. `json_str()` - 16 edges
7. `anim_run()` - 15 edges
8. `_run()` - 15 edges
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
- `ui_init()` --calls--> `boot_anim_start()`  [INFERRED]
  firmware/main/ui.c → firmware/main/boot_anim.c

## Import Cycles
- None detected.

## Communities (53 total, 20 thin omitted)

### Community 0 - "anim_run"
Cohesion: 0.14
Nodes (17): display_get_brightness(), anim_run(), boot_done(), bright_hide_cb(), bright_ramp(), cat_tick_cb(), idle_dim_level(), idle_is_media() (+9 more)

### Community 1 - "touch.c"
Cohesion: 0.24
Nodes (4): i2c_bus_init(), lv_touch_read_cb(), touch_init(), touch_read()

### Community 2 - "Daemon"
Cohesion: 0.08
Nodes (5): Daemon, device_kind(), short_device_name(), Device, find_port()

### Community 3 - "linux.py"
Cohesion: 0.06
Nodes (39): battery_devices(), focus_pid(), get_volume(), hypr_clients(), key_combo(), media_key(), now_playing(), open_app() (+31 more)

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
Cohesion: 0.11
Nodes (14): art_xfade_done(), ask_find(), ask_remove(), cat_set_cpu(), claude_add_event(), idle_art_xfade_done(), idle_gone_cb(), on_dismiss() (+6 more)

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
Cohesion: 0.29
Nodes (21): art_begin(), art_chunk(), art_end(), art_fade_in(), focus_mark(), home_art_colors(), json_has(), json_int() (+13 more)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 17 - "proto.c"
Cohesion: 0.18
Nodes (5): log_vprintf(), proto_host_alive(), proto_send(), tx_raw(), link_timer_cb()

### Community 19 - "display.c"
Cohesion: 0.15
Nodes (3): backlight_init(), display_init(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "os"
Cohesion: 0.17
Nodes (9): _newest_live(), _read_header_and_tail(), sample(), _agy_file_reset(), agy_usage(), _agy_log(), test_agy_quota_reached_then_reset(), test_agy_without_quota_error_reports_nothing() (+1 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.10
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "haptic_play"
Cohesion: 0.28
Nodes (11): haptic_play(), btn_event_cb(), build_chrome(), key_event_cb(), keys_center_cb(), queue_tap_cb(), render_dots(), send_btn() (+3 more)

### Community 26 - "label"
Cohesion: 0.16
Nodes (25): bt_color(), bt_icon(), bt_idle_fill(), bt_set(), build_bt(), build_claude(), build_home(), build_idle() (+17 more)

### Community 29 - "battery.c"
Cohesion: 0.17
Nodes (5): battery_init(), battery_mv(), app_main(), battery_task(), proto_init()

### Community 30 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

### Community 31 - "daemon.py"
Cohesion: 0.16
Nodes (4): ago(), read_status(), _rate(), Stats

### Community 32 - "_hypr_window"
Cohesion: 0.20
Nodes (7): _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude(), Session, SessionTracker

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 39 - "sessions.py"
Cohesion: 0.26
Nodes (6): context_percent(), focus(), _osascript(), _pct(), plan_usage(), _span()

### Community 43 - "idle_refresh"
Cohesion: 0.39
Nodes (8): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render(), usage_select(), usage_text()

### Community 46 - "keys_set"
Cohesion: 0.40
Nodes (5): Host → knob, build_keys(), keys_focus(), keys_set(), sym_from_name()

### Community 48 - "claude_meta"
Cohesion: 0.25
Nodes (3): claude_meta(), context_window(), _scan_transcript()

### Community 51 - "ui_on_knob"
Cohesion: 0.20
Nodes (10): display_backlight_on(), display_set_brightness(), proto_sendf(), anim_bright_cb(), backlight_on_cb(), home_render_volume(), list_focus_move(), ov_render_choice() (+2 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 304 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **20 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `daemon.py`?**
  _High betweenness centrality (0.062) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `anim_run` be split into smaller, more focused modules?**
  _Cohesion score 0.14285714285714285 - nodes in this community are weakly interconnected._
- **Why does `haptic_play()` connect `haptic_play` to `anim_run`, `ui.c`, `ui_on_host_msg`, `ui_on_knob`, `battery.c`, `haptic.c`?**
  _High betweenness centrality (0.030) - this node is a cross-community bridge._
- **Should `Daemon` be split into smaller, more focused modules?**
  _Cohesion score 0.07518796992481203 - nodes in this community are weakly interconnected._
- **Why does `ui_on_host_msg()` connect `ui_on_host_msg` to `ui.c`, `idle_refresh`, `hw.h`, `ui_on_knob`, `boot_anim.c`, `haptic_play`, `label`, `battery.c`, `haptic.c`?**
  _High betweenness centrality (0.020) - this node is a cross-community bridge._