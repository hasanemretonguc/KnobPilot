# Graph Report - KnobPilot  (2026-12-04)

## Corpus Check
- 39 files · ~21,373 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 431 nodes · 912 edges · 23 communities (19 shown, 4 thin omitted)
- Extraction: 92% EXTRACTED · 8% INFERRED · 0% AMBIGUOUS · INFERRED: 75 edges (avg confidence: 0.7)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `0ea3b736`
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
- [[_COMMUNITY_Community 20|Community 20]]
- [[_COMMUNITY_Community 21|Community 21]]
- [[_COMMUNITY_Community 22|Community 22]]

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 25 edges
3. `Device` - 17 edges
4. `cJSON` - 16 edges
5. `label()` - 15 edges
6. `lv_obj_t` - 14 edges
7. `json_str()` - 14 edges
8. `_run()` - 14 edges
9. `haptic_play()` - 14 edges
10. `ui_init()` - 13 edges

## Surprising Connections (you probably didn't know these)
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c
- `anim_bright_cb()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c
- `send_btn()` --calls--> `proto_send()`  [INFERRED]
  firmware/main/ui.c → firmware/main/proto.c
- `ov_answer()` --calls--> `proto_send()`  [INFERRED]
  firmware/main/ui.c → firmware/main/proto.c
- `link_timer_cb()` --calls--> `proto_host_alive()`  [INFERRED]
  firmware/main/ui.c → firmware/main/proto.c

## Import Cycles
- None detected.

## Communities (23 total, 4 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.07
Nodes (72): cJSON, haptic_t, lv_anim_completed_cb_t, lv_anim_exec_xcb_t, lv_anim_path_cb_t, lv_anim_t, lv_event_t, lv_timer_t (+64 more)

### Community 1 - "Community 1"
Cohesion: 0.06
Nodes (42): esp_err_t, esp_err_t, lv_display_t, lv_event_t, esp_err_t, i2c_master_bus_handle_t, esp_err_t, cJSON (+34 more)

### Community 2 - "Community 2"
Cohesion: 0.11
Nodes (12): Connection, bool, str, Daemon, DbusNotificationReader, NotificationReader, Same interface as NotificationReader: poll() returns new items, .error says why, Returns new notifications from allowed apps since the previous poll. (+4 more)

### Community 3 - "Community 3"
Cohesion: 0.10
Nodes (30): str, bool, float, int, str, build_launcher_app(), cmd_hook(), cmd_install_hooks() (+22 more)

### Community 4 - "Community 4"
Cohesion: 0.16
Nodes (24): bool, float, int, str, get_volume(), key_combo(), media_key(), now_playing() (+16 more)

### Community 5 - "Community 5"
Cohesion: 0.15
Nodes (23): bool, float, int, str, _applescript_now_playing(), get_volume(), _installed(), key_combo() (+15 more)

### Community 6 - "Community 6"
Cohesion: 0.22
Nodes (22): lv_align_t, lv_color_t, lv_display_t, lv_font_t, lv_obj_t, build_claude(), build_home(), build_idle() (+14 more)

### Community 7 - "Community 7"
Cohesion: 0.16
Nodes (9): bool, str, Device, find_port(), Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTA, The chip came up in the ROM download mode (no firmware running, blank screen)., Returns (port, warning)., Owns the serial port, reconnects on unplug, and delivers parsed messages to on_m (+1 more)

### Community 8 - "Community 8"
Cohesion: 0.14
Nodes (27): bool, float, int, str, Image, current(), _derive(), from_alacritty() (+19 more)

### Community 10 - "Community 10"
Cohesion: 0.33
Nodes (6): Claude Code hooks, Firmware, Hardware notes, Host daemon (Linux / Omarchy), Host daemon (macOS), KnobPilot

### Community 11 - "Community 11"
Cohesion: 0.40
Nodes (4): Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol

### Community 13 - "Community 13"
Cohesion: 0.50
Nodes (3): hooks, PreToolUse, SessionStart

### Community 19 - "Community 19"
Cohesion: 0.11
Nodes (18): bytes, str, float, str, fetch(), _music_art(), Album art for the Home page background: fetch, crop, blur, darken, encode as RGB, MPRIS mpris:artUrl: file:// (browsers, local players) or http(s) (Spotify). (+10 more)

### Community 20 - "Community 20"
Cohesion: 0.13
Nodes (10): bytes, str, match_app(), parse_notify(), parse_record(), Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.  Re, body = Notify(app_name, replaces_id, app_icon, summary, body, actions, hints, ex, apps keys are lowercase names (\"discord\", \"vesktop\", \"telegram\"); substrin (+2 more)

### Community 22 - "Community 22"
Cohesion: 0.16
Nodes (21): float, bool, str, int, focus_pid(), hypr_clients(), ago(), claude_meta() (+13 more)

## Knowledge Gaps
- **47 isolated node(s):** `lv_anim_exec_xcb_t`, `lv_anim_path_cb_t`, `lv_anim_completed_cb_t`, `lv_align_t`, `lv_display_t` (+42 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **4 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 2` to `Community 19`, `Community 3`, `Community 7`?**
  _High betweenness centrality (0.107) - this node is a cross-community bridge._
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
- **What connects `lv_anim_exec_xcb_t`, `lv_anim_path_cb_t`, `lv_anim_completed_cb_t` to the rest of the system?**
  _85 weakly-connected nodes found - possible documentation gaps or missing edges._