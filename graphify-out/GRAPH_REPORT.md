# Graph Report - KnobPilot  (2026-12-10)

## Corpus Check
- 173 files · ~227,760 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 38 file(s) not represented in the graph (top: .woff2 24, (none) 6, .log 2)

## Summary
- 1566 nodes · 3727 edges · 84 communities (56 shown, 28 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 171 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `304a2f48`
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
- issue-15/gen.py
- resources
- Issue #6 — Game Modu · görev listesi
- KnobPilot
- graphify-bootstrap.sh
- style_apply
- proto.c
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- sessions.py
- boot_anim.c
- resources
- gen_r2.py
- touch.c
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
- os
- Daemon
- test_linux_parsers.py
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- ui.c
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- artwork.py
- Issue #15 — Apple Watch arayüzü · görev listesi
- logging
- gen_style_fonts.py
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- Device
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- haptic_play
- idle_refresh
- adaylar.md
- ._battery_loop
- daemon.py
- battery.c
- notifications.py
- base64.h
- sim/README.md
- NotificationReader
- DbusNotificationReader
- parse_pactl_sinks
- sys
- gen_runcat.py
- Issue #6 — Game Modu · tasarım özeti
- now_playing
- parse_wpctl_volume

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 48 edges
2. `at()` - 41 edges
3. `Daemon` - 39 edges
4. `label()` - 36 edges
5. `flex()` - 29 edges
6. `ui_init()` - 29 edges
7. `haptic_play()` - 29 edges
8. `lab()` - 27 edges
9. `svg()` - 26 edges
10. `ui_on_knob()` - 22 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `Uygulamada yapılacak cila (Tur 2 bulgularından)` --references--> `proto_host_alive()`  [INFERRED]
  design/issue-6/OZET.md → firmware/main/proto.c
- `art_begin()` --calls--> `heap_caps_malloc()`  [INFERRED]
  firmware/main/ui.c → tools/sim/stubs/esp_heap_caps.h
- `Host → knob` --references--> `art_begin()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c
- `Host → knob` --references--> `art_end()`  [INFERRED]
  docs/PROTOCOL.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (84 total, 28 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 2 - "on_theme"
Cohesion: 0.12
Nodes (34): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), game_strip(), on_theme() (+26 more)

### Community 3 - "linux.py"
Cohesion: 0.20
Nodes (14): audio_outputs(), focus_pid(), get_volume(), hypr_clients(), media_key(), _osd(), play_queue_item(), queue() (+6 more)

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
Cohesion: 0.21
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
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 16 - "style_apply"
Cohesion: 0.30
Nodes (12): palette_load(), style_apply(), style_load(), theme_store_save(), nvs_close(), nvs_commit(), nvs_find(), nvs_get_blob() (+4 more)

### Community 17 - "proto.c"
Cohesion: 0.11
Nodes (11): Uygulamada yapılacak cila (Tur 2 bulgularından), battery_mv(), knob_init(), app_main(), battery_task(), log_vprintf(), proto_host_alive(), proto_init() (+3 more)

### Community 19 - "display.c"
Cohesion: 0.11
Nodes (11): backlight_init(), display_backlight_on(), display_init(), display_set_brightness(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb() (+3 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (18): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+10 more)

### Community 22 - "sessions.py"
Cohesion: 0.18
Nodes (8): focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude(), _osascript(), Session

### Community 23 - "boot_anim.c"
Cohesion: 0.15
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "touch.c"
Cohesion: 0.19
Nodes (5): i2c_bus_init(), lv_touch_read_cb(), touch_init(), touch_read(), touch_read_cb()

### Community 28 - "anim_run"
Cohesion: 0.11
Nodes (29): anim_run(), art_fade_in(), boot_done(), bright_ramp(), choice_pos(), game_badge_render(), game_open(), game_orbit() (+21 more)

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
Cohesion: 0.16
Nodes (38): Host → knob, art_begin(), art_chunk(), art_end(), ask_find(), aud_render(), aud_set(), bt_set() (+30 more)

### Community 38 - "os"
Cohesion: 0.13
Nodes (5): write(), write(), write(), write(), write()

### Community 40 - "test_linux_parsers.py"
Cohesion: 0.14
Nodes (11): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_sonora_queue(), parse_upower(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_headsetcontrol_charging_keeps_last_level() (+3 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.12
Nodes (43): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+35 more)

### Community 45 - "ui.c"
Cohesion: 0.05
Nodes (48): anim_bright_cb(), arc_glide(), art_xfade_done(), ask_remove(), aud_timer_cb(), bright_hide_cb(), build_idle(), cat_set_cpu() (+40 more)

### Community 46 - "sim_main.c"
Cohesion: 0.10
Nodes (13): backlight_on_cb(), style_restart_cb(), battery_mv(), boot_anim_start(), display_backlight_on(), esp_reset_reason(), esp_restart(), flush_cb() (+5 more)

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "artwork.py"
Cohesion: 0.29
Nodes (5): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art()

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "logging"
Cohesion: 0.19
Nodes (5): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), ensure_home()

### Community 52 - "gen_style_fonts.py"
Cohesion: 0.23
Nodes (4): check(), main(), tidy(), ttf()

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.33
Nodes (5): Claude Code approval flow, Display styles, Knob → host, KnobPilot wire protocol, Themes

### Community 57 - "Issue #15 — Apple Watch arayüzü · özet"
Cohesion: 0.29
Nodes (6): Araştırma (Apple Watch uygulama menüsü), Issue #15 — Apple Watch arayüzü · özet, Puanlar (claude · 1–5), Uygulamada yapılacak cila, Yönler (Tur 2), Öneri: v6 Petek · düğme yakınlaştırır (v4'ün gezintisiyle birlikte)

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.25
Nodes (4): pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "haptic_play"
Cohesion: 0.11
Nodes (37): aud_can_pull(), aud_close(), aud_open(), aud_open_now(), aud_pull_cb(), aud_swipe_cb(), aud_tap_cb(), aud_touch() (+29 more)

### Community 61 - "idle_refresh"
Cohesion: 0.09
Nodes (17): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _agy_file_reset(), agy_usage() (+9 more)

### Community 68 - "daemon.py"
Cohesion: 0.11
Nodes (10): ago(), claude_meta(), context_percent(), context_window(), _pct(), plan_usage(), read_status(), _scan_transcript() (+2 more)

### Community 71 - "notifications.py"
Cohesion: 0.24
Nodes (4): match_app(), parse_notify(), parse_record(), test_notify_parse()

### Community 72 - "base64.h"
Cohesion: 0.18
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 76 - "parse_pactl_sinks"
Cohesion: 0.40
Nodes (3): parse_pactl_sinks(), sink_label(), test_pactl_sinks()

### Community 77 - "sys"
Cohesion: 0.18
Nodes (5): describe_tool(), handle(), main(), _short(), _tool_title()

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.29
Nodes (6): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Yönler, Öneri: v1 Üst kat

### Community 82 - "now_playing"
Cohesion: 0.50
Nodes (5): now_playing(), parse_players(), pick_player(), _rank(), test_player_pick_prefers_music_over_browser()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 496 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **28 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `cli.py`, `logging`, `._battery_loop`, `daemon.py`?**
  _High betweenness centrality (0.039) - this node is a cross-community bridge._
- **Are the 9 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 9 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `Device` connect `Device` to `logging`, `daemon.py`, `Daemon`?**
  _High betweenness centrality (0.017) - this node is a cross-community bridge._
- **Should `touch.c` be split into smaller, more focused modules?**
  _Cohesion score 0.12631578947368421 - nodes in this community are weakly interconnected._
- **Why does `Host → knob` connect `ui_on_host_msg` to `theme.py`, `KnobPilot wire protocol`?**
  _High betweenness centrality (0.012) - this node is a cross-community bridge._