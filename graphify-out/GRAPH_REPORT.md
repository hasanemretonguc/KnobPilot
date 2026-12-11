# Graph Report - KnobPilot  (2026-12-11)

## Corpus Check
- 184 files · ~244,010 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 42 file(s) not represented in the graph (top: .woff2 24, (none) 6, .jsonl 4)

## Summary
- 1682 nodes · 4011 edges · 81 communities (58 shown, 23 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 224 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `ff79ad5d`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- proto.h
- on_theme
- main.c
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
- on_game
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- linux.py
- boot_anim.c
- resources
- gen_r2.py
- artwork.py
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
- sessions_set
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- test_linux_parsers.py
- Issue #15 — Apple Watch arayüzü · görev listesi
- sessions.py
- cJSON
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- battery.c
- nvs_open
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- lv_event_t
- idle_refresh
- notifications.py
- DbusNotificationReader
- adaylar.md
- parse_pactl_sinks
- parse_sonora_queue
- parse_wpctl_volume
- daemon.py
- app_main
- NotificationReader
- sim/README.md
- Issue #6 — Game Modu · tasarım özeti
- ui_on_host_msg

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 49 edges
2. `Daemon` - 41 edges
3. `at()` - 41 edges
4. `label()` - 36 edges
5. `haptic_play()` - 31 edges
6. `flex()` - 29 edges
7. `lab()` - 27 edges
8. `svg()` - 26 edges
9. `ui_init()` - 22 edges
10. `anim_run()` - 21 edges

## Surprising Connections (you probably didn't know these)
- `Rules` --references--> `kit_bar()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `anim_bright_cb()` --calls--> `display_set_brightness()`  [INFERRED]
  firmware/main/ui.c → tools/sim/sim_main.c
- `Rules` --references--> `row_f1()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (81 total, 23 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 1 - "proto.h"
Cohesion: 0.21
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 2 - "on_theme"
Cohesion: 0.14
Nodes (28): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), on_theme(), pal_light() (+20 more)

### Community 3 - "main.c"
Cohesion: 0.09
Nodes (12): haptic_effect(), haptic_init(), haptic_play(), haptic_task(), play_seq(), rd(), wr(), on_host_msg() (+4 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.12
Nodes (13): _applescript_now_playing(), audio_outputs(), battery_devices(), get_volume(), _installed(), _mc_get(), now_playing(), osascript() (+5 more)

### Community 8 - "cli.py"
Cohesion: 0.15
Nodes (23): _bat_text(), cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status() (+15 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (28): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+20 more)

### Community 10 - "theme.py"
Cohesion: 0.08
Nodes (30): Host → knob, builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty() (+22 more)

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

### Community 16 - "on_game"
Cohesion: 0.15
Nodes (23): proto_host_alive(), recent(), bright_ramp(), color_dist(), game_badge_render(), game_card_set(), game_chrome(), game_div_color() (+15 more)

### Community 19 - "display.c"
Cohesion: 0.11
Nodes (10): backlight_init(), display_backlight_on(), display_init(), display_set_brightness(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb() (+2 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.17
Nodes (11): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+3 more)

### Community 22 - "linux.py"
Cohesion: 0.19
Nodes (15): get_volume(), media_key(), now_playing(), _osd(), parse_players(), pick_player(), play_queue_item(), _rank() (+7 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.16
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "artwork.py"
Cohesion: 0.29
Nodes (5): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art()

### Community 28 - "ui.c"
Cohesion: 0.05
Nodes (51): anim_bright_cb(), anim_run(), art_fade_in(), art_xfade_done(), aud_can_pull(), aud_close(), aud_open(), aud_open_now() (+43 more)

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

### Community 30 - "link.py"
Cohesion: 0.06
Nodes (21): Device, read(), read(), find_port(), BeaconListener, handshake(), host_answer(), knob_ok() (+13 more)

### Community 31 - "issue-7/tools/gen_r2.py"
Cohesion: 0.08
Nodes (54): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+46 more)

### Community 32 - "_hypr_window"
Cohesion: 0.06
Nodes (34): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+26 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "proto.c"
Cohesion: 0.13
Nodes (14): dispatch_task(), log_vprintf(), proto_link(), proto_link_name(), proto_push_line(), proto_send(), proto_set_tcp(), proto_usb_alive() (+6 more)

### Community 38 - "sys"
Cohesion: 0.09
Nodes (8): write(), write(), write(), write(), write(), _agy_file_reset(), frame_a8(), main()

### Community 39 - "Daemon"
Cohesion: 0.09
Nodes (5): Daemon, device_kind(), short_device_name(), ago(), read_status()

### Community 40 - "wifi_link.c"
Cohesion: 0.12
Nodes (16): apply_ps(), authenticate(), beacon(), eq_const(), from_hex(), hmac_hex(), on_wifi_event(), recv_line() (+8 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.10
Nodes (48): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+40 more)

### Community 45 - "sessions_set"
Cohesion: 0.19
Nodes (22): Rules, arc_glide(), aud_render(), bt_draw(), ctx_render(), ctx_value(), focus_mark(), idle_refresh() (+14 more)

### Community 46 - "sim_main.c"
Cohesion: 0.09
Nodes (9): battery_state(), display_backlight_on(), flush_cb(), haptic_effect(), main(), proto_send(), run(), snap() (+1 more)

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "test_linux_parsers.py"
Cohesion: 0.14
Nodes (11): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), parse_notify(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_headsetcontrol_charging_keeps_last_level() (+3 more)

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "sessions.py"
Cohesion: 0.09
Nodes (18): focus_pid(), hypr_clients(), claude_meta(), context_percent(), context_window(), focus(), _host_app(), _hypr_window() (+10 more)

### Community 52 - "cJSON"
Cohesion: 0.25
Nodes (4): check(), main(), tidy(), ttf()

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.10
Nodes (17): Adding a page, Steps, The page kit (`kp_*`), The table entry (`page_def_t`), Claude Code approval flow, Display styles, Knob → host, KnobPilot wire protocol (+9 more)

### Community 55 - "battery.c"
Cohesion: 0.24
Nodes (5): battery_init(), battery_mv(), battery_pct_from_mv(), battery_poll(), battery_state()

### Community 56 - "nvs_open"
Cohesion: 0.26
Nodes (14): palette_load(), style_apply(), style_load(), theme_store_save(), load_settings(), wifi_link_cmd(), nvs_close(), nvs_commit() (+6 more)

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
Cohesion: 0.13
Nodes (30): aud_swipe_cb(), aud_tap_cb(), btn_event_cb(), game_badge_cb(), game_drop(), game_handle_cb(), game_media_cb(), game_queue_cb() (+22 more)

### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (16): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, agy_usage(), _rate() (+8 more)

### Community 65 - "parse_pactl_sinks"
Cohesion: 0.33
Nodes (4): audio_outputs(), parse_pactl_sinks(), sink_label(), test_pactl_sinks()

### Community 66 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 68 - "daemon.py"
Cohesion: 0.11
Nodes (5): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), ensure_home()

### Community 70 - "app_main"
Cohesion: 0.14
Nodes (8): knob_init(), app_main(), proto_init(), i2c_bus_init(), touch_init(), style_restarted(), wifi_link_start(), esp_reset_reason()

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 80 - "ui_on_host_msg"
Cohesion: 0.15
Nodes (36): power_task(), proto_sendf(), art_begin(), art_chunk(), art_end(), ask_find(), ask_remove(), aud_set() (+28 more)

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 538 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **23 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `esp_restart()` connect `_hypr_window` to `ui.c`, `sim_main.c`?**
  _High betweenness centrality (0.050) - this node is a cross-community bridge._
- **Are the 10 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 10 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.14285714285714285 - nodes in this community are weakly interconnected._
- **Should `main.c` be split into smaller, more focused modules?**
  _Cohesion score 0.08677098150782361 - nodes in this community are weakly interconnected._
- **Should `resources` be split into smaller, more focused modules?**
  _Cohesion score 0.047619047619047616 - nodes in this community are weakly interconnected._