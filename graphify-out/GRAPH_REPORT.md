# Graph Report - KnobPilot  (2026-12-04)

## Corpus Check
- 41 files · ~23,382 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 473 nodes · 1027 edges · 27 communities (21 shown, 6 thin omitted)
- Extraction: 93% EXTRACTED · 7% INFERRED · 0% AMBIGUOUS · INFERRED: 75 edges (avg confidence: 0.7)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `0e5360b2`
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
- [[_COMMUNITY_Community 27|Community 27]]

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 36 edges
2. `ui_on_host_msg()` - 28 edges
3. `cJSON` - 18 edges
4. `label()` - 18 edges
5. `Device` - 17 edges
6. `lv_obj_t` - 15 edges
7. `anim_run()` - 14 edges
8. `json_str()` - 14 edges
9. `haptic_play()` - 14 edges
10. `_run()` - 14 edges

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

## Communities (27 total, 6 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.07
Nodes (77): cJSON, haptic_t, lv_anim_completed_cb_t, lv_anim_exec_xcb_t, lv_anim_path_cb_t, lv_anim_t, lv_event_t, lv_timer_t (+69 more)

### Community 1 - "Community 1"
Cohesion: 0.07
Nodes (39): esp_err_t, esp_err_t, esp_err_t, lv_display_t, lv_event_t, esp_err_t, cJSON, cJSON (+31 more)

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
Cohesion: 0.27
Nodes (4): str, SessionTracker, StreamReader, StreamWriter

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

### Community 16 - "Community 16"
Cohesion: 0.21
Nodes (23): lv_align_t, lv_color_t, lv_display_t, lv_font_t, lv_obj_t, build_claude(), build_home(), build_idle() (+15 more)

### Community 17 - "Community 17"
Cohesion: 0.12
Nodes (10): str, DbusNotificationReader, match_app(), parse_notify(), Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.  Re, body = Notify(app_name, replaces_id, app_icon, summary, body, actions, hints, ex, Same interface as NotificationReader: poll() returns new items, .error says why, apps keys are lowercase names (\"discord\", \"vesktop\", \"telegram\"); substrin (+2 more)

### Community 19 - "Community 19"
Cohesion: 0.38
Nodes (9): bytes, str, fetch(), _music_art(), Album art for the Home page background: fetch, crop, blur, darken, encode as RGB, MPRIS mpris:artUrl: file:// (browsers, local players) or http(s) (Spotify)., _spotify_art(), to_rgb565() (+1 more)

### Community 20 - "Community 20"
Cohesion: 0.18
Nodes (10): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+2 more)

### Community 22 - "Community 22"
Cohesion: 0.14
Nodes (30): bool, float, bool, float, int, str, int, ago() (+22 more)

### Community 23 - "Community 23"
Cohesion: 0.33
Nodes (5): Connection, bytes, NotificationReader, parse_record(), Returns new notifications from allowed apps since the previous poll.

### Community 24 - "Community 24"
Cohesion: 0.19
Nodes (7): float, str, KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude C, _rate(), System stats for the System page., Stats, Platform backend: macos.py on a Mac, linux.py elsewhere (Omarchy / Hyprland).

### Community 25 - "Community 25"
Cohesion: 0.42
Nodes (8): esp_err_t, i2c_master_bus_handle_t, haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

## Knowledge Gaps
- **61 isolated node(s):** `lv_anim_exec_xcb_t`, `lv_anim_path_cb_t`, `lv_anim_completed_cb_t`, `lv_align_t`, `lv_display_t` (+56 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **6 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 2` to `Community 3`, `Community 6`, `Community 7`, `Community 17`, `Community 22`, `Community 23`, `Community 24`?**
  _High betweenness centrality (0.099) - this node is a cross-community bridge._
- **Why does `Path` connect `Community 8` to `Community 3`?**
  _High betweenness centrality (0.057) - this node is a cross-community bridge._
- **Why does `build_launcher_app()` connect `Community 3` to `Community 8`?**
  _High betweenness centrality (0.037) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `Daemon` (e.g. with `str` and `Device`) actually correct?**
  _`Daemon` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `Device` (e.g. with `bool` and `str`) actually correct?**
  _`Device` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `lv_anim_exec_xcb_t`, `lv_anim_path_cb_t`, `lv_anim_completed_cb_t` to the rest of the system?**
  _102 weakly-connected nodes found - possible documentation gaps or missing edges._