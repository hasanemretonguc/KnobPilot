# Graph Report - KnobPilot  (2026-12-09)

## Corpus Check
- 128 files · ~169,988 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 35 file(s) not represented in the graph (top: .woff2 24, (none) 4, .log 2)

## Summary
- 1368 nodes · 3220 edges · 66 communities (48 shown, 18 thin omitted)
- Extraction: 97% EXTRACTED · 3% INFERRED · 0% AMBIGUOUS · INFERRED: 112 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `991939cd`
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
- gen.py
- gen_r1.py
- theme.py
- test_linux_parsers.py
- resources
- Issue #6 — Game Modu · görev listesi
- KnobPilot
- graphify-bootstrap.sh
- main.c
- proto.c
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- sessions.py
- boot_anim.c
- resources
- gen_r2.py
- ui.c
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
- Issue #6 — Game Modu · tasarım özeti
- Daemon
- NotificationReader
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- idle_show
- battery_devices
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- anim_run
- DbusNotificationReader
- daemon.py
- haptic_play
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- parse_sonora_queue
- knob.c
- idle_refresh
- Issue #9 — Farklı tasarımlar · tasarım özeti
- ._battery_loop
- now_playing
- idle_refresh
- wtype_args
- adaylar.md
- app_main
- Device

## God Nodes (most connected - your core abstractions)
1. `at()` - 41 edges
2. `Daemon` - 41 edges
3. `ui_on_host_msg()` - 40 edges
4. `label()` - 30 edges
5. `flex()` - 29 edges
6. `haptic_play()` - 28 edges
7. `lab()` - 27 edges
8. `svg()` - 26 edges
9. `ui_init()` - 22 edges
10. `anim_run()` - 20 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `Uygulamada yapılacak cila (Tur 2 bulgularından)` --references--> `proto_host_alive()`  [INFERRED]
  design/issue-6/OZET.md → firmware/main/proto.c
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `sym_from_name()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (66 total, 18 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 2 - "on_theme"
Cohesion: 0.14
Nodes (31): proto_sendf(), auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), on_theme() (+23 more)

### Community 3 - "linux.py"
Cohesion: 0.21
Nodes (15): get_volume(), media_key(), open_app(), _osd(), parse_wpctl_volume(), play_queue_item(), _run(), run_shell() (+7 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.08
Nodes (18): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), _applescript_now_playing(), battery_devices(), get_volume() (+10 more)

### Community 8 - "gen.py"
Cohesion: 0.06
Nodes (34): write(), write(), write(), write(), write(), check(), build_launcher_app(), cmd_hook() (+26 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.08
Nodes (31): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+23 more)

### Community 11 - "test_linux_parsers.py"
Cohesion: 0.22
Nodes (3): battery_init(), battery_mv(), battery_task()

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
Cohesion: 0.16
Nodes (6): Uygulamada yapılacak cila (Tur 2 bulgularından), log_vprintf(), proto_host_alive(), proto_send(), tx_raw(), link_timer_cb()

### Community 19 - "display.c"
Cohesion: 0.15
Nodes (4): backlight_init(), display_init(), flush_wait_cb(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "sessions.py"
Cohesion: 0.13
Nodes (11): focus_pid(), hypr_clients(), focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude() (+3 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.11
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "ui.c"
Cohesion: 0.07
Nodes (33): display_backlight_on(), anim_bright_cb(), art_xfade_done(), backlight_on_cb(), bright_hide_cb(), build_idle(), cat_set_cpu(), cat_tick_cb() (+25 more)

### Community 28 - "notifications.py"
Cohesion: 0.22
Nodes (4): match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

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
Cohesion: 0.17
Nodes (33): Host → knob, display_set_brightness(), art_begin(), art_chunk(), art_end(), art_fade_in(), ask_find(), bt_set() (+25 more)

### Community 38 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.29
Nodes (6): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Yönler, Öneri: v1 Üst kat

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.12
Nodes (39): bt_color(), bt_icon(), bt_idle_fill(), build_bt(), build_chrome(), build_claude(), build_game(), build_home() (+31 more)

### Community 45 - "idle_show"
Cohesion: 0.18
Nodes (17): display_get_brightness(), bright_ramp(), game_badge_render(), game_orbit(), game_preview(), game_relight(), game_render(), game_render_media() (+9 more)

### Community 46 - "battery_devices"
Cohesion: 0.18
Nodes (7): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_upower_peripheral_battery()

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "anim_run"
Cohesion: 0.18
Nodes (9): anim_run(), ask_remove(), boot_done(), ov_answer(), ov_btn_cb(), ov_render_choice(), ov_show_current(), ov_tick_cb() (+1 more)

### Community 51 - "daemon.py"
Cohesion: 0.13
Nodes (11): ago(), _agy_file_reset(), agy_usage(), claude_meta(), context_percent(), context_window(), _pct(), plan_usage() (+3 more)

### Community 52 - "haptic_play"
Cohesion: 0.13
Nodes (29): haptic_play(), btn_event_cb(), game_badge_cb(), game_card_set(), game_drop(), game_end(), game_handle_cb(), game_media_cb() (+21 more)

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.40
Nodes (4): Claude Code approval flow, Knob → host, KnobPilot wire protocol, Themes

### Community 55 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 57 - "idle_refresh"
Cohesion: 0.39
Nodes (8): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), usage_main(), usage_render(), usage_select(), usage_text()

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 60 - "now_playing"
Cohesion: 0.50
Nodes (5): now_playing(), parse_players(), pick_player(), _rank(), test_player_pick_prefers_music_over_browser()

### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (14): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _rate(), Stats (+6 more)

### Community 62 - "wtype_args"
Cohesion: 0.50
Nodes (3): key_combo(), wtype_args(), test_wtype_args()

### Community 70 - "app_main"
Cohesion: 0.28
Nodes (4): app_main(), proto_init(), i2c_bus_init(), touch_init()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 441 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **18 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Host → knob` connect `ui_on_host_msg` to `theme.py`, `KnobPilot wire protocol`?**
  _High betweenness centrality (0.049) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `Device` and `DbusNotificationReader`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `semantic()` connect `theme.py` to `ui_on_host_msg`?**
  _High betweenness centrality (0.048) - this node is a cross-community bridge._
- **Are the 6 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 6 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.13911290322580644 - nodes in this community are weakly interconnected._