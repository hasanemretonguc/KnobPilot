# Graph Report - KnobPilot  (2026-12-10)

## Corpus Check
- 179 files · ~237,882 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 42 file(s) not represented in the graph (top: .woff2 24, (none) 6, .jsonl 4)

## Summary
- 1569 nodes · 3734 edges · 71 communities (53 shown, 18 thin omitted)
- Extraction: 95% EXTRACTED · 5% INFERRED · 0% AMBIGUOUS · INFERRED: 185 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `05dc0f7a`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- hw.h
- ui.c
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
- Issue #6 — Game Modu · tasarım özeti
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- _hypr_window
- boot_anim.c
- resources
- gen_r2.py
- touch_read_cb
- statusline-tee.sh
- on_game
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
- anim_run
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- ui_on_knob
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
- esp_reset_reason
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- lv_event_t
- idle_refresh
- flush_cb
- adaylar.md
- logging
- app_main
- NotificationReader
- sim/README.md
- sys
- Issue #6 — Game Modu · tasarım özeti
- sessions_set

## God Nodes (most connected - your core abstractions)
1. `ui_on_host_msg()` - 48 edges
2. `Daemon` - 44 edges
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
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
- `boot_anim_start()` --calls--> `esp_random()`  [INFERRED]
  firmware/main/boot_anim.c → tools/sim/stubs/esp_random.h
- `rx_task()` --calls--> `esp_timer_get_time()`  [INFERRED]
  firmware/main/proto.c → tools/sim/sim_main.c
- `Rules` --references--> `row_f1()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c

## Import Cycles
- None detected.

## Communities (71 total, 18 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 2 - "ui.c"
Cohesion: 0.07
Nodes (47): art_xfade_done(), auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_done_cb(), fade_mid_cb() (+39 more)

### Community 3 - "linux.py"
Cohesion: 0.05
Nodes (39): audio_outputs(), battery_devices(), focus_pid(), get_volume(), hypr_clients(), media_key(), now_playing(), _osd() (+31 more)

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
Cohesion: 0.40
Nodes (4): Adding a screen (page framework, #13), graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 17 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.15
Nodes (5): log_vprintf(), proto_init(), proto_send(), rx_task(), tx_raw()

### Community 19 - "display.c"
Cohesion: 0.11
Nodes (9): backlight_init(), display_backlight_on(), display_init(), flush_guard_cb(), flush_wait_cb(), perf_cb(), rounder_cb(), heap_caps_get_free_size() (+1 more)

### Community 20 - "Omarchy test checklist"
Cohesion: 0.10
Nodes (18): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+10 more)

### Community 22 - "_hypr_window"
Cohesion: 0.33
Nodes (5): _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude()

### Community 23 - "boot_anim.c"
Cohesion: 0.16
Nodes (26): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+18 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 28 - "on_game"
Cohesion: 0.20
Nodes (18): color_dist(), game_badge_render(), game_card_set(), game_chrome(), game_div_color(), game_end(), game_open(), game_orbit() (+10 more)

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
Nodes (34): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+26 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "ui_on_host_msg"
Cohesion: 0.14
Nodes (37): Host → knob, display_set_brightness(), proto_sendf(), anim_bright_cb(), arc_glide(), art_begin(), art_chunk(), art_end() (+29 more)

### Community 38 - "sys"
Cohesion: 0.13
Nodes (5): write(), write(), write(), write(), write()

### Community 39 - "Daemon"
Cohesion: 0.06
Nodes (7): Daemon, device_kind(), short_device_name(), Device, find_port(), Session, SessionTracker

### Community 40 - "anim_run"
Cohesion: 0.19
Nodes (11): display_get_brightness(), anim_run(), art_fade_in(), boot_done(), bright_ramp(), idle_dim_level(), idle_orbit(), idle_relight() (+3 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.10
Nodes (46): bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude(), build_claude_kit() (+38 more)

### Community 45 - "ui_on_knob"
Cohesion: 0.08
Nodes (32): proto_host_alive(), ask_remove(), aud_can_pull(), aud_close(), aud_open(), aud_open_now(), aud_pull_cb(), aud_timer_cb() (+24 more)

### Community 46 - "sim_main.c"
Cohesion: 0.13
Nodes (11): haptic_play(), main(), nvs_commit(), nvs_find(), nvs_get_blob(), nvs_get_u8(), nvs_set_blob(), nvs_set_u8() (+3 more)

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "base64.h"
Cohesion: 0.18
Nodes (4): esp_random(), b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "daemon.py"
Cohesion: 0.11
Nodes (10): parse_record(), ago(), _agy_file_reset(), agy_usage(), claude_meta(), context_percent(), _pct(), plan_usage() (+2 more)

### Community 52 - "cJSON"
Cohesion: 0.13
Nodes (8): check(), context_window(), focus(), _osascript(), _scan_transcript(), main(), tidy(), ttf()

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
Cohesion: 0.17
Nodes (6): menu.sh script, newpage.sh script, pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "lv_event_t"
Cohesion: 0.11
Nodes (34): haptic_play(), aud_swipe_cb(), aud_tap_cb(), btn_event_cb(), game_badge_cb(), game_drop(), game_handle_cb(), game_media_cb() (+26 more)

### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (15): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _rate(), Stats (+7 more)

### Community 68 - "logging"
Cohesion: 0.27
Nodes (5): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), ensure_home()

### Community 70 - "app_main"
Cohesion: 0.09
Nodes (9): battery_init(), battery_mv(), knob_init(), app_main(), battery_task(), i2c_bus_init(), lv_touch_read_cb(), touch_init() (+1 more)

### Community 75 - "sys"
Cohesion: 0.22
Nodes (5): describe_tool(), handle(), main(), _short(), _tool_title()

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 80 - "sessions_set"
Cohesion: 0.22
Nodes (16): Adding a page, Rules, Steps, The page kit (`kp_*`), The table entry (`page_def_t`), aud_render(), focus_mark(), kit_inner() (+8 more)

## Knowledge Gaps
- **2 isolated node(s):** `knobpilot`, `PATH`
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 505 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **18 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Host → knob` connect `ui_on_host_msg` to `theme.py`, `KnobPilot wire protocol`?**
  _High betweenness centrality (0.034) - this node is a cross-community bridge._
- **Are the 9 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 9 INFERRED edges - model-reasoned connections that need verification._
- **What connects `knobpilot`, `PATH` to the rest of the system?**
  _2 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `semantic()` connect `theme.py` to `ui_on_host_msg`?**
  _High betweenness centrality (0.031) - this node is a cross-community bridge._
- **Are the 5 inferred relationships involving `Daemon` (e.g. with `Device` and `DbusNotificationReader`) actually correct?**
  _`Daemon` has 5 INFERRED edges - model-reasoned connections that need verification._
- **Should `ui.c` be split into smaller, more focused modules?**
  _Cohesion score 0.06946386946386947 - nodes in this community are weakly interconnected._