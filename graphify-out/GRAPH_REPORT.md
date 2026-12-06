# Graph Report - KnobPilot  (2026-12-06)

## Corpus Check
- 59 files · ~29,001 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 8 file(s) not represented in the graph (top: (none) 4, .toml 2, .lock 1)

## Summary
- 698 nodes · 1371 edges · 43 communities (27 shown, 16 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 85 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `fc9f5a20`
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
- ov_answer
- battery.c
- haptic.c
- idle_refresh
- dependencies
- project.yaml
- knobpilot
- ui-fit-snap.sh
- knob.c

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 35 edges
2. `ui_on_host_msg()` - 30 edges
3. `label()` - 20 edges
4. `haptic_play()` - 17 edges
5. `json_str()` - 15 edges
6. `ui_init()` - 15 edges
7. `main()` - 15 edges
8. `resources` - 15 edges
9. `actions` - 15 edges
10. `anim_run()` - 14 edges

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

## Communities (43 total, 16 thin omitted)

### Community 0 - "anim_run"
Cohesion: 0.12
Nodes (20): display_get_brightness(), anim_run(), art_fade_in(), bright_hide_cb(), bright_ramp(), cat_tick_cb(), home_render_volume(), idle_dim_level() (+12 more)

### Community 1 - "app_main"
Cohesion: 0.28
Nodes (4): app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 2 - "Daemon"
Cohesion: 0.09
Nodes (3): Daemon, Device, find_port()

### Community 3 - "linux.py"
Cohesion: 0.05
Nodes (34): focus_pid(), get_volume(), hypr_clients(), key_combo(), media_key(), now_playing(), open_app(), _osd() (+26 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.09
Nodes (16): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), _applescript_now_playing(), get_volume(), _installed() (+8 more)

### Community 8 - "cli.py"
Cohesion: 0.07
Nodes (28): build_launcher_app(), cmd_hook(), cmd_install_hooks(), cmd_install_service(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap() (+20 more)

### Community 9 - "ui.c"
Cohesion: 0.09
Nodes (15): anim_bright_cb(), art_xfade_done(), build_chrome(), cat_set_cpu(), focus_mark(), idle_art_xfade_done(), idle_gone_cb(), keys_focus() (+7 more)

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
Nodes (23): Host → knob, display_set_brightness(), proto_sendf(), art_begin(), art_chunk(), art_end(), ask_find(), home_art_colors() (+15 more)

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

### Community 22 - "sessions.py"
Cohesion: 0.05
Nodes (29): _newest_live(), _read_header_and_tail(), sample(), ago(), _agy_file_reset(), agy_usage(), claude_meta(), context_percent() (+21 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "haptic_play"
Cohesion: 0.25
Nodes (12): haptic_effect(), haptic_play(), play_seq(), btn_event_cb(), key_event_cb(), keys_center_cb(), on_control(), queue_tap_cb() (+4 more)

### Community 26 - "label"
Cohesion: 0.19
Nodes (21): build_claude(), build_home(), build_idle(), build_inbox(), build_keys(), build_overlay(), build_queue(), build_system() (+13 more)

### Community 28 - "ov_answer"
Cohesion: 0.40
Nodes (6): ask_remove(), ov_answer(), ov_btn_cb(), ov_render_choice(), ov_show_current(), ov_tick_cb()

### Community 29 - "battery.c"
Cohesion: 0.22
Nodes (3): battery_init(), battery_mv(), battery_task()

### Community 30 - "haptic.c"
Cohesion: 0.57
Nodes (4): haptic_init(), haptic_task(), rd(), wr()

### Community 31 - "idle_refresh"
Cohesion: 0.39
Nodes (8): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render(), usage_select(), usage_text()

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 285 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **16 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `sessions.py`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `anim_run` be split into smaller, more focused modules?**
  _Cohesion score 0.12318840579710146 - nodes in this community are weakly interconnected._
- **Why does `haptic_play()` connect `haptic_play` to `anim_run`, `app_main`, `ui_on_host_msg`, `ov_answer`, `haptic.c`?**
  _High betweenness centrality (0.034) - this node is a cross-community bridge._
- **Should `Daemon` be split into smaller, more focused modules?**
  _Cohesion score 0.08784313725490196 - nodes in this community are weakly interconnected._
- **Why does `Device` connect `Daemon` to `cli.py`, `sessions.py`?**
  _High betweenness centrality (0.020) - this node is a cross-community bridge._