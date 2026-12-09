# Graph Report - KnobPilot  (2026-12-09)

## Corpus Check
- 157 files · ~200,122 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 38 file(s) not represented in the graph (top: .woff2 24, (none) 6, .log 2)

## Summary
- 1477 nodes · 3463 edges · 79 communities (50 shown, 29 thin omitted)
- Extraction: 96% EXTRACTED · 4% INFERRED · 0% AMBIGUOUS · INFERRED: 155 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `8c5a8e50`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- touch.c
- on_theme
- linux.py
- resources
- resources
- macos.py
- ui-fit-gate.sh
- cli.py
- gen_r1.py
- theme.py
- test_linux_parsers.py
- resources
- Issue #6 — Game Modu · görev listesi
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
- gen_r2.py
- game_render
- statusline-tee.sh
- notifications.py
- gen.py
- haptic.c
- issue-7/tools/gen_r2.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- ui_on_host_msg
- os
- Daemon
- NotificationReader
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- anim_run
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- daemon.py
- DbusNotificationReader
- ov_show_current
- haptic_play
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- Device
- base64.h
- battery_devices
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- idle_refresh
- adaylar.md
- artwork.py
- knob.c
- parse_sonora_queue
- app_main
- parse_wpctl_volume
- wtype_args
- sim/README.md
- idle_refresh
- flush_cb

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 46 edges
2. `Daemon` - 41 edges
3. `at()` - 41 edges
4. `label()` - 35 edges
5. `flex()` - 29 edges
6. `ui_init()` - 29 edges
7. `haptic_play()` - 28 edges
8. `lab()` - 27 edges
9. `svg()` - 26 edges
10. `anim_run()` - 21 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `anim_bright_cb()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → tools/sim/sim_main.c
- `ui_on_host_msg()` --calls--> `haptic_effect()`  [INFERRED]
  firmware/main/ui.c → tools/sim/sim_main.c
- `ui_on_host_msg()` --calls--> `battery_mv()`  [INFERRED]
  firmware/main/ui.c → tools/sim/sim_main.c
- `Uygulamada yapılacak cila (Tur 2 bulgularından)` --references--> `proto_host_alive()`  [INFERRED]
  design/issue-6/OZET.md → firmware/main/proto.c

## Import Cycles
- None detected.

## Communities (79 total, 29 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 1 - "touch.c"
Cohesion: 0.16
Nodes (4): on_host_msg(), on_knob(), lv_touch_read_cb(), touch_read()

### Community 2 - "on_theme"
Cohesion: 0.12
Nodes (34): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), game_strip(), on_theme() (+26 more)

### Community 3 - "linux.py"
Cohesion: 0.17
Nodes (20): focus_pid(), get_volume(), hypr_clients(), key_combo(), media_key(), now_playing(), open_app(), _osd() (+12 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.10
Nodes (13): _applescript_now_playing(), battery_devices(), get_volume(), _installed(), key_combo(), _mc_get(), now_playing(), osascript() (+5 more)

### Community 8 - "cli.py"
Cohesion: 0.08
Nodes (26): build_launcher_app(), cmd_hook(), cmd_install_hooks(), cmd_install_service(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap() (+18 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.07
Nodes (31): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+23 more)

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Issue #6 — Game Modu · görev listesi"
Cohesion: 0.29
Nodes (6): Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #6 — Game Modu · görev listesi, Ortak sahte durum, Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 17 - "proto.c"
Cohesion: 0.11
Nodes (14): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat, battery_mv() (+6 more)

### Community 19 - "display.c"
Cohesion: 0.13
Nodes (6): backlight_init(), display_backlight_on(), display_init(), display_set_brightness(), flush_wait_cb(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "sessions.py"
Cohesion: 0.09
Nodes (17): ago(), claude_meta(), context_percent(), focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name() (+9 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.15
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "game_render"
Cohesion: 0.22
Nodes (13): color_dist(), game_badge_render(), game_chrome(), game_div_color(), game_preview(), game_render(), game_render_media(), game_render_volume() (+5 more)

### Community 28 - "notifications.py"
Cohesion: 0.22
Nodes (4): match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "haptic.c"
Cohesion: 0.33
Nodes (7): haptic_effect(), haptic_init(), haptic_play(), haptic_task(), play_seq(), rd(), wr()

### Community 31 - "issue-7/tools/gen_r2.py"
Cohesion: 0.08
Nodes (54): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+46 more)

### Community 32 - "_hypr_window"
Cohesion: 0.06
Nodes (33): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+25 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "ui_on_host_msg"
Cohesion: 0.13
Nodes (41): Host → knob, art_begin(), art_chunk(), art_end(), ask_find(), bt_set(), choice_pos(), focus_mark() (+33 more)

### Community 38 - "os"
Cohesion: 0.11
Nodes (11): write(), write(), write(), write(), write(), check(), _agy_file_reset(), context_window() (+3 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.13
Nodes (40): bt_color(), bt_icon(), bt_idle_fill(), build_bright_chip(), build_bt(), build_chrome(), build_claude(), build_game() (+32 more)

### Community 45 - "anim_run"
Cohesion: 0.09
Nodes (27): anim_run(), art_fade_in(), backlight_on_cb(), boot_done(), bright_hide_cb(), bright_ramp(), cat_tick_cb(), game_card_hide_cb() (+19 more)

### Community 46 - "sim_main.c"
Cohesion: 0.13
Nodes (21): palette_load(), style_apply(), style_load(), style_restarted(), theme_store_save(), battery_mv(), boot_anim_start(), esp_reset_reason() (+13 more)

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "daemon.py"
Cohesion: 0.16
Nodes (4): load(), device_kind(), short_device_name(), ensure_home()

### Community 51 - "ov_show_current"
Cohesion: 0.29
Nodes (8): ask_remove(), ov_answer(), ov_btn_cb(), ov_render_choice(), ov_show_current(), ov_tick_cb(), st_ask_hint_hook(), proto_send()

### Community 52 - "haptic_play"
Cohesion: 0.06
Nodes (47): anim_bright_cb(), art_xfade_done(), btn_event_cb(), build_idle(), cat_set_cpu(), fade_done_cb(), game_badge_cb(), game_card_set() (+39 more)

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.33
Nodes (5): Claude Code approval flow, Display styles, Knob → host, KnobPilot wire protocol, Themes

### Community 56 - "base64.h"
Cohesion: 0.18
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 57 - "battery_devices"
Cohesion: 0.18
Nodes (7): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_upower_peripheral_battery()

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.33
Nodes (3): pages.sh script, run.sh script, thumbs.sh script

### Community 61 - "idle_refresh"
Cohesion: 0.11
Nodes (15): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, agy_usage(), _rate() (+7 more)

### Community 67 - "artwork.py"
Cohesion: 0.29
Nodes (5): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art()

### Community 69 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 70 - "app_main"
Cohesion: 0.28
Nodes (4): app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 74 - "idle_refresh"
Cohesion: 0.33
Nodes (9): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), idle_styled(), usage_main(), usage_render(), usage_select() (+1 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 477 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **29 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Host → knob` connect `ui_on_host_msg` to `theme.py`, `KnobPilot wire protocol`?**
  _High betweenness centrality (0.059) - this node is a cross-community bridge._
- **Are the 9 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 9 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `semantic()` connect `theme.py` to `ui_on_host_msg`?**
  _High betweenness centrality (0.058) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `Device` and `DbusNotificationReader`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.11764705882352941 - nodes in this community are weakly interconnected._