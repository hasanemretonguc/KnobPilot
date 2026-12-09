# Graph Report - KnobPilot  (2026-12-10)

## Corpus Check
- 158 files · ~200,712 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 38 file(s) not represented in the graph (top: .woff2 24, (none) 6, .log 2)

## Summary
- 1480 nodes · 3431 edges · 82 communities (52 shown, 30 thin omitted)
- Extraction: 97% EXTRACTED · 3% INFERRED · 0% AMBIGUOUS · INFERRED: 117 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `391944e2`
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
- hw.h
- proto.c
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- sessions.py
- boot_anim.c
- resources
- gen_r2.py
- Issue #6 — Game Modu · tasarım özeti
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
- Daemon
- os
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- lv_event_t
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- daemon.py
- gen_style_fonts.py
- style_apply
- haptic_play
- Issue #9 — Farklı tasarımlar · görev listesi
- test_linux_parsers.py
- base64.h
- NotificationReader
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- lv_event_t
- idle_refresh
- adaylar.md
- artwork.py
- DbusNotificationReader
- gen_runcat.py
- app_main
- ensure_home
- parse_sonora_queue
- sim/README.md
- idle_refresh
- parse_wpctl_volume
- wtype_args
- flush_cb

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 42 edges
2. `Daemon` - 41 edges
3. `at()` - 41 edges
4. `label()` - 35 edges
5. `flex()` - 29 edges
6. `ui_init()` - 28 edges
7. `lab()` - 27 edges
8. `svg()` - 26 edges
9. `anim_run()` - 21 edges
10. `ui_on_knob()` - 20 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `sym_from_name()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `art_begin()` --calls--> `heap_caps_malloc()`  [INFERRED]
  firmware/main/ui.c → tools/sim/stubs/esp_heap_caps.h
- `snap_send()` --calls--> `mbedtls_base64_encode()`  [INFERRED]
  firmware/main/ui.c → tools/sim/stubs/mbedtls/base64.h

## Import Cycles
- None detected.

## Communities (82 total, 30 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 2 - "on_theme"
Cohesion: 0.11
Nodes (36): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), game_strip(), on_theme() (+28 more)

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
Cohesion: 0.16
Nodes (21): cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status(), cmd_test() (+13 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.06
Nodes (36): Claude Code approval flow, Display styles, Host → knob, Knob → host, KnobPilot wire protocol, Themes, builtin(), contrast() (+28 more)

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
Cohesion: 0.17
Nodes (8): Uygulamada yapılacak cila (Tur 2 bulgularından), battery_mv(), battery_task(), log_vprintf(), proto_host_alive(), proto_send(), proto_sendf(), tx_raw()

### Community 19 - "display.c"
Cohesion: 0.13
Nodes (9): backlight_init(), display_init(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb(), esp_timer_get_time(), heap_caps_get_free_size() (+1 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (19): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Keys page (Omarchy commands), 6. Inbox (D-Bus notifications), 7. Claude page, 8. Recovery (+11 more)

### Community 22 - "sessions.py"
Cohesion: 0.17
Nodes (8): load(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude(), Session, SessionTracker

### Community 23 - "boot_anim.c"
Cohesion: 0.15
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.29
Nodes (6): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Yönler, Öneri: v1 Üst kat

### Community 28 - "notifications.py"
Cohesion: 0.21
Nodes (4): match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "haptic.c"
Cohesion: 0.29
Nodes (8): haptic_effect(), haptic_init(), haptic_play(), haptic_task(), play_seq(), rd(), wr(), haptic_play()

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
Nodes (32): display_set_brightness(), art_begin(), art_chunk(), art_end(), ask_find(), bt_set(), choice_pos(), focus_mark() (+24 more)

### Community 39 - "Daemon"
Cohesion: 0.08
Nodes (5): Daemon, device_kind(), short_device_name(), Device, find_port()

### Community 40 - "os"
Cohesion: 0.10
Nodes (6): write(), write(), write(), write(), write(), _agy_file_reset()

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.13
Nodes (40): bt_color(), bt_icon(), bt_idle_fill(), build_bright_chip(), build_bt(), build_chrome(), build_claude(), build_game() (+32 more)

### Community 45 - "lv_event_t"
Cohesion: 0.08
Nodes (39): display_backlight_on(), display_get_brightness(), anim_run(), art_fade_in(), backlight_on_cb(), boot_done(), bright_hide_cb(), bright_ramp() (+31 more)

### Community 46 - "sim_main.c"
Cohesion: 0.10
Nodes (7): style_restart_cb(), esp_reset_reason(), esp_restart(), main(), proto_send(), run(), snap()

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "daemon.py"
Cohesion: 0.11
Nodes (8): ago(), claude_meta(), context_percent(), _pct(), plan_usage(), read_status(), _scan_transcript(), _span()

### Community 50 - "gen_style_fonts.py"
Cohesion: 0.15
Nodes (7): check(), context_window(), focus(), _osascript(), main(), tidy(), ttf()

### Community 51 - "style_apply"
Cohesion: 0.30
Nodes (12): palette_load(), style_apply(), style_load(), theme_store_save(), nvs_close(), nvs_commit(), nvs_find(), nvs_get_blob() (+4 more)

### Community 52 - "haptic_play"
Cohesion: 0.06
Nodes (34): anim_bright_cb(), art_xfade_done(), ask_remove(), build_idle(), cat_set_cpu(), color_dist(), fade_done_cb(), game_chrome() (+26 more)

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "test_linux_parsers.py"
Cohesion: 0.17
Nodes (9): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_headsetcontrol_charging_keeps_last_level(), test_upower_charging_states() (+1 more)

### Community 55 - "base64.h"
Cohesion: 0.18
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.33
Nodes (3): pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "lv_event_t"
Cohesion: 0.14
Nodes (22): btn_event_cb(), game_badge_cb(), game_card_set(), game_drop(), game_end(), game_handle_cb(), game_media_cb(), game_queue_cb() (+14 more)

### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (16): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, agy_usage(), _rate() (+8 more)

### Community 67 - "artwork.py"
Cohesion: 0.29
Nodes (5): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art()

### Community 70 - "app_main"
Cohesion: 0.20
Nodes (5): knob_init(), app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 71 - "ensure_home"
Cohesion: 0.40
Nodes (4): build_launcher_app(), cmd_install_service(), _install_systemd(), ensure_home()

### Community 72 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 74 - "idle_refresh"
Cohesion: 0.33
Nodes (9): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), idle_styled(), usage_main(), usage_render(), usage_select() (+1 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 485 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **30 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Host → knob` connect `theme.py` to `haptic_play`, `ui_on_host_msg`?**
  _High betweenness centrality (0.048) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `display_set_brightness()`) actually correct?**
  _`ui_on_host_msg()` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `Daemon` connect `Daemon` to `DbusNotificationReader`, `cli.py`, `daemon.py`, `sessions.py`, `NotificationReader`, `idle_refresh`?**
  _High betweenness centrality (0.024) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `Device` and `DbusNotificationReader`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.10510510510510511 - nodes in this community are weakly interconnected._