# Graph Report - KnobPilot  (2026-12-10)

## Corpus Check
- 169 files · ~214,434 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 38 file(s) not represented in the graph (top: .woff2 24, (none) 6, .log 2)

## Summary
- 1536 nodes · 3613 edges · 73 communities (52 shown, 21 thin omitted)
- Extraction: 97% EXTRACTED · 3% INFERRED · 0% AMBIGUOUS · INFERRED: 116 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `58589dd4`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- battery.c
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
- ui_on_knob
- statusline-tee.sh
- os
- gen.py
- haptic.c
- issue-7/tools/gen_r2.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
- ui_on_host_msg
- gen_style_fonts.py
- Daemon
- idle_refresh
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- ui.c
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- sessions_set
- Issue #15 — Apple Watch arayüzü · görev listesi
- gen_runcat.py
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- daemon.py
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- lv_event_t
- idle_refresh
- adaylar.md
- sessions.py
- touch.c
- base64.h
- sim/README.md
- NotificationReader

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 44 edges
2. `ui_on_host_msg()` - 43 edges
3. `at()` - 41 edges
4. `label()` - 36 edges
5. `flex()` - 29 edges
6. `ui_init()` - 28 edges
7. `lab()` - 27 edges
8. `svg()` - 26 edges
9. `anim_run()` - 21 edges
10. `ui_on_knob()` - 19 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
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

## Communities (73 total, 21 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 2 - "on_theme"
Cohesion: 0.07
Nodes (49): anim_run(), art_fade_in(), auto_desc(), boot_done(), builtin_find(), color_u32(), current_desc(), entry_name() (+41 more)

### Community 3 - "linux.py"
Cohesion: 0.05
Nodes (37): audio_outputs(), battery_devices(), get_volume(), media_key(), now_playing(), _osd(), parse_bluetoothctl_info(), parse_headsetcontrol() (+29 more)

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
Cohesion: 0.16
Nodes (21): cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_run(), cmd_send(), cmd_snap(), cmd_status(), cmd_test() (+13 more)

### Community 9 - "gen_r1.py"
Cohesion: 0.15
Nodes (29): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+21 more)

### Community 10 - "theme.py"
Cohesion: 0.07
Nodes (31): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+23 more)

### Community 11 - "issue-15/gen.py"
Cohesion: 0.21
Nodes (24): arc(), path(), pt(), ask_overlay(), badge(), battery_face(), bubble(), dots() (+16 more)

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Issue #6 — Game Modu · görev listesi"
Cohesion: 0.29
Nodes (6): Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #6 — Game Modu · görev listesi, Ortak sahte durum, Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

### Community 14 - "KnobPilot"
Cohesion: 0.50
Nodes (3): graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 16 - "hw.h"
Cohesion: 0.11
Nodes (3): knob_init(), on_host_msg(), on_knob()

### Community 17 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 19 - "display.c"
Cohesion: 0.11
Nodes (10): backlight_init(), display_backlight_on(), display_init(), display_set_brightness(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb() (+2 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (18): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+10 more)

### Community 22 - "proto.c"
Cohesion: 0.15
Nodes (10): battery_mv(), app_main(), battery_task(), log_vprintf(), proto_host_alive(), proto_init(), proto_send(), proto_sendf() (+2 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.14
Nodes (27): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+19 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (29): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+21 more)

### Community 26 - "ui_on_knob"
Cohesion: 0.16
Nodes (17): ask_remove(), aud_can_pull(), aud_open(), aud_open_now(), aud_pull_cb(), aud_touch(), choice_pos(), knob_volume() (+9 more)

### Community 28 - "os"
Cohesion: 0.14
Nodes (3): write(), write(), _agy_file_reset()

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
Nodes (35): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+27 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "ui_on_host_msg"
Cohesion: 0.19
Nodes (29): Host → knob, art_begin(), art_chunk(), art_end(), ask_find(), aud_close(), aud_set(), bt_set() (+21 more)

### Community 38 - "gen_style_fonts.py"
Cohesion: 0.24
Nodes (4): check(), main(), tidy(), ttf()

### Community 39 - "Daemon"
Cohesion: 0.07
Nodes (5): Daemon, device_kind(), short_device_name(), Device, find_port()

### Community 40 - "idle_refresh"
Cohesion: 0.33
Nodes (9): arc_glide(), ctx_render(), ctx_value(), idle_refresh(), idle_styled(), usage_main(), usage_render(), usage_select() (+1 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (51): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+43 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.12
Nodes (43): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+35 more)

### Community 45 - "ui.c"
Cohesion: 0.06
Nodes (49): art_xfade_done(), aud_timer_cb(), backlight_on_cb(), bright_hide_cb(), bright_ramp(), build_idle(), cat_tick_cb(), color_dist() (+41 more)

### Community 46 - "sim_main.c"
Cohesion: 0.08
Nodes (13): flush_cb(), haptic_play(), main(), nvs_commit(), nvs_find(), nvs_get_blob(), nvs_get_u8(), nvs_set_blob() (+5 more)

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "sessions_set"
Cohesion: 0.45
Nodes (11): aud_render(), focus_mark(), kit_inner(), kit_row(), kit_sub(), queue_set(), row_f1(), row_f2() (+3 more)

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.25
Nodes (7): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.33
Nodes (5): Claude Code approval flow, Display styles, Knob → host, KnobPilot wire protocol, Themes

### Community 55 - "daemon.py"
Cohesion: 0.08
Nodes (8): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), parse_record(), ensure_home(), read_status(), Stats

### Community 57 - "Issue #15 — Apple Watch arayüzü · özet"
Cohesion: 0.33
Nodes (5): Issue #15 — Apple Watch arayüzü · özet, Puanlar (Tur 1 · claude · 1–5), Uygulamada yapılacak cila (inceleme bulgularından), Yönler, Öneri: v2 Liste

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.25
Nodes (4): pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "lv_event_t"
Cohesion: 0.12
Nodes (25): aud_swipe_cb(), aud_tap_cb(), btn_event_cb(), game_badge_cb(), game_drop(), game_handle_cb(), game_media_cb(), game_queue_cb() (+17 more)

### Community 61 - "idle_refresh"
Cohesion: 0.11
Nodes (15): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, ago(), agy_usage() (+7 more)

### Community 68 - "sessions.py"
Cohesion: 0.09
Nodes (18): focus_pid(), hypr_clients(), claude_meta(), context_percent(), context_window(), focus(), _host_app(), _hypr_window() (+10 more)

### Community 70 - "touch.c"
Cohesion: 0.24
Nodes (4): i2c_bus_init(), lv_touch_read_cb(), touch_init(), touch_read()

### Community 72 - "base64.h"
Cohesion: 0.50
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

## Knowledge Gaps
- **2 isolated node(s):** `PATH`, `knobpilot`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 497 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **21 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `linux.py`, `sessions.py`, `cli.py`, `NotificationReader`, `daemon.py`?**
  _High betweenness centrality (0.043) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `Device` and `DbusNotificationReader`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PATH`, `knobpilot` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `esp_restart()` connect `_hypr_window` to `sim_main.c`?**
  _High betweenness centrality (0.035) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `lvgl_port_lock()`) actually correct?**
  _`ui_on_host_msg()` has 4 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.06801346801346801 - nodes in this community are weakly interconnected._