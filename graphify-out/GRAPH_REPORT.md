# Graph Report - KnobPilot  (2026-12-04)

## Corpus Check
- 37 files · ~19,861 words
- Verdict: corpus is large enough that graph structure adds value.

## Summary
- 346 nodes · 719 edges · 20 communities (17 shown, 3 thin omitted)
- Extraction: 91% EXTRACTED · 9% INFERRED · 0% AMBIGUOUS · INFERRED: 66 edges (avg confidence: 0.71)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `36df2b83`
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

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 32 edges
2. `ui_on_host_msg()` - 25 edges
3. `cJSON` - 16 edges
4. `Device` - 16 edges
5. `label()` - 15 edges
6. `lv_obj_t` - 14 edges
7. `json_str()` - 14 edges
8. `haptic_play()` - 14 edges
9. `ui_init()` - 13 edges
10. `anim_run()` - 12 edges

## Surprising Connections (you probably didn't know these)
- `on_knob()` --calls--> `ui_on_knob()`  [INFERRED]
  firmware/main/main.c → firmware/main/ui.c
- `anim_bright_cb()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c
- `on_ask()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c
- `ui_on_host_msg()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c
- `ui_on_knob()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → firmware/main/display.c

## Import Cycles
- None detected.

## Communities (20 total, 3 thin omitted)

### Community 0 - "Community 0"
Cohesion: 0.10
Nodes (52): cJSON, lv_event_t, haptic_t, lv_anim_t, haptic_play(), art_begin(), art_chunk(), art_end() (+44 more)

### Community 1 - "Community 1"
Cohesion: 0.06
Nodes (39): esp_err_t, esp_err_t, i2c_master_bus_handle_t, esp_err_t, cJSON, cJSON, esp_err_t, esp_err_t (+31 more)

### Community 2 - "Community 2"
Cohesion: 0.06
Nodes (29): Connection, bool, str, bool, str, bytes, str, float (+21 more)

### Community 3 - "Community 3"
Cohesion: 0.09
Nodes (32): bool, float, int, str, build_launcher_app(), cmd_hook(), cmd_install_hooks(), cmd_install_service() (+24 more)

### Community 4 - "Community 4"
Cohesion: 0.23
Nodes (11): bool, int, str, focus(), _host_app(), _is_claude(), _osascript(), Discover running Claude Code sessions from the process table and focus their ter (+3 more)

### Community 5 - "Community 5"
Cohesion: 0.15
Nodes (23): bool, float, int, str, _applescript_now_playing(), get_volume(), _installed(), key_combo() (+15 more)

### Community 6 - "Community 6"
Cohesion: 0.22
Nodes (22): lv_display_t, lv_align_t, lv_color_t, lv_font_t, lv_obj_t, build_claude(), build_home(), build_idle() (+14 more)

### Community 7 - "Community 7"
Cohesion: 0.11
Nodes (24): esp_err_t, lv_display_t, lv_event_t, lv_anim_completed_cb_t, lv_anim_exec_xcb_t, lv_anim_path_cb_t, lv_timer_t, backlight_init() (+16 more)

### Community 8 - "Community 8"
Cohesion: 0.40
Nodes (5): Image, Path, frame_a8(), main(), Generates firmware/main/cat_frames.c from RunCat Neo's cat frames (A8 alpha).  S

### Community 10 - "Community 10"
Cohesion: 0.33
Nodes (5): Claude Code hooks, Firmware, Hardware notes, Host daemon (macOS), KnobPilot

### Community 11 - "Community 11"
Cohesion: 0.40
Nodes (4): Claude Code approval flow, Host → knob, Knob → host, KnobPilot wire protocol

### Community 13 - "Community 13"
Cohesion: 0.50
Nodes (3): hooks, PreToolUse, SessionStart

### Community 19 - "Community 19"
Cohesion: 0.36
Nodes (7): bytes, str, fetch(), _music_art(), Album art for the Home page background: fetch, crop, blur, darken, encode as RGB, _spotify_art(), to_rgb565()

## Knowledge Gaps
- **50 isolated node(s):** `lv_event_t`, `esp_err_t`, `lv_display_t`, `lv_anim_exec_xcb_t`, `lv_anim_path_cb_t` (+45 more)
  These have ≤1 connection - possible missing edges or undocumented components.
- **3 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Community 2` to `Community 3`?**
  _High betweenness centrality (0.064) - this node is a cross-community bridge._
- **Why does `app_main()` connect `Community 1` to `Community 0`, `Community 6`, `Community 7`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Why does `ui_init()` connect `Community 6` to `Community 0`, `Community 1`?**
  _High betweenness centrality (0.028) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `Daemon` (e.g. with `Device` and `NotificationReader`) actually correct?**
  _`Daemon` has 4 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Are the 5 inferred relationships involving `Device` (e.g. with `bool` and `str`) actually correct?**
  _`Device` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `lv_event_t`, `esp_err_t`, `lv_display_t` to the rest of the system?**
  _70 weakly-connected nodes found - possible documentation gaps or missing edges._