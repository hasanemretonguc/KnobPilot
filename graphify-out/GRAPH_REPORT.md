# Graph Report - KnobPilot  (2026-12-10)

## Corpus Check
- 179 files · ~237,882 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 42 file(s) not represented in the graph (top: .woff2 24, (none) 6, .jsonl 4)

## Summary
- 1585 nodes · 3704 edges · 83 communities (58 shown, 25 thin omitted)
- Extraction: 96% EXTRACTED · 4% INFERRED · 0% AMBIGUOUS · INFERRED: 133 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `3992a8ca`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- hw.h
- on_theme
- linux.py
- resources
- resources
- macos.py
- ui-fit-gate.sh
- cli.py
- gen_r1.py
- theme.py
- issue-15/gen.py
- resources
- Issue #6 — Game Modu · görev listesi
- KnobPilot
- graphify-bootstrap.sh
- hw.h
- Issue #6 — Game Modu · tasarım özeti
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- proto.c
- boot_anim.c
- resources
- gen_r2.py
- lv_touch_read_cb
- statusline-tee.sh
- anim_run
- gen.py
- haptic.c
- issue-7/tools/gen_r2.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- ui_on_host_msg
- sys
- Daemon
- idle_refresh
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- ui.c
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- base64.h
- Issue #15 — Apple Watch arayüzü · görev listesi
- daemon.py
- cJSON
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- gen_runcat.py
- Device
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- lv_event_t
- idle_refresh
- adaylar.md
- logging
- app_main
- NotificationReader
- test_linux_parsers.py
- sim/README.md
- notifications.py
- sys
- DbusNotificationReader
- ._battery_loop
- parse_pactl_sinks
- Issue #6 — Game Modu · tasarım özeti
- Adding a page
- parse_sonora_queue
- parse_wpctl_volume

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 44 edges
2. `ui_on_host_msg()` - 43 edges
3. `at()` - 41 edges
4. `label()` - 36 edges
5. `flex()` - 29 edges
6. `lab()` - 27 edges
7. `svg()` - 26 edges
8. `anim_run()` - 21 edges
9. `ui_init()` - 21 edges
10. `json_str()` - 18 edges

## Surprising Connections (you probably didn't know these)
- `Uygulamada yapılacak cila (Tur 2 bulgularından)` --references--> `proto_host_alive()`  [INFERRED]
  design/issue-6/OZET.md → firmware/main/proto.c
- `Rules` --references--> `kit_bar()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `Rules` --references--> `row_f1()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Rules` --references--> `kit_row()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (83 total, 25 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 2 - "on_theme"
Cohesion: 0.09
Nodes (41): auto_desc(), build_style_tab(), build_theme(), builtin_find(), color_u32(), current_desc(), disc(), entry_name() (+33 more)

### Community 3 - "linux.py"
Cohesion: 0.21
Nodes (15): get_volume(), media_key(), now_playing(), _osd(), parse_players(), pick_player(), play_queue_item(), _rank() (+7 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.09
Nodes (18): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), _applescript_now_playing(), audio_outputs(), battery_devices() (+10 more)

### Community 8 - "cli.py"
Cohesion: 0.20
Nodes (16): cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status(), cmd_test() (+8 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.08
Nodes (30): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+22 more)

### Community 11 - "issue-15/gen.py"
Cohesion: 0.11
Nodes (41): ax_px(), badge2(), bub(), close_btn(), durum_page(), dyn(), fam(), fisheye() (+33 more)

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Issue #6 — Game Modu · görev listesi"
Cohesion: 0.29
Nodes (6): Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #6 — Game Modu · görev listesi, Ortak sahte durum, Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

### Community 14 - "KnobPilot"
Cohesion: 0.40
Nodes (4): Adding a screen (page framework, #13), graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 16 - "hw.h"
Cohesion: 0.32
Nodes (12): palette_load(), style_apply(), style_load(), theme_store_save(), nvs_close(), nvs_commit(), nvs_find(), nvs_get_blob() (+4 more)

### Community 17 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.12
Nodes (6): battery_task(), log_vprintf(), proto_host_alive(), proto_send(), proto_sendf(), tx_raw()

### Community 19 - "display.c"
Cohesion: 0.10
Nodes (12): backlight_init(), display_backlight_on(), display_init(), display_set_brightness(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb() (+4 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (18): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+10 more)

### Community 22 - "proto.c"
Cohesion: 0.11
Nodes (14): focus_pid(), hypr_clients(), _agy_file_reset(), context_window(), focus(), _host_app(), _hypr_window(), _is_agy() (+6 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.14
Nodes (27): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+19 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "lv_touch_read_cb"
Cohesion: 0.25
Nodes (3): lv_touch_read_cb(), touch_read(), touch_read_cb()

### Community 28 - "anim_run"
Cohesion: 0.10
Nodes (30): anim_run(), art_fade_in(), aud_close(), aud_swipe_cb(), aud_timer_cb(), boot_done(), bright_ramp(), game_badge_render() (+22 more)

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "haptic.c"
Cohesion: 0.23
Nodes (8): haptic_effect(), haptic_init(), haptic_play(), haptic_task(), play_seq(), rd(), wr(), haptic_play()

### Community 31 - "issue-7/tools/gen_r2.py"
Cohesion: 0.08
Nodes (54): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+46 more)

### Community 32 - "_hypr_window"
Cohesion: 0.06
Nodes (35): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+27 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "ui_on_host_msg"
Cohesion: 0.17
Nodes (36): Rules, Host → knob, art_begin(), art_chunk(), art_end(), ask_find(), aud_render(), aud_set() (+28 more)

### Community 38 - "sys"
Cohesion: 0.13
Nodes (5): write(), write(), write(), write(), write()

### Community 40 - "idle_refresh"
Cohesion: 0.16
Nodes (18): arc_glide(), ctx_render(), ctx_value(), idle_build_face(), idle_face_rebuild(), idle_orbit(), idle_refresh(), idle_show() (+10 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.11
Nodes (39): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+31 more)

### Community 45 - "ui.c"
Cohesion: 0.05
Nodes (39): art_xfade_done(), ask_remove(), aud_can_pull(), aud_open(), aud_open_now(), aud_pull_cb(), aud_touch(), backlight_on_cb() (+31 more)

### Community 46 - "sim_main.c"
Cohesion: 0.09
Nodes (6): esp_reset_reason(), flush_cb(), main(), proto_send(), run(), snap()

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "base64.h"
Cohesion: 0.50
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "daemon.py"
Cohesion: 0.13
Nodes (9): ago(), agy_usage(), claude_meta(), context_percent(), _pct(), plan_usage(), read_status(), _span() (+1 more)

### Community 52 - "cJSON"
Cohesion: 0.22
Nodes (4): check(), main(), tidy(), ttf()

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.25
Nodes (7): Claude Code approval flow, Display styles, Knob → host, KnobPilot wire protocol, Main menu (#15), Pages (#13), Themes

### Community 57 - "Issue #15 — Apple Watch arayüzü · özet"
Cohesion: 0.29
Nodes (6): Araştırma (Apple Watch uygulama menüsü), Issue #15 — Apple Watch arayüzü · özet, Puanlar (claude · 1–5), Uygulamada yapılacak cila, Yönler (Tur 2), Öneri: v6 Petek · düğme yakınlaştırır (v4'ün gezintisiyle birlikte)

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.20
Nodes (5): newpage.sh script, pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "lv_event_t"
Cohesion: 0.15
Nodes (21): aud_tap_cb(), btn_event_cb(), game_badge_cb(), game_drop(), game_media_cb(), game_queue_cb(), game_swipe_cb(), go_page() (+13 more)

### Community 61 - "idle_refresh"
Cohesion: 0.11
Nodes (14): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _rate(), _agy_log() (+6 more)

### Community 68 - "logging"
Cohesion: 0.16
Nodes (5): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), ensure_home()

### Community 70 - "app_main"
Cohesion: 0.12
Nodes (7): battery_init(), battery_mv(), knob_init(), app_main(), proto_init(), i2c_bus_init(), touch_init()

### Community 72 - "test_linux_parsers.py"
Cohesion: 0.17
Nodes (9): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_headsetcontrol_charging_keeps_last_level(), test_upower_charging_states() (+1 more)

### Community 74 - "notifications.py"
Cohesion: 0.24
Nodes (4): match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 75 - "sys"
Cohesion: 0.46
Nodes (5): describe_tool(), handle(), main(), _short(), _tool_title()

### Community 78 - "parse_pactl_sinks"
Cohesion: 0.33
Nodes (4): audio_outputs(), parse_pactl_sinks(), sink_label(), test_pactl_sinks()

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 80 - "Adding a page"
Cohesion: 0.40
Nodes (4): Adding a page, Steps, The page kit (`kp_*`), The table entry (`page_def_t`)

### Community 81 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 517 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **25 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `logging`, `NotificationReader`, `cli.py`, `DbusNotificationReader`, `._battery_loop`, `daemon.py`, `proto.c`, `Device`, `idle_refresh`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `Device` and `DbusNotificationReader`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `esp_restart()` connect `_hypr_window` to `sim_main.c`?**
  _High betweenness centrality (0.033) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `lvgl_port_lock()`) actually correct?**
  _`ui_on_host_msg()` has 4 INFERRED edges - model-reasoned connections that need verification._
- **Should `hw.h` be split into smaller, more focused modules?**
  _Cohesion score 0.10052910052910052 - nodes in this community are weakly interconnected._