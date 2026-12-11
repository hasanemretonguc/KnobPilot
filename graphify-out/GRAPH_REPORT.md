# Graph Report - KnobPilot  (2026-12-11)

## Corpus Check
- 217 files · ~275,556 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 56 file(s) not represented in the graph (top: .woff2 24, .jsonl 14, (none) 7)

## Summary
- 1736 nodes · 4071 edges · 83 communities (54 shown, 29 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 184 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `b42bb7e8`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- main.c
- on_theme
- app_main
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
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- linux.py
- boot_anim.c
- resources
- gen_r2.py
- Device
- statusline-tee.sh
- ui.c
- gen.py
- link.py
- issue-7/tools/gen_r2.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- proto.c
- sys
- Daemon
- wifi_link.c
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- idle_refresh
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- BeaconListener
- Issue #15 — Apple Watch arayüzü · görev listesi
- sessions.py
- cJSON
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- ui_on_knob
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- lv_event_t
- idle_refresh
- notifications.py
- ._battery_loop
- adaylar.md
- .apply_config
- BatteryLog
- battery_log.py
- sim/README.md
- Issue #6 — Game Modu · tasarım özeti
- ui_on_host_msg
- haptic.c

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 43 edges
2. `Daemon` - 43 edges
3. `at()` - 41 edges
4. `label()` - 36 edges
5. `flex()` - 29 edges
6. `lab()` - 27 edges
7. `svg()` - 26 edges
8. `anim_run()` - 21 edges
9. `ui_init()` - 21 edges
10. `Device` - 21 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `Rules` --references--> `kit_bar()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Rules` --references--> `row_f1()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (83 total, 29 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 1 - "main.c"
Cohesion: 0.09
Nodes (6): on_host_msg(), on_knob(), esp_random(), b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 2 - "on_theme"
Cohesion: 0.08
Nodes (46): auto_desc(), build_style_tab(), build_theme(), builtin_find(), color_u32(), current_desc(), disc(), entry_name() (+38 more)

### Community 3 - "app_main"
Cohesion: 0.11
Nodes (10): battery_init(), battery_mv(), battery_pct_from_mv(), battery_poll(), battery_state(), knob_init(), app_main(), proto_init() (+2 more)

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
Cohesion: 0.09
Nodes (30): _bat_text(), build_launcher_app(), cmd_battery(), cmd_ha(), cmd_hook(), cmd_install_hooks(), cmd_install_service(), cmd_install_statusline() (+22 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.09
Nodes (28): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+20 more)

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

### Community 19 - "display.c"
Cohesion: 0.10
Nodes (10): backlight_init(), display_backlight_on(), display_init(), display_set_brightness(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb() (+2 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.17
Nodes (11): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+3 more)

### Community 22 - "linux.py"
Cohesion: 0.06
Nodes (34): audio_outputs(), battery_devices(), get_volume(), media_key(), now_playing(), _osd(), parse_bluetoothctl_info(), parse_headsetcontrol() (+26 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.16
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "Device"
Cohesion: 0.17
Nodes (4): Device, read(), read(), find_port()

### Community 28 - "ui.c"
Cohesion: 0.05
Nodes (49): anim_run(), aud_timer_cb(), backlight_on_cb(), boot_done(), bright_hide_cb(), bright_ramp(), cat_set_cpu(), cat_tick_cb() (+41 more)

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "link.py"
Cohesion: 0.10
Nodes (18): handshake(), host_answer(), knob_ok(), load_key(), mac(), read_line(), signature(), fake_knob() (+10 more)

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
Cohesion: 0.12
Nodes (19): power_task(), dispatch_task(), log_vprintf(), proto_host_alive(), proto_link(), proto_link_name(), proto_push_line(), proto_send() (+11 more)

### Community 38 - "sys"
Cohesion: 0.09
Nodes (8): write(), write(), write(), write(), write(), _agy_file_reset(), frame_a8(), main()

### Community 40 - "wifi_link.c"
Cohesion: 0.11
Nodes (18): apply_ps(), authenticate(), beacon(), eq_const(), from_hex(), hmac_hex(), on_wifi_event(), recv_line() (+10 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.12
Nodes (39): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+31 more)

### Community 45 - "idle_refresh"
Cohesion: 0.33
Nodes (9): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), idle_styled(), usage_main(), usage_render(), usage_select() (+1 more)

### Community 46 - "sim_main.c"
Cohesion: 0.08
Nodes (14): load_settings(), battery_state(), flush_cb(), haptic_play(), nvs_find(), nvs_get_blob(), nvs_get_u8(), nvs_open() (+6 more)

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
Cohesion: 0.08
Nodes (20): focus_pid(), hypr_clients(), ago(), claude_meta(), context_percent(), context_window(), focus(), _host_app() (+12 more)

### Community 52 - "cJSON"
Cohesion: 0.24
Nodes (4): check(), main(), tidy(), ttf()

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.09
Nodes (20): Adding a page, Steps, The page kit (`kp_*`), The table entry (`page_def_t`), Claude Code approval flow, Display styles, Home Assistant (`ha` page) and 3D printer (`printer` page), Jog Dial (`jog` page) (+12 more)

### Community 56 - "ui_on_knob"
Cohesion: 0.10
Nodes (31): ask_remove(), aud_can_pull(), aud_open(), aud_open_now(), aud_pull_cb(), aud_touch(), choice_pos(), home_render_volume() (+23 more)

### Community 57 - "Issue #15 — Apple Watch arayüzü · özet"
Cohesion: 0.29
Nodes (6): Araştırma (Apple Watch uygulama menüsü), Issue #15 — Apple Watch arayüzü · özet, Puanlar (claude · 1–5), Uygulamada yapılacak cila, Yönler (Tur 2), Öneri: v6 Petek · düğme yakınlaştırır (v4'ün gezintisiyle birlikte)

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.17
Nodes (6): menu.sh script, newpage.sh script, pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "lv_event_t"
Cohesion: 0.11
Nodes (26): aud_swipe_cb(), aud_tap_cb(), btn_event_cb(), game_badge_cb(), game_card_set(), game_chrome(), game_drop(), game_end() (+18 more)

### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (16): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, agy_usage(), _rate() (+8 more)

### Community 62 - "notifications.py"
Cohesion: 0.13
Nodes (6): match_app(), NotificationReader, parse_notify(), parse_record(), test_notify_parse(), test_theme_dark_and_light()

### Community 68 - "BatteryLog"
Cohesion: 0.27
Nodes (3): BatteryLog, load(), test_devices_and_format()

### Community 70 - "battery_log.py"
Cohesion: 0.12
Nodes (7): _dur(), format_report(), report(), _steps(), _k(), test_gap_ends_run_and_pct_rise_ignored(), test_knob_report_attributes_drain_to_pages()

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 80 - "ui_on_host_msg"
Cohesion: 0.15
Nodes (40): Rules, Host → knob, art_begin(), art_chunk(), art_end(), art_fade_in(), art_xfade_done(), ask_find() (+32 more)

### Community 81 - "haptic.c"
Cohesion: 0.14
Nodes (9): haptic_effect(), haptic_init(), haptic_play(), haptic_task(), play_seq(), rd(), wr(), lv_touch_read_cb() (+1 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 568 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **29 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `esp_restart()` connect `_hypr_window` to `sim_main.c`?**
  _High betweenness centrality (0.058) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `lvgl_port_lock()`) actually correct?**
  _`ui_on_host_msg()` has 4 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Should `main.c` be split into smaller, more focused modules?**
  _Cohesion score 0.08620689655172414 - nodes in this community are weakly interconnected._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.0797872340425532 - nodes in this community are weakly interconnected._
- **Should `app_main` be split into smaller, more focused modules?**
  _Cohesion score 0.10507246376811594 - nodes in this community are weakly interconnected._