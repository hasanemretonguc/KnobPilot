# Graph Report - KnobPilot  (2026-12-04)

## Corpus Check
- 32 files · ~15,724 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 320 nodes · 676 edges · 19 communities (16 shown, 3 thin omitted)
- Extraction: 90% EXTRACTED · 10% INFERRED · 0% AMBIGUOUS · INFERRED: 65 edges (avg confidence: 0.7)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `e8e9a585`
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
- [[_COMMUNITY_Community 18|Community 18]]

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 33 edges
2. `ui_on_host_msg()` - 23 edges
3. `Device` - 16 edges
4. `label()` - 15 edges
5. `cJSON` - 15 edges
6. `haptic_play()` - 14 edges
7. `lv_obj_t` - 14 edges
8. `json_str()` - 14 edges
9. `app_main()` - 12 edges
10. `ui_init()` - 12 edges

## Surprising Connections (you probably didn't know these)
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c
- `str` --uses--> `Daemon`  [INFERRED]
  host/knobpilot/cli.py → host/knobpilot/daemon.py
- `battery_task()` --calls--> `battery_mv()`  [INFERRED]
  firmware/main/main.c → firmware/main/battery.c
- `ui_on_host_msg()` --calls--> `battery_mv()`  [INFERRED]
  firmware/main/ui.c → firmware/main/battery.c
- `ui_on_host_msg()` --calls--> `haptic_effect()`  [INFERRED]
  firmware/main/ui.c → firmware/main/haptic.c

## Import Cycles
- None detected.

## Communities (19 total, 3 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.11
Nodes (54): cJSON, lv_event_t, haptic_t, lv_timer_t, display_get_brightness(), display_set_brightness(), haptic_play(), art_begin() (+46 more)

### Community 1 - "Community 1"
Cohesion: 0.07
Nodes (33): esp_err_t, esp_err_t, lv_display_t, lv_event_t, esp_err_t, i2c_master_bus_handle_t, esp_err_t, cJSON (+25 more)

### Community 2 - "Community 2"
Cohesion: 0.10
Nodes (13): Connection, bool, str, bytes, str, Daemon, NotificationReader, parse_record() (+5 more)

### Community 3 - "Community 3"
Cohesion: 0.09
Nodes (30): str, bool, float, int, str, cmd_hook(), cmd_install_hooks(), cmd_install_service() (+22 more)

### Community 4 - "Community 4"
Cohesion: 0.12
Nodes (19): bool, float, int, str, float, str, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude C, ago() (+11 more)

### Community 5 - "Community 5"
Cohesion: 0.15
Nodes (23): bool, float, int, str, _applescript_now_playing(), get_volume(), _installed(), key_combo() (+15 more)

### Community 6 - "Community 6"
Cohesion: 0.21
Nodes (23): lv_display_t, lv_align_t, lv_color_t, lv_font_t, lv_obj_t, build_claude(), build_home(), build_idle() (+15 more)

### Community 7 - "Community 7"
Cohesion: 0.17
Nodes (8): bool, str, Device, find_port(), Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTA, Returns (port, warning)., Owns the serial port, reconnects on unplug, and delivers parsed messages to on_m, Serial

### Community 8 - "Community 8"
Cohesion: 0.22
Nodes (12): cJSON, esp_err_t, battery_task(), log_vprintf(), proto_host_alive(), proto_init(), proto_send(), proto_sendf() (+4 more)

### Community 9 - "Community 9"
Cohesion: 0.36
Nodes (7): bytes, str, fetch(), _music_art(), Album art for the Home page background: fetch, crop, blur, darken, encode as RGB, _spotify_art(), to_rgb565()

### Community 10 - "Community 10"
Cohesion: 0.33
Nodes (5): Claude Code hooks, Firmware, Hardware notes, Host daemon (macOS), KnobPilot

### Community 11 - "Community 11"
Cohesion: 0.40
Nodes (4): Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol

### Community 12 - "Community 12"
Cohesion: 0.60
Nodes (4): compose(), main(), Generates firmware/main/cat_frames.c: an original pixel-art running cat (A8 alph, render()

### Community 13 - "Community 13"
Cohesion: 0.50
Nodes (3): hooks, PreToolUse, SessionStart

## Knowledge Gaps
- **45 isolated node(s):** `graphify-autopush.sh script`, `graphify-bootstrap.sh script`, `PATH`, `PreToolUse`, `SessionStart` (+40 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **3 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 2` to `Community 3`, `Community 4`, `Community 7`?**
  _High betweenness centrality (0.073) - this node is a cross-community bridge._
- **Why does `app_main()` connect `Community 1` to `Community 0`, `Community 8`, `Community 6`?**
  _High betweenness centrality (0.034) - this node is a cross-community bridge._
- **Why does `Device` connect `Community 7` to `Community 2`, `Community 4`?**
  _High betweenness centrality (0.027) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `str` and `Device`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `Device` (e.g. with `bool` and `str`) actually correct?**
  _`Device` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `graphify-autopush.sh script`, `graphify-bootstrap.sh script`, `PATH` to the rest of the system?**
  _64 weakly-connected nodes found - possible documentation gaps or missing edges._