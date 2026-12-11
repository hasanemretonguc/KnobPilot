# Graph Report - KnobPilot  (2026-12-12)

## Corpus Check
- 221 files · ~279,338 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 56 file(s) not represented in the graph (top: .woff2 24, .jsonl 14, (none) 7)

## Summary
- 1804 nodes · 4266 edges · 86 communities (58 shown, 28 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 206 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `93198cbd`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- main.c
- on_theme
- wifi_link_cmd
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
- idle_refresh
- Device
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- linux.py
- boot_anim.c
- resources
- gen_r2.py
- gen_style_fonts.py
- statusline-tee.sh
- ui.c
- gen.py
- test_linux_parsers.py
- issue-7/tools/gen_r2.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- proto.c
- pathlib
- Daemon
- wifi_link.c
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- Issue #15 — Apple Watch arayüzü · görev listesi
- sessions.py
- main.c
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- sessions_set
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- on_game
- idle_refresh
- NotificationReader
- notifications.py
- adaylar.md
- parse_pactl_sinks
- gen_runcat.py
- time
- battery_log.py
- sim/README.md
- app_main
- Issue #6 — Game Modu · tasarım özeti
- ui_on_host_msg
- parse_sonora_queue

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 43 edges
2. `Daemon` - 43 edges
3. `at()` - 41 edges
4. `label()` - 36 edges
5. `flex()` - 29 edges
6. `lab()` - 27 edges
7. `svg()` - 26 edges
8. `Device` - 22 edges
9. `anim_run()` - 21 edges
10. `ui_init()` - 21 edges

## Surprising Connections (you probably didn't know these)
- `Rules` --references--> `kit_bar()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `Rules` --references--> `row_f1()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Rules` --references--> `kit_row()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (86 total, 28 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 1 - "main.c"
Cohesion: 0.08
Nodes (17): battery_mv(), battery_pct_from_mv(), battery_poll(), battery_state(), pct_store(), haptic_effect(), haptic_init(), haptic_play() (+9 more)

### Community 2 - "on_theme"
Cohesion: 0.14
Nodes (28): auto_desc(), builtin_find(), color_u32(), current_desc(), fade_mid_cb(), game_strip(), on_theme(), pal_light() (+20 more)

### Community 3 - "wifi_link_cmd"
Cohesion: 0.24
Nodes (16): pct_load(), pct_store_task(), palette_load(), style_load(), load_settings(), nets_persist(), nets_save_locked(), wifi_link_cmd() (+8 more)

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
Cohesion: 0.11
Nodes (22): _bat_text(), build_launcher_app(), cmd_ha(), cmd_hook(), cmd_install_hooks(), cmd_install_service(), cmd_install_statusline(), cmd_send() (+14 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.08
Nodes (29): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+21 more)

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

### Community 16 - "idle_refresh"
Cohesion: 0.33
Nodes (9): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), idle_styled(), usage_main(), usage_render(), usage_select() (+1 more)

### Community 17 - "Device"
Cohesion: 0.05
Nodes (23): Device, read(), read(), find_port(), BeaconListener, handshake(), host_answer(), knob_ok() (+15 more)

### Community 19 - "display.c"
Cohesion: 0.13
Nodes (8): backlight_init(), display_backlight_on(), display_init(), display_set_backlight_cap(), display_set_brightness(), flush_wait_cb(), perf_cb(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.17
Nodes (11): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+3 more)

### Community 22 - "linux.py"
Cohesion: 0.20
Nodes (16): focus_pid(), get_volume(), media_key(), now_playing(), _osd(), parse_players(), pick_player(), play_queue_item() (+8 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.14
Nodes (27): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+19 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "gen_style_fonts.py"
Cohesion: 0.18
Nodes (5): check(), context_window(), main(), tidy(), ttf()

### Community 28 - "ui.c"
Cohesion: 0.04
Nodes (71): anim_run(), art_fade_in(), art_xfade_done(), aud_can_pull(), aud_close(), aud_open(), aud_open_now(), aud_pull_cb() (+63 more)

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "test_linux_parsers.py"
Cohesion: 0.14
Nodes (11): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), parse_wpctl_volume(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_headsetcontrol_charging_keeps_last_level() (+3 more)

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

### Community 37 - "proto.c"
Cohesion: 0.08
Nodes (23): flush_guard_cb(), power_task(), dispatch_task(), log_vprintf(), proto_host_alive(), proto_link(), proto_link_name(), proto_push_line() (+15 more)

### Community 38 - "pathlib"
Cohesion: 0.10
Nodes (12): write(), write(), write(), write(), write(), cmd_uninstall_service(), describe_tool(), handle() (+4 more)

### Community 39 - "Daemon"
Cohesion: 0.08
Nodes (7): cmd_run(), Daemon, go(), device_kind(), short_device_name(), ago(), read_status()

### Community 40 - "wifi_link.c"
Cohesion: 0.09
Nodes (31): apply_ps(), auth_name(), authenticate(), beacon(), client_task(), conn_task(), connect_best(), ensure_sync() (+23 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.10
Nodes (49): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+41 more)

### Community 46 - "sim_main.c"
Cohesion: 0.06
Nodes (8): style_restarted(), esp_reset_reason(), flush_cb(), haptic_play(), proto_send(), run(), snap(), touch_read_cb()

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "sessions.py"
Cohesion: 0.10
Nodes (16): hypr_clients(), claude_meta(), context_percent(), focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name() (+8 more)

### Community 52 - "main.c"
Cohesion: 0.10
Nodes (5): on_knob(), pwr_set(), b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.09
Nodes (20): Adding a page, Steps, The page kit (`kp_*`), The table entry (`page_def_t`), Claude Code approval flow, Display styles, Home Assistant (`ha` page) and 3D printer (`printer` page), Jog Dial (`jog` page) (+12 more)

### Community 56 - "sessions_set"
Cohesion: 0.38
Nodes (13): Rules, aud_render(), bt_draw(), focus_mark(), kit_inner(), kit_row(), kit_sub(), queue_set() (+5 more)

### Community 57 - "Issue #15 — Apple Watch arayüzü · özet"
Cohesion: 0.29
Nodes (6): Araştırma (Apple Watch uygulama menüsü), Issue #15 — Apple Watch arayüzü · özet, Puanlar (claude · 1–5), Uygulamada yapılacak cila, Yönler (Tur 2), Öneri: v6 Petek · düğme yakınlaştırır (v4'ün gezintisiyle birlikte)

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.17
Nodes (6): menu.sh script, newpage.sh script, pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "on_game"
Cohesion: 0.19
Nodes (19): bright_ramp(), color_dist(), game_badge_render(), game_card_set(), game_chrome(), game_div_color(), game_end(), game_open() (+11 more)

### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (16): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, agy_usage(), _rate() (+8 more)

### Community 63 - "notifications.py"
Cohesion: 0.14
Nodes (5): DbusNotificationReader, match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 67 - "parse_pactl_sinks"
Cohesion: 0.33
Nodes (4): audio_outputs(), parse_pactl_sinks(), sink_label(), test_pactl_sinks()

### Community 69 - "time"
Cohesion: 0.18
Nodes (13): cmd_power(), _time_now(), _append(), format_live(), format_report(), load(), mark(), report() (+5 more)

### Community 70 - "battery_log.py"
Cohesion: 0.11
Nodes (14): BatteryLog, _dur(), format_report(), last_known_pct(), load(), report(), _steps(), write_external() (+6 more)

### Community 76 - "app_main"
Cohesion: 0.14
Nodes (8): battery_init(), knob_init(), app_main(), report_last_panic(), proto_init(), pwr_init(), i2c_bus_init(), touch_init()

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 80 - "ui_on_host_msg"
Cohesion: 0.11
Nodes (46): Host → knob, on_host_msg(), art_begin(), art_chunk(), art_end(), ask_find(), ask_remove(), aud_set() (+38 more)

### Community 83 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 583 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **28 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `Device`, `daemon.py`?**
  _High betweenness centrality (0.051) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `lvgl_port_lock()`) actually correct?**
  _`ui_on_host_msg()` has 4 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `esp_restart()` connect `_hypr_window` to `sim_main.c`?**
  _High betweenness centrality (0.041) - this node is a cross-community bridge._
- **Should `main.c` be split into smaller, more focused modules?**
  _Cohesion score 0.08076923076923077 - nodes in this community are weakly interconnected._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.14285714285714285 - nodes in this community are weakly interconnected._