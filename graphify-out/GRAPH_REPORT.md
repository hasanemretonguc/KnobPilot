# Graph Report - KnobPilot  (2026-12-15)

## Corpus Check
- 258 files · ~312,179 words
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 63 file(s) not represented in the graph (top: .woff2 24, .jsonl 14, (none) 10)

## Summary
- 2695 nodes · 6265 edges · 130 communities (95 shown, 35 thin omitted)
- Extraction: 93% EXTRACTED · 7% INFERRED · 0% AMBIGUOUS · INFERRED: 452 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `bcf9966c`
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- update_config
- on_theme
- wifi_link_cmd
- resources
- resources
- macos.py
- ui-fit-gate.sh
- json
- issue-6/tools/gen_r1.py
- theme.py
- math
- resources
- Issue #6 — Game Modu · görev listesi
- KnobPilot
- graphify-bootstrap.sh
- test_linux_parsers.py
- haptic_play
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- linux.py
- boot_anim.c
- resources
- issue-6/tools/gen_r2.py
- battery.c
- statusline-tee.sh
- Daemon
- issue-7/tools/gen.py
- firmware/main/main.c
- issue-7/tools/gen_r2.py
- KnobPilot × LegacyMultimedia Entegrasyon Araştırması (#5)
- dependencies
- project.yaml
- knobpilot
- power_task
- BleConn
- anim_run
- wifi_link.c
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
- Device
- sim_main.c
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- ui_on_host_msg
- Issue #15 — Apple Watch arayüzü · görev listesi
- daemon.py
- autosetup.py
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- test_ble.py
- Issue #29 — Uykudan kalkma · görev listesi
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- test_jog.py
- os
- HAPort
- settings_logic.py
- adaylar.md
- gen_style_fonts.py
- menubar.py
- make
- BleLink
- time
- battery_log.py
- base64.h
- test_ha.py
- sim/README.md
- test_wifi_nets.py
- AppDelegate
- link_mgr.c
- DbusNotificationReader
- Daemon
- Issue #6 — Game Modu · tasarım özeti
- ui.c
- String
- LoginItem
- subprocess
- Porting KnobOS features onto KnobPilot
- proto.c
- Msg
- StatusModel
- parse_sonora_queue
- parse_pactl_sinks
- kp_icon.h
- KnobPilot playbook
- idle_refresh
- run_with_daemon
- KnobPilot @VERSION@
- Injector
- setup-mangohud.sh
- manifest.json
- notifications.py
- BeaconListener
- Issue #29 — Uykudan kalkma · tasarım özeti
- 4. Porting plan
- build.sh
- Package.swift
- release.sh
- asyncio
- BatteryLog
- Client
- ._poll_blocking
- ble_link.c
- ._profile_sync
- ha.py
- clean_entities
- store.c
- FakeKnob
- gen_runcat.py
- ._battery_loop
- test_link_order.py
- save
- ._heard
- SystemPane
- FakeClient

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 57 edges
2. `ui_on_host_msg()` - 50 edges
3. `make()` - 42 edges
4. `at()` - 41 edges
5. `label()` - 36 edges
6. `haptic_play()` - 33 edges
7. `Device` - 33 edges
8. `flex()` - 29 edges
9. `lab()` - 27 edges
10. `svg()` - 26 edges

## Surprising Connections (you probably didn't know these)
- `Phase 3: AI limits multi-account + gauges (about 6-8 days)` --references--> `plan_usage()`  [INFERRED]
  docs/KNOBOS_PORT.md → host/knobpilot/sessions.py
- `Rules` --references--> `kit_bar()`  [INFERRED]
  docs/ADDING-A-PAGE.md → firmware/main/ui.c
- `Hızlandırma (tasarımdan bağımsız, her yönde aynı)` --references--> `ui_init()`  [INFERRED]
  design/issue-29/OZET.md → firmware/main/ui.c
- `Hızlandırma (tasarımdan bağımsız, her yönde aynı)` --references--> `server_task()`  [INFERRED]
  design/issue-29/OZET.md → firmware/main/wifi_link.c
- `1. KnobPilot architecture (what we build on)` --references--> `plan_usage()`  [INFERRED]
  docs/KNOBOS_PORT.md → host/knobpilot/sessions.py

## Import Cycles
- None detected.

## Communities (130 total, 35 thin omitted)

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

### Community 1 - "update_config"
Cohesion: 0.16
Nodes (11): ha_form_values(), login_item_enabled(), read_user_config(), set_login_item(), update_config(), buildAI(), buildHA(), hubSave_() (+3 more)

### Community 2 - "on_theme"
Cohesion: 0.13
Nodes (29): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), game_strip(), on_theme() (+21 more)

### Community 3 - "wifi_link_cmd"
Cohesion: 0.21
Nodes (22): pct_load(), pct_store_task(), device_key(), pages_load(), palette_load(), style_apply(), style_load(), theme_store_save() (+14 more)

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.06
Nodes (32): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), ensure_media_control(), _find(), find_brew() (+24 more)

### Community 8 - "json"
Cohesion: 0.08
Nodes (36): load(), _bat_text(), build_launcher_app(), cmd_battery(), cmd_deps(), cmd_flash(), cmd_ha(), cmd_hook() (+28 more)

### Community 9 - "issue-6/tools/gen_r1.py"
Cohesion: 0.15
Nodes (29): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+21 more)

### Community 10 - "theme.py"
Cohesion: 0.08
Nodes (29): builtin(), contrast(), lin(), rel(), current(), _derive(), from_alacritty(), from_colors_toml() (+21 more)

### Community 11 - "math"
Cohesion: 0.05
Nodes (68): ax_px(), badge2(), bub(), close_btn(), durum_page(), dyn(), fam(), fisheye() (+60 more)

### Community 12 - "resources"
Cohesion: 0.09
Nodes (21): confirm, danger, effects, id, name, run, resources, actions (+13 more)

### Community 13 - "Issue #6 — Game Modu · görev listesi"
Cohesion: 0.29
Nodes (6): Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #6 — Game Modu · görev listesi, Ortak sahte durum, Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

### Community 14 - "KnobPilot"
Cohesion: 0.40
Nodes (4): Adding a screen (page framework, #13), graphify, KnobPilot, UI fit review (mandatory, all agents)

### Community 16 - "test_linux_parsers.py"
Cohesion: 0.12
Nodes (13): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), parse_wpctl_volume(), parse_accps(), test_bluetoothctl_battery(), test_headsetcontrol_battery() (+5 more)

### Community 17 - "haptic_play"
Cohesion: 0.12
Nodes (32): haptic_play(), aud_can_pull(), aud_pull_cb(), aud_swipe_cb(), aud_tap_cb(), btn_event_cb(), game_badge_cb(), game_drop() (+24 more)

### Community 19 - "display.c"
Cohesion: 0.13
Nodes (7): backlight_init(), cpu_boost_cb(), display_init(), flush_cb(), flush_wait_cb(), perf_cb(), rounder_cb()

### Community 20 - "Omarchy test checklist"
Cohesion: 0.17
Nodes (11): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+3 more)

### Community 22 - "linux.py"
Cohesion: 0.18
Nodes (15): get_volume(), media_key(), now_playing(), _osd(), parse_players(), pick_player(), play_queue_item(), _rank() (+7 more)

### Community 23 - "boot_anim.c"
Cohesion: 0.14
Nodes (27): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+19 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "issue-6/tools/gen_r2.py"
Cohesion: 0.14
Nodes (29): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+21 more)

### Community 26 - "battery.c"
Cohesion: 0.13
Nodes (8): battery_init(), battery_mv(), battery_on_cable(), battery_pct_from_mv(), battery_poll(), pct_store(), style_restarted(), esp_reset_reason()

### Community 29 - "issue-7/tools/gen.py"
Cohesion: 0.07
Nodes (61): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+53 more)

### Community 30 - "firmware/main/main.c"
Cohesion: 0.04
Nodes (29): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr(), knob_init(), sample_cb() (+21 more)

### Community 31 - "issue-7/tools/gen_r2.py"
Cohesion: 0.08
Nodes (55): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+47 more)

### Community 32 - "KnobPilot × LegacyMultimedia Entegrasyon Araştırması (#5)"
Cohesion: 0.06
Nodes (34): 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi, 1. Yönetici Özeti, 2. Sistem Mimarisi ve Veri Akışı, 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları, 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri, 3.3 Fiziksel Montaj Konumları, 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik, 4.1 Taşıma Katmanları Karşılaştırması (+26 more)

### Community 33 - "dependencies"
Cohesion: 0.33
Nodes (5): dependencies, espressif/esp_lcd_st77916, espressif/esp_lvgl_port, idf, lvgl/lvgl

### Community 34 - "project.yaml"
Cohesion: 0.40
Nodes (4): desc, name, project, root

### Community 37 - "power_task"
Cohesion: 0.15
Nodes (15): battery_state(), display_backlight_on(), display_set_backlight_cap(), display_set_brightness(), power_task(), proto_host_alive(), proto_link(), proto_link_name() (+7 more)

### Community 39 - "anim_run"
Cohesion: 0.10
Nodes (33): display_get_brightness(), display_panel_sleep(), touch_lowpower(), anim_run(), art_fade_in(), boot_done(), bright_ramp(), game_badge_render() (+25 more)

### Community 40 - "wifi_link.c"
Cohesion: 0.06
Nodes (61): ble_link_on(), ble_link_power(), ble_link_start(), ble_link_stop(), handle_line(), rx_task(), link_mgr_pause(), proto_set_ble() (+53 more)

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (51): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+43 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.10
Nodes (46): bt_color(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip(), build_bt(), build_chrome(), build_claude() (+38 more)

### Community 45 - "Device"
Cohesion: 0.11
Nodes (4): Device, read(), read(), read()

### Community 46 - "sim_main.c"
Cohesion: 0.05
Nodes (10): battery_state(), flush_cb(), haptic_play(), link_mgr_can(), link_mgr_prefer(), link_mgr_radio(), proto_send(), run() (+2 more)

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "ui_on_host_msg"
Cohesion: 0.11
Nodes (50): Rules, Host → knob, proto_sendf(), art_begin(), art_chunk(), art_end(), ask_find(), aud_close() (+42 more)

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "daemon.py"
Cohesion: 0.07
Nodes (24): 1. KnobPilot architecture (what we build on), 6. Companion (Swift) -> Python host: what must move, _desktop_alert(), focus_pid(), hypr_clients(), ago(), claude_meta(), context_percent() (+16 more)

### Community 52 - "autosetup.py"
Cohesion: 0.15
Nodes (15): apply_profile(), build_profile(), decide(), _diff(), known_networks(), _load_state(), _mac_wifi_iface(), mark_synced() (+7 more)

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.06
Nodes (31): Adding a page, Steps, The page kit (`kp_*`), The table entry (`page_def_t`), Battery: where it goes (#20, #22), Behaviour on the battery, Measuring, Not done (+23 more)

### Community 55 - "test_ble.py"
Cohesion: 0.06
Nodes (27): load(), pair_message(), handshake(), host_answer(), knob_ok(), load_key(), mac(), read_line() (+19 more)

### Community 56 - "Issue #29 — Uykudan kalkma · görev listesi"
Cohesion: 0.25
Nodes (7): Cihaz bağlamı, Görevler, İstek, Issue #29 — Uykudan kalkma · görev listesi, Ortak sahte durum, Süre (koddan tahmin, cihazda ölçülmedi), Tık sayısı (uyandıran çevirme dahil değil)

### Community 57 - "Issue #15 — Apple Watch arayüzü · özet"
Cohesion: 0.29
Nodes (6): Araştırma (Apple Watch uygulama menüsü), Issue #15 — Apple Watch arayüzü · özet, Puanlar (claude · 1–5), Uygulamada yapılacak cila, Yönler (Tur 2), Öneri: v6 Petek · düğme yakınlaştırır (v4'ün gezintisiyle birlikte)

### Community 58 - "Issue #9 — Farklı tasarımlar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Ekrana sığma düzeltmesi (Tur 2'den sonra), Issue #9 — Farklı tasarımlar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulguları), Yönler, Öneri: önce v3 Manşet, sonra sırayla diğerleri

### Community 59 - "run.sh script"
Cohesion: 0.14
Nodes (7): menu.sh script, menuwalk.sh script, newpage.sh script, pages2.sh script, pages.sh script, run.sh script, thumbs.sh script

### Community 60 - "test_jog.py"
Cohesion: 0.09
Nodes (14): handle(), Injector, plan(), status(), trusted(), FakeDaemon, FakeInj, test_handle_injects_when_trusted() (+6 more)

### Community 61 - "os"
Cohesion: 0.08
Nodes (16): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _agy_file_reset(), agy_usage() (+8 more)

### Community 63 - "settings_logic.py"
Cohesion: 0.10
Nodes (17): full_disk_access_hint(), ha_save_values(), ha_test_url(), http_get(), hub_test_url(), normalize_url(), _summary(), test_ha() (+9 more)

### Community 65 - "gen_style_fonts.py"
Cohesion: 0.20
Nodes (5): check(), main(), tidy(), ttf(), draw()

### Community 66 - "menubar.py"
Cohesion: 0.19
Nodes (11): ax_line(), build_model(), enabled(), ha_line(), link_line(), fake(), test_enabled(), test_ha_lines() (+3 more)

### Community 67 - "make"
Cohesion: 0.09
Nodes (24): make(), bg(), run(), buildWifi(), field(), haTest_(), hubTest_(), label() (+16 more)

### Community 69 - "time"
Cohesion: 0.21
Nodes (11): _append(), format_live(), format_report(), load(), mark(), report(), sample(), _slope_mv_per_h() (+3 more)

### Community 70 - "battery_log.py"
Cohesion: 0.15
Nodes (10): _cable_time(), _dur(), format_report(), report(), _steps(), write_external(), _k(), test_external_file_keeps_other_entries() (+2 more)

### Community 71 - "base64.h"
Cohesion: 0.67
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 72 - "test_ha.py"
Cohesion: 0.13
Nodes (13): parse_printer(), service_for(), make(), test_poll_toggle_and_climate_debounce(), go(), test_polling_only_while_visible(), go(), test_printer_actions_press_the_button() (+5 more)

### Community 74 - "test_wifi_nets.py"
Cohesion: 0.15
Nodes (13): done(), bars_text(), cached_note(), saved_rows(), scan_rows(), signal_bars(), _daemon(), test_bars_thresholds() (+5 more)

### Community 75 - "AppDelegate"
Cohesion: 0.09
Nodes (10): AppDelegate, SettingsPane, aiLimits, general, homeAssistant, .icon, .id, .title (+2 more)

### Community 76 - "link_mgr.c"
Cohesion: 0.08
Nodes (24): ble_link_linked(), ble_link_state(), first(), go(), link_mgr_can(), link_mgr_cmd(), link_mgr_poke(), link_mgr_prefer() (+16 more)

### Community 77 - "DbusNotificationReader"
Cohesion: 0.17
Nodes (4): DbusNotificationReader, match_app(), parse_notify(), test_notify_parse()

### Community 78 - "Daemon"
Cohesion: 0.15
Nodes (8): Darwin, Daemon, .configURL, .logURL, .plistURL, .socketPath, SimpleError, .errorDescription

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

### Community 80 - "ui.c"
Cohesion: 0.05
Nodes (43): art_xfade_done(), ask_remove(), aud_timer_cb(), aud_touch(), bright_hide_cb(), cat_set_cpu(), cat_tick_cb(), choice_pos() (+35 more)

### Community 81 - "String"
Cohesion: 0.14
Nodes (12): AppKit, SavedNet, .id, ScanAP, .bars, .id, WifiModel, .live (+4 more)

### Community 82 - "LoginItem"
Cohesion: 0.17
Nodes (7): LoginItem, .enabled, .statusText, GeneralPane, .agentText, .body, .body

### Community 83 - "subprocess"
Cohesion: 0.26
Nodes (13): delete(), get(), _mac(), _read(), set(), _write(), read_old_hub_token(), settings_request() (+5 more)

### Community 84 - "Porting KnobOS features onto KnobPilot"
Cohesion: 0.25
Nodes (7): 2. Baseline build, 3. Feature gap table, 5. Risks, 7. Open questions for the user, 8. Native menu bar + Settings app (macOS), Porting KnobOS features onto KnobPilot, What KnobPilot has that KnobOS lacks (the gain)

### Community 85 - "proto.c"
Cohesion: 0.11
Nodes (8): dispatch_task(), log_vprintf(), proto_push_line(), proto_send(), send_json(), tcp_write_all(), tx_raw(), usb_rx_task()

### Community 86 - "Msg"
Cohesion: 0.21
Nodes (8): AILimitsPane, .body, HomeAssistantPane, .body, Msg, MsgText, .body, .body

### Community 87 - "StatusModel"
Cohesion: 0.15
Nodes (6): Foundation, StatusModel, .axLine, .haLine, .linkLine, ServiceManagement

### Community 89 - "parse_sonora_queue"
Cohesion: 0.40
Nodes (3): parse_sonora_queue(), queue(), test_sonora_queue_parse()

### Community 90 - "parse_pactl_sinks"
Cohesion: 0.33
Nodes (4): audio_outputs(), parse_pactl_sinks(), sink_label(), test_pactl_sinks()

### Community 91 - "kp_icon.h"
Cohesion: 0.27
Nodes (4): kp_icon_create(), kp_icon_draw(), kp_icon_font(), kp_icon_str()

### Community 92 - "KnobPilot playbook"
Cohesion: 0.25
Nodes (7): arastirma, arayuz, cihaz, genel, hata, KnobPilot playbook, ozellik

### Community 93 - "idle_refresh"
Cohesion: 0.29
Nodes (10): arc_glide(), bt_pct_str(), ctx_render(), ctx_value(), idle_refresh(), idle_styled(), usage_main(), usage_render() (+2 more)

### Community 94 - "run_with_daemon"
Cohesion: 0.15
Nodes (9): _launchctl(), run_with_daemon(), glyph(), init(), menuNeedsUpdate_(), openSettings_(), quit_(), restart_() (+1 more)

### Community 96 - "KnobPilot @VERSION@"
Cohesion: 0.33
Nodes (5): Flash the firmware, Install (macOS 14+, Apple Silicon or Intel), KnobPilot @VERSION@, Known limits / untested, What's new

### Community 99 - "manifest.json"
Cohesion: 0.12
Nodes (15): author, barWidget, allowMultiple, category, defaultSection, description, displayName, description (+7 more)

### Community 100 - "notifications.py"
Cohesion: 0.11
Nodes (5): app_of(), macos_bluetooth_ok(), NotificationReader, parse_record(), test_no_bluetooth_without_usage_description()

### Community 102 - "Issue #29 — Uykudan kalkma · tasarım özeti"
Cohesion: 0.33
Nodes (5): Hızlandırma (tasarımdan bağımsız, her yönde aynı), Issue #29 — Uykudan kalkma · tasarım özeti, Notlar, Puanlar (tek tur, kör inceleyici: claude), Uygulamada yapılacak cila (inceleme bulguları; ekranlara henüz işlenmedi)

### Community 103 - "4. Porting plan"
Cohesion: 0.22
Nodes (5): 4. Porting plan, Phase 1: Tally + Jog Dial (about 4-6 days), Phase 2: HA Home + Printer (about 6-9 days), Phase 3: AI limits multi-account + gauges (about 6-8 days), Phase 4: The rest (about 4-7 days, each item independent)

### Community 110 - "asyncio"
Cohesion: 0.31
Nodes (4): _daemon(), _Device, test_pages_cmd_needs_a_knob(), test_pages_cmd_sends_off_and_returns_list()

### Community 112 - "Client"
Cohesion: 0.31
Nodes (3): Client, HAError, test_offline_marks_rows_unavailable_and_unconfigured_is_empty()

### Community 113 - "._poll_blocking"
Cohesion: 0.22
Nodes (4): printer_template(), states_template(), test_printer_template_uses_label_and_extra_ids(), test_template_embeds_ids_as_json_list()

### Community 114 - "ble_link.c"
Cohesion: 0.16
Nodes (9): adv_start(), auth_timeout(), ble_link_kick(), ble_link_send(), chr_access(), gap_event(), notify(), on_sync() (+1 more)

### Community 116 - "ha.py"
Cohesion: 0.18
Nodes (12): build_item(), climate_target(), clip(), _fmt_t(), _hm(), _num(), printer_message(), state_label() (+4 more)

### Community 117 - "clean_entities"
Cohesion: 0.25
Nodes (5): build_items(), clean_entities(), kind_of(), test_clean_entities_validates_caps_and_infers_kind(), test_items_colours_values_and_unavailable()

### Community 118 - "store.c"
Cohesion: 0.14
Nodes (7): hex(), nib(), store_open(), store_save(), store_sd_ok(), store_seal(), sd_save()

### Community 123 - "test_link_order.py"
Cohesion: 0.24
Nodes (11): linktest(), radios(), run(), test_auto_wifi_first_then_alternates(), test_ble_order_starts_on_bluetooth(), test_host_order_applies_when_not_linked(), test_linked_radio_stays(), test_only_what_is_possible() (+3 more)

### Community 124 - "save"
Cohesion: 0.47
Nodes (4): clean_nets(), load(), save(), test_cache_roundtrip_drops_extras()

### Community 125 - "._heard"
Cohesion: 0.50
Nodes (3): is_knob(), knob_id_from_name(), test_name_and_service_filter()

### Community 126 - "SystemPane"
Cohesion: 0.40
Nodes (3): SystemPane, accessibility, fullDisk

## Knowledge Gaps
- **31 isolated node(s):** `knobpilot`, `PackageDescription`, `Darwin`, `.socketPath`, `.configURL` (+26 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 890 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **35 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

- **Why does `Daemon` connect `Daemon` to `notifications.py`, `4. Porting plan`, `json`, `test_wifi_nets.py`, `Device`, `DbusNotificationReader`, `BatteryLog`, `._profile_sync`, `daemon.py`, `._handle_client`, `._battery_loop`, `HAPort`, `._on_device_msg`?**
  _High betweenness centrality (0.031) - this node is a cross-community bridge._
- **Are the 8 inferred relationships involving `Daemon` (e.g. with `BatteryLog` and `Device`) actually correct?**
  _`Daemon` has 8 INFERRED edges - model-reasoned connections that need verification._
- **What connects `knobpilot`, `PackageDescription`, `Darwin` to the rest of the system?**
  _31 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `Device` connect `Device` to `daemon.py`, `Daemon`, `BeaconListener`, `test_ble.py`?**
  _High betweenness centrality (0.026) - this node is a cross-community bridge._
- **Are the 10 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 10 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.1310344827586207 - nodes in this community are weakly interconnected._