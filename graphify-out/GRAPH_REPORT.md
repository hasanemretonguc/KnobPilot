# Graph Report - KnobPilot  (2026-12-04)

## Corpus Check
- 40 files · ~22,516 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 462 nodes · 1116 edges · 21 communities (16 shown, 5 thin omitted)
- Extraction: 93% EXTRACTED · 7% INFERRED · 0% AMBIGUOUS · INFERRED: 75 edges (avg confidence: 0.7)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b4a4885a`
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
- [[_COMMUNITY_Community 10|Community 10]]
- [[_COMMUNITY_Community 11|Community 11]]
- [[_COMMUNITY_Community 13|Community 13]]
- [[_COMMUNITY_Community 14|Community 14]]
- [[_COMMUNITY_Community 15|Community 15]]
- [[_COMMUNITY_Community 18|Community 18]]
- [[_COMMUNITY_Community 19|Community 19]]
- [[_COMMUNITY_Community 21|Community 21]]
- [[_COMMUNITY_Community 22|Community 22]]
- [[_COMMUNITY_Community 27|Community 27]]

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 30 edges
3. `cJSON` - 18 edges
4. `label()` - 17 edges
5. `Device` - 17 edges
6. `cJSON` - 16 edges
7. `json_str()` - 16 edges
8. `lv_obj_t` - 15 edges
9. `ui_init()` - 15 edges
10. `haptic_play()` - 14 edges

## Surprising Connections (you probably didn't know these)
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c
- `ui_on_host_msg()` --calls--> `battery_mv()`  [INFERRED]
  firmware/main/ui.c → firmware/main/battery.c
- `app_main()` --calls--> `haptic_init()`  [INFERRED]
  firmware/main/main.c → firmware/main/haptic.c
- `ui_on_host_msg()` --calls--> `haptic_effect()`  [INFERRED]
  firmware/main/ui.c → firmware/main/haptic.c
- `app_main()` --calls--> `haptic_play()`  [INFERRED]
  firmware/main/main.c → firmware/main/haptic.c

## Import Cycles
- None detected.

## Communities (21 total, 5 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.08
Nodes (92): cJSON, cJSON, lv_display_t, lv_align_t, lv_anim_completed_cb_t, lv_anim_exec_xcb_t, lv_anim_path_cb_t, lv_anim_t (+84 more)

### Community 1 - "Community 1"
Cohesion: 0.07
Nodes (39): esp_err_t, esp_err_t, esp_err_t, lv_display_t, lv_event_t, esp_err_t, cJSON, cJSON (+31 more)

### Community 2 - "Community 2"
Cohesion: 0.06
Nodes (26): Connection, bool, str, bytes, str, float, str, Daemon (+18 more)

### Community 3 - "Community 3"
Cohesion: 0.08
Nodes (35): str, bool, float, int, str, build_launcher_app(), cmd_hook(), cmd_install_hooks() (+27 more)

### Community 4 - "Community 4"
Cohesion: 0.17
Nodes (26): bool, float, int, str, focus_pid(), get_volume(), hypr_clients(), key_combo() (+18 more)

### Community 5 - "Community 5"
Cohesion: 0.15
Nodes (23): bool, float, int, str, _applescript_now_playing(), get_volume(), _installed(), key_combo() (+15 more)

### Community 6 - "Community 6"
Cohesion: 0.20
Nodes (20): esp_err_t, i2c_master_bus_handle_t, lv_event_t, haptic_t, lv_event_t, haptic_effect(), haptic_init(), haptic_play() (+12 more)

### Community 7 - "Community 7"
Cohesion: 0.16
Nodes (9): bool, str, Device, find_port(), Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTA, The chip came up in the ROM download mode (no firmware running, blank screen)., Returns (port, warning)., Owns the serial port, reconnects on unplug, and delivers parsed messages to on_m (+1 more)

### Community 8 - "Community 8"
Cohesion: 0.13
Nodes (29): bool, float, int, Path, str, Image, current(), _derive() (+21 more)

### Community 10 - "Community 10"
Cohesion: 0.29
Nodes (7): Claude Code hooks, Claude usage on the knob, Firmware, Hardware notes, Host daemon (Linux / Omarchy), Host daemon (macOS), KnobPilot

### Community 11 - "Community 11"
Cohesion: 0.40
Nodes (4): Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol

### Community 13 - "Community 13"
Cohesion: 0.50
Nodes (3): hooks, PreToolUse, SessionStart

### Community 19 - "Community 19"
Cohesion: 0.38
Nodes (9): bytes, str, fetch(), _music_art(), Album art for the Home page background: fetch, crop, blur, darken, encode as RGB, MPRIS mpris:artUrl: file:// (browsers, local players) or http(s) (Spotify)., _spotify_art(), to_rgb565() (+1 more)

### Community 22 - "Community 22"
Cohesion: 0.12
Nodes (32): bool, float, bool, float, int, str, int, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude C (+24 more)

## Knowledge Gaps
- **53 isolated node(s):** `PreToolUse`, `SessionStart`, `esp_err_t`, `lv_event_t`, `esp_err_t` (+48 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **5 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 2` to `Community 3`, `Community 22`, `Community 7`?**
  _High betweenness centrality (0.104) - this node is a cross-community bridge._
- **Why does `Path` connect `Community 8` to `Community 3`?**
  _High betweenness centrality (0.060) - this node is a cross-community bridge._
- **Why does `build_launcher_app()` connect `Community 3` to `Community 8`?**
  _High betweenness centrality (0.039) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `Daemon` (e.g. with `str` and `Device`) actually correct?**
  _`Daemon` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `Device` (e.g. with `bool` and `str`) actually correct?**
  _`Device` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PreToolUse`, `SessionStart`, `esp_err_t` to the rest of the system?**
  _94 weakly-connected nodes found - possible documentation gaps or missing edges._