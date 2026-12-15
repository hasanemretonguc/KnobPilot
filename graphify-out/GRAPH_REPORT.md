# Graph Report - KnobPilot  (2026-12-15)

## Corpus Check
<<<<<<< HEAD
- 258 files · ~312,179 words
=======
- 241 files · ~300,890 words
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- Verdict: corpus is large enough that graph structure adds value.
- Unclassified: 63 file(s) not represented in the graph (top: .woff2 24, .jsonl 14, (none) 10)

## Summary
<<<<<<< HEAD
- 2718 nodes · 6184 edges · 147 communities (98 shown, 49 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 379 edges (avg confidence: 0.85)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `0ebfcab1`
=======
- 2459 nodes · 5702 edges · 110 communities (86 shown, 24 thin omitted)
- Extraction: 94% EXTRACTED · 6% INFERRED · 0% AMBIGUOUS · INFERRED: 336 edges (avg confidence: 0.86)
- Token cost: 0 input · 0 output

## Graph Freshness
- Built from commit: `1416b879`
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- Run `git rev-parse HEAD` and compare to check if the graph is stale.
- Run `graphify update .` after code changes (no API cost).

## Community Hubs (Navigation)
- issue-9/tools/gen.py
- subprocess
- on_theme
- sim_main.c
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
- notifications.py
- xSemaphoreTake
- graphify-autopush.sh
- display.c
- Omarchy test checklist
- install-linux.sh
- linux.py
- boot_anim.c
- resources
- gen_r2.py
- battery.c
- statusline-tee.sh
- Daemon
- gen.py
<<<<<<< HEAD
- Daemon
=======
- firmware/main/main.c
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- issue-7/tools/gen_r2.py
- _hypr_window
- dependencies
- project.yaml
- knobpilot
<<<<<<< HEAD
- firmware/main/main.c
- BleConn
- ui.c
=======
- haptic.c
- daemon.py
- on_game
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- wifi_link.c
- ui-fit-snap.sh
- issue-7/tools/gen_r1.py
- lv_obj_t
<<<<<<< HEAD
- Device
=======
- ov_show_current
- sim_main.c
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- Issue #7 — Temalar · görev listesi
- Issue #7 — Temalar · tasarım özeti
- ui_on_host_msg
- Issue #15 — Apple Watch arayüzü · görev listesi
- sessions.py
- autosetup.py
- Issue #9 — Farklı tasarımlar · görev listesi
- KnobPilot wire protocol
- make
- Issue #29 — Uykudan kalkma · görev listesi
- Issue #15 — Apple Watch arayüzü · özet
- Issue #9 — Farklı tasarımlar · tasarım özeti
- run.sh script
- test_jog.py
- daemon.py
- HAPort
- settings_logic.py
- adaylar.md
<<<<<<< HEAD
- test_ble.py
- menubar.py
- firmware/main/main.c
=======
- .request
- menubar.py
- make
- NotificationReader
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- time
- battery_log.py
- base64.h
- test_ha.py
- sim/README.md
- test_wifi_nets.py
- AppDelegate
<<<<<<< HEAD
- link_mgr.c
=======
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- DbusNotificationReader
- Daemon
- Issue #6 — Game Modu · tasarım özeti
- ui.c
- Msg
- LoginItem
- app_main
- Porting KnobOS features onto KnobPilot
<<<<<<< HEAD
- ui_on_knob
- Msg
=======
- proto.c
- Settings.swift
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- StatusModel
- on_game
- pwr.c
- test_usage_and_fps.py
- KnobPilot playbook
- test_theme.py
- run_with_daemon
<<<<<<< HEAD
- kp_icon.h
=======
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- KnobPilot @VERSION@
- Injector
- setup-mangohud.sh
- manifest.json
<<<<<<< HEAD
- notifications.py
- task.h
=======
- FakeClient
- ui_init
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- Issue #29 — Uykudan kalkma · tasarım özeti
- os
- build.sh
- Package.swift
- release.sh
<<<<<<< HEAD
- ._battery_loop
- parse_pactl_sinks
- Client
- printer_template
- ble_link.c
- haptic.c
- ha.py
- ._sessions_loop
- store.c
- asyncio
- claude_add_event
- Settings.swift
- test_link_order.py
- clean_entities
- wifi_link_cmd
- pwr_count
- contrast
- FakeClient

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 51 edges
2. `ui_on_host_msg()` - 44 edges
3. `make()` - 42 edges
4. `at()` - 41 edges
5. `label()` - 36 edges
6. `Device` - 33 edges
7. `flex()` - 29 edges
8. `lab()` - 27 edges
9. `svg()` - 26 edges
10. `ui_init()` - 25 edges

## Surprising Connections (you probably didn't know these)
- `Host → knob` --references--> `semantic()`  [INFERRED]
  docs/PROTOCOL.md → host/knobpilot/theme.py
=======
- asyncio
- Client
- ._poll_blocking
- ha.py

## God Nodes (most connected - your core abstractions)
1. `Daemon` - 56 edges
2. `ui_on_host_msg()` - 50 edges
3. `at()` - 41 edges
4. `make()` - 38 edges
5. `label()` - 36 edges
6. `haptic_play()` - 32 edges
7. `flex()` - 29 edges
8. `Device` - 28 edges
9. `lab()` - 27 edges
10. `svg()` - 26 edges

## Surprising Connections (you probably didn't know these)
- `Phase 3: AI limits multi-account + gauges (about 6-8 days)` --references--> `plan_usage()`  [INFERRED]
  docs/KNOBOS_PORT.md → host/knobpilot/sessions.py
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
- `Hızlandırma (tasarımdan bağımsız, her yönde aynı)` --references--> `ui_init()`  [INFERRED]
  design/issue-29/OZET.md → firmware/main/ui.c
- `Hızlandırma (tasarımdan bağımsız, her yönde aynı)` --references--> `server_task()`  [INFERRED]
  design/issue-29/OZET.md → firmware/main/wifi_link.c
- `1. KnobPilot architecture (what we build on)` --references--> `plan_usage()`  [INFERRED]
  docs/KNOBOS_PORT.md → host/knobpilot/sessions.py
- `6. Companion (Swift) -> Python host: what must move` --references--> `plan_usage()`  [INFERRED]
  docs/KNOBOS_PORT.md → host/knobpilot/sessions.py

## Import Cycles
- None detected.

<<<<<<< HEAD
## Communities (147 total, 49 thin omitted)
=======
## Communities (110 total, 24 thin omitted)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 0 - "issue-9/tools/gen.py"
Cohesion: 0.08
Nodes (88): arc(), arc_path(), arrow(), ask_body(), at(), build(), cell(), cssvars() (+80 more)

<<<<<<< HEAD
### Community 1 - "subprocess"
Cohesion: 0.26
Nodes (13): delete(), get(), _mac(), _read(), set(), _write(), read_old_hub_token(), settings_request() (+5 more)

### Community 2 - "on_theme"
Cohesion: 0.12
Nodes (30): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), feed_add(), game_strip(), on_theme() (+22 more)

### Community 3 - "sim_main.c"
Cohesion: 0.06
Nodes (11): style_restarted(), battery_state(), esp_reset_reason(), flush_cb(), link_mgr_can(), link_mgr_prefer(), link_mgr_radio(), proto_send() (+3 more)
=======
### Community 1 - "login_item_enabled"
Cohesion: 0.22
Nodes (5): parse_record(), login_item_enabled(), set_login_item(), toggleLogin_(), test_login_item()

### Community 2 - "on_theme"
Cohesion: 0.13
Nodes (28): auto_desc(), builtin_find(), color_u32(), current_desc(), entry_name(), fade_mid_cb(), on_theme(), pal_light() (+20 more)

### Community 3 - "wifi_link_cmd"
Cohesion: 0.20
Nodes (22): pct_load(), pct_store_task(), on_pages(), pages_load(), pages_mask(), style_apply(), style_load(), theme_store_save() (+14 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 4 - "resources"
Cohesion: 0.05
Nodes (41): confirm, danger, effects, estimate, group, id, name, params (+33 more)

### Community 5 - "resources"
Cohesion: 0.05
Nodes (39): abort_warning, confirm, cwd, danger, effects, estimate, group, holds (+31 more)

### Community 6 - "macos.py"
Cohesion: 0.06
Nodes (32): fetch(), _music_art(), _spotify_art(), to_rgb565(), _url_art(), ensure_media_control(), _find(), find_brew() (+24 more)

### Community 8 - "cli.py"
Cohesion: 0.10
<<<<<<< HEAD
Nodes (31): _bat_text(), cmd_battery(), cmd_deps(), cmd_flash(), cmd_ha(), cmd_hook(), cmd_install_hooks(), cmd_install_statusline() (+23 more)
=======
Nodes (31): _bat_text(), cmd_battery(), cmd_deps(), cmd_flash(), cmd_hook(), cmd_install_hooks(), cmd_install_statusline(), cmd_power() (+23 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 9 - "gen_r1.py"
Cohesion: 0.06
Nodes (39): arc_path(), bezel_bottom(), bezel_full(), btn(), bubble(), card(), cell(), dots() (+31 more)

### Community 10 - "theme.py"
Cohesion: 0.15
Nodes (17): _derive(), from_alacritty(), from_colors_toml(), _hex(), _hue_sat(), _in_hue(), load_path(), _load_toml() (+9 more)

### Community 11 - "issue-15/gen.py"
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

### Community 16 - "notifications.py"
<<<<<<< HEAD
Cohesion: 0.11
Nodes (13): parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), parse_accps(), match_app(), parse_notify(), test_bluetoothctl_battery(), test_headsetcontrol_battery() (+5 more)

### Community 17 - "xSemaphoreTake"
Cohesion: 0.13
Nodes (29): ble_link_on(), ble_link_power(), ble_link_stop(), handle_line(), rx_task(), link_mgr_pause(), task(), proto_set_ble() (+21 more)

### Community 19 - "display.c"
Cohesion: 0.12
Nodes (11): backlight_init(), cpu_boost_cb(), display_backlight_on(), display_init(), display_set_backlight_cap(), display_set_brightness(), flush_cb(), flush_wait_cb() (+3 more)
=======
Cohesion: 0.14
Nodes (11): battery_devices(), parse_bluetoothctl_info(), parse_headsetcontrol(), parse_upower(), parse_accps(), test_bluetoothctl_battery(), test_headsetcontrol_battery(), test_headsetcontrol_charging_keeps_last_level() (+3 more)

### Community 17 - "lv_event_t"
Cohesion: 0.11
Nodes (34): haptic_play(), aud_can_pull(), aud_open(), aud_open_now(), aud_pull_cb(), aud_swipe_cb(), aud_tap_cb(), aud_touch() (+26 more)

### Community 19 - "display.c"
Cohesion: 0.14
Nodes (7): backlight_init(), cpu_boost_cb(), display_init(), flush_cb(), flush_wait_cb(), perf_cb(), rounder_cb()
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 20 - "Omarchy test checklist"
Cohesion: 0.17
Nodes (11): 1. Install, 2. Theme, 3. Home page (playerctl / wpctl), 4. System page, 5. Inbox (D-Bus notifications), 6. Claude page, 7. Recovery, Home PC (Omarchy) setup state (2026-12-05) (+3 more)

### Community 22 - "linux.py"
<<<<<<< HEAD
Cohesion: 0.11
Nodes (23): audio_outputs(), battery_devices(), focus_pid(), get_volume(), media_key(), now_playing(), _osd(), parse_players() (+15 more)
=======
Cohesion: 0.15
Nodes (19): focus_pid(), get_volume(), hypr_clients(), media_key(), now_playing(), _osd(), parse_players(), parse_wpctl_volume() (+11 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 23 - "boot_anim.c"
Cohesion: 0.14
Nodes (27): boot_anim_start(), cl(), cyber_build(), cyber_frame(), d20_build(), d20_frame(), dash_build(), dash_frame() (+19 more)

### Community 24 - "resources"
Cohesion: 0.15
Nodes (12): resources, cwd, desc, estimate, group, id, kind, name (+4 more)

### Community 25 - "gen_r2.py"
Cohesion: 0.14
Nodes (28): arc_path(), badge(), bezel_game_bottom(), bezel_game_full(), btn(), card(), cell(), dots() (+20 more)

### Community 26 - "battery.c"
<<<<<<< HEAD
Cohesion: 0.11
Nodes (6): battery_mv(), battery_on_cable(), battery_pct_from_mv(), battery_poll(), battery_state(), pct_store()
=======
Cohesion: 0.07
Nodes (9): battery_mv(), battery_on_cable(), battery_pct_from_mv(), battery_poll(), pct_store(), take(), lv_touch_read_cb(), touch_read() (+1 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 29 - "gen.py"
Cohesion: 0.07
Nodes (60): actions(), arc(), arc_path(), badge(), box(), btn(), card(), cell() (+52 more)

<<<<<<< HEAD
### Community 30 - "Daemon"
Cohesion: 0.11
Nodes (3): Phase 1: Tally + Jog Dial (about 4-6 days), cmd_run(), Daemon
=======
### Community 30 - "firmware/main/main.c"
Cohesion: 0.07
Nodes (14): battery_init(), flush_guard_cb(), knob_init(), app_main(), deep_sleep(), on_host_msg(), on_knob(), report_last_panic() (+6 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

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

<<<<<<< HEAD
### Community 37 - "firmware/main/main.c"
Cohesion: 0.11
Nodes (17): power_task(), dispatch_task(), log_vprintf(), proto_host_alive(), proto_init(), proto_link(), proto_link_name(), proto_push_line() (+9 more)

### Community 38 - "BleConn"
Cohesion: 0.06
Nodes (11): BleConn, BleLink, is_knob(), knob_id_from_name(), FakeKnob, open_conn(), test_device_picks_bluetooth_and_exchanges_lines(), test_handshake_over_ble_pieces() (+3 more)

### Community 39 - "ui.c"
Cohesion: 0.05
Nodes (57): aud_can_pull(), aud_close(), aud_open(), aud_open_now(), aud_pull_cb(), aud_swipe_cb(), aud_tap_cb(), aud_timer_cb() (+49 more)

### Community 40 - "wifi_link.c"
Cohesion: 0.09
Nodes (28): apply_ps(), auth_name(), authenticate(), beacon(), beacon_wanted(), client_task(), eq_const(), hmac_hex() (+20 more)
=======
### Community 37 - "haptic.c"
Cohesion: 0.42
Nodes (6): haptic_effect(), haptic_init(), haptic_task(), play_seq(), rd(), wr()

### Community 38 - "daemon.py"
Cohesion: 0.07
Nodes (13): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), go(), _desktop_alert(), device_kind(), short_device_name() (+5 more)

### Community 39 - "on_game"
Cohesion: 0.14
Nodes (23): display_get_brightness(), bright_ramp(), color_dist(), game_badge_render(), game_card_set(), game_chrome(), game_div_color(), game_end() (+15 more)

### Community 40 - "wifi_link.c"
Cohesion: 0.07
Nodes (35): proto_set_tcp(), apply_ps(), auth_name(), authenticate(), beacon(), beacon_wanted(), client_task(), conn_task() (+27 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 43 - "issue-7/tools/gen_r1.py"
Cohesion: 0.09
Nodes (50): arc(), arc_path(), badge(), box(), btn(), card(), cell(), cssvars() (+42 more)

### Community 44 - "lv_obj_t"
Cohesion: 0.10
<<<<<<< HEAD
Nodes (47): bt_color(), bt_icon(), bt_idle_fill(), bt_pct_str(), build_audio(), build_bright_chip(), build_bt(), build_chrome() (+39 more)

### Community 45 - "Device"
Cohesion: 0.08
Nodes (5): Device, read(), read(), read(), BeaconListener
=======
Nodes (53): Rules, aud_render(), bt_color(), bt_draw(), bt_icon(), bt_idle_fill(), build_audio(), build_bright_chip() (+45 more)

### Community 45 - "ov_show_current"
Cohesion: 0.32
Nodes (8): ask_remove(), claude_add_event(), ov_answer(), ov_btn_cb(), ov_render_choice(), ov_show_current(), ov_tick_cb(), st_ask_hint_hook()

### Community 46 - "sim_main.c"
Cohesion: 0.06
Nodes (7): battery_state(), flush_cb(), haptic_play(), proto_send(), run(), snap(), touch_read_cb()
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 47 - "Issue #7 — Temalar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var (tasarımın üstüne kurulduğu şey), Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #7 — Temalar · görev listesi, Ortak sahte durum, Tur 1 ölçümü (kayıt), Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4) (+1 more)

### Community 48 - "Issue #7 — Temalar · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #7 — Temalar · tasarım özeti, Puanlar (akış puanı · görev ortalaması, 1–5), Tur 3'te v1'de değişenler (Tur 2 bulgularından), Uygulama notları, Uygulamada yapılacak cila (Tur 3 bulgularından), Yönler, Öneri: v1 Kartela

### Community 49 - "ui_on_host_msg"
<<<<<<< HEAD
Cohesion: 0.16
Nodes (37): Rules, Host → knob, art_begin(), art_chunk(), art_end(), art_xfade_done(), ask_find(), aud_render() (+29 more)
=======
Cohesion: 0.09
Nodes (55): Host → knob, battery_state(), display_set_backlight_cap(), display_set_brightness(), power_task(), dispatch_task(), proto_host_alive(), proto_link() (+47 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 50 - "Issue #15 — Apple Watch arayüzü · görev listesi"
Cohesion: 0.22
Nodes (8): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #15 — Apple Watch arayüzü · görev listesi, Ortak sahte durum, Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun), Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

### Community 51 - "sessions.py"
<<<<<<< HEAD
Cohesion: 0.14
Nodes (12): hypr_clients(), context_percent(), focus(), _host_app(), _hypr_window(), _is_agy(), _is_agy_name(), _is_claude() (+4 more)

### Community 52 - "autosetup.py"
Cohesion: 0.16
=======
Cohesion: 0.07
Nodes (23): check(), 1. KnobPilot architecture (what we build on), 6. Companion (Swift) -> Python host: what must move, ago(), _agy_file_reset(), agy_usage(), claude_meta(), context_percent() (+15 more)

### Community 52 - "autosetup.py"
Cohesion: 0.15
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
Nodes (15): apply_profile(), build_profile(), decide(), _diff(), known_networks(), _load_state(), _mac_wifi_iface(), mark_synced() (+7 more)

### Community 53 - "Issue #9 — Farklı tasarımlar · görev listesi"
Cohesion: 0.20
Nodes (9): Bugün ne var, Cihaz bağlamı (persona'ya ek), Görevler, İstek (issue), Issue #9 — Farklı tasarımlar · görev listesi, Ortak sahte durum, Stil seçimi (bütün yönlerde aynı mekanizma), Tur 1 ölçümü (kayıt; sayım Home'dan başlar) (+1 more)

### Community 54 - "KnobPilot wire protocol"
Cohesion: 0.06
Nodes (31): Adding a page, Steps, The page kit (`kp_*`), The table entry (`page_def_t`), Battery: where it goes (#20, #22), Behaviour on the battery, Measuring, Not done (+23 more)

<<<<<<< HEAD
### Community 55 - "make"
Cohesion: 0.09
Nodes (24): make(), bg(), run(), buildWifi(), field(), haTest_(), hubTest_(), label() (+16 more)
=======
### Community 55 - "Device"
Cohesion: 0.05
Nodes (20): Device, read(), BeaconListener, handshake(), host_answer(), knob_ok(), load_key(), mac() (+12 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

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

<<<<<<< HEAD
### Community 61 - "daemon.py"
Cohesion: 0.10
Nodes (11): build_launcher_app(), cmd_install_service(), _install_systemd(), load(), _desktop_alert(), ensure_home(), ago(), clean_nets() (+3 more)

### Community 63 - "settings_logic.py"
Cohesion: 0.07
Nodes (28): full_disk_access_hint(), ha_form_values(), ha_save_values(), ha_test_url(), http_get(), hub_test_url(), login_item_enabled(), normalize_url() (+20 more)

### Community 65 - "test_ble.py"
Cohesion: 0.08
Nodes (20): pair_message(), handshake(), host_answer(), knob_ok(), load_key(), mac(), read_line(), loop() (+12 more)
=======
### Community 61 - "idle_refresh"
Cohesion: 0.10
Nodes (15): duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _rate(), Stats (+7 more)

### Community 63 - "settings_logic.py"
Cohesion: 0.09
Nodes (22): ha_form_values(), ha_save_values(), ha_test_url(), http_get(), hub_test_url(), normalize_url(), read_user_config(), _summary() (+14 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 66 - "menubar.py"
Cohesion: 0.17
Nodes (11): ax_line(), build_model(), enabled(), ha_line(), link_line(), fake(), test_enabled(), test_ha_lines() (+3 more)

<<<<<<< HEAD
=======
### Community 67 - "make"
Cohesion: 0.10
Nodes (21): full_disk_access_hint(), make(), bg(), run(), buildGeneral(), buildWifi(), field(), haTest_() (+13 more)

>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
### Community 69 - "time"
Cohesion: 0.21
Nodes (11): _append(), format_live(), format_report(), load(), mark(), report(), sample(), _slope_mv_per_h() (+3 more)

### Community 70 - "battery_log.py"
Cohesion: 0.12
Nodes (13): BatteryLog, _cable_time(), _dur(), format_report(), load(), report(), _steps(), write_external() (+5 more)

### Community 71 - "base64.h"
Cohesion: 0.67
Nodes (3): b64v_(), mbedtls_base64_decode(), mbedtls_base64_encode()

### Community 72 - "test_ha.py"
<<<<<<< HEAD
Cohesion: 0.12
Nodes (16): parse_printer(), service_for(), _state_num(), states_template(), make(), test_poll_toggle_and_climate_debounce(), go(), test_polling_only_while_visible() (+8 more)

### Community 74 - "test_wifi_nets.py"
Cohesion: 0.15
Nodes (13): done(), bars_text(), cached_note(), saved_rows(), scan_rows(), signal_bars(), _daemon(), test_bars_thresholds() (+5 more)

### Community 75 - "AppDelegate"
Cohesion: 0.09
Nodes (11): AppDelegate, SettingsPane, aiLimits, general, homeAssistant, .icon, .id, .title (+3 more)

### Community 76 - "link_mgr.c"
Cohesion: 0.13
Nodes (24): first(), go(), link_mgr_can(), link_mgr_cmd(), link_mgr_poke(), link_mgr_prefer(), link_mgr_radio(), link_mgr_radio_name() (+16 more)
=======
Cohesion: 0.15
Nodes (13): parse_printer(), service_for(), make(), test_poll_toggle_and_climate_debounce(), go(), test_polling_only_while_visible(), go(), test_printer_actions_press_the_button() (+5 more)

### Community 74 - "test_wifi_nets.py"
Cohesion: 0.14
Nodes (12): bars_text(), cached_note(), saved_rows(), scan_rows(), signal_bars(), _daemon(), test_bars_thresholds(), test_cached_note() (+4 more)

### Community 75 - "AppDelegate"
Cohesion: 0.09
Nodes (9): AppDelegate, SettingsPane, aiLimits, general, homeAssistant, .icon, .id, .title (+1 more)

### Community 77 - "DbusNotificationReader"
Cohesion: 0.17
Nodes (4): DbusNotificationReader, match_app(), parse_notify(), test_notify_parse()
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 78 - "Daemon"
Cohesion: 0.12
Nodes (8): Darwin, Daemon, .configURL, .logURL, .plistURL, .socketPath, SimpleError, .errorDescription

### Community 79 - "Issue #6 — Game Modu · tasarım özeti"
Cohesion: 0.25
Nodes (7): Issue #6 — Game Modu · tasarım özeti, Kullanıcı geri bildirimi (Tur 2 sonrası), Puanlar (akış puanı · görev ortalaması, 1–5), Uygulama notları, Uygulamada yapılacak cila (Tur 2 bulgularından), Yönler, Öneri: v1 Üst kat

<<<<<<< HEAD
### Community 80 - "anim_run"
Cohesion: 0.09
Nodes (28): anim_run(), arc_glide(), art_fade_in(), boot_done(), ctx_render(), ctx_value(), idle_dim_level(), idle_is_media() (+20 more)
=======
### Community 80 - "ui.c"
Cohesion: 0.05
Nodes (56): display_backlight_on(), display_panel_sleep(), touch_lowpower(), anim_run(), arc_glide(), art_fade_in(), art_xfade_done(), aud_close() (+48 more)
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 81 - "Msg"
Cohesion: 0.17
Nodes (12): Msg, SavedNet, .id, ScanAP, .bars, .id, WifiModel, .live (+4 more)

### Community 82 - "LoginItem"
<<<<<<< HEAD
Cohesion: 0.25
Nodes (6): LoginItem, .enabled, .statusText, GeneralPane, .agentText, .body

### Community 83 - "app_main"
Cohesion: 0.12
Nodes (11): battery_init(), knob_init(), app_main(), deep_sleep(), report_last_panic(), pwr_init(), store_init(), i2c_bus_init() (+3 more)

### Community 84 - "Porting KnobOS features onto KnobPilot"
Cohesion: 0.14
Nodes (14): 1. KnobPilot architecture (what we build on), 2. Baseline build, 3. Feature gap table, 4. Porting plan, 5. Risks, 6. Companion (Swift) -> Python host: what must move, 7. Open questions for the user, 8. Native menu bar + Settings app (macOS) (+6 more)

### Community 85 - "ui_on_knob"
Cohesion: 0.18
Nodes (16): choice_pos(), snap_send(), toast_show(), toast_show_ms(), ui_battery_empty(), ui_knob_battery(), ui_link_event(), ui_on_knob() (+8 more)

### Community 86 - "Msg"
Cohesion: 0.26
Nodes (6): AILimitsPane, .body, HomeAssistantPane, .body, MsgText, .body

### Community 87 - "StatusModel"
Cohesion: 0.21
=======
Cohesion: 0.12
Nodes (11): AppKit, Foundation, LoginItem, .enabled, .statusText, SystemPane, accessibility, fullDisk (+3 more)

### Community 83 - "gen_style_fonts.py"
Cohesion: 0.23
Nodes (14): cmd_ha(), delete(), get(), _mac(), _read(), set(), _write(), read_old_hub_token() (+6 more)

### Community 84 - "Porting KnobOS features onto KnobPilot"
Cohesion: 0.15
Nodes (12): 2. Baseline build, 3. Feature gap table, 4. Porting plan, 5. Risks, 7. Open questions for the user, 8. Native menu bar + Settings app (macOS), Phase 1: Tally + Jog Dial (about 4-6 days), Phase 2: HA Home + Printer (about 6-9 days) (+4 more)

### Community 85 - "proto.c"
Cohesion: 0.09
Nodes (9): sample_cb(), log_vprintf(), proto_push_line(), proto_send(), send_json(), tcp_write_all(), tx_raw(), usb_rx_task() (+1 more)

### Community 86 - "Settings.swift"
Cohesion: 0.23
Nodes (8): GeneralPane, .agentText, HomeAssistantPane, .body, MsgText, .body, SettingsView, .body

### Community 87 - "StatusModel"
Cohesion: 0.20
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
Nodes (4): StatusModel, .axLine, .haLine, .linkLine

### Community 89 - "on_game"
Cohesion: 0.19
Nodes (19): bright_ramp(), color_dist(), game_badge_render(), game_card_set(), game_chrome(), game_div_color(), game_end(), game_open() (+11 more)

### Community 90 - "pwr.c"
Cohesion: 0.14
Nodes (7): flush_guard_cb(), on_host_msg(), pwr_set(), sampler(), take(), ui_power_info(), heap_caps_get_free_size()

### Community 91 - "test_usage_and_fps.py"
Cohesion: 0.21
Nodes (8): _agy_file_reset(), agy_usage(), _span(), _agy_log(), test_agy_quota_reached_then_reset(), test_agy_without_quota_error_reports_nothing(), test_mangohud_sample_live_and_stale(), test_ring_track_is_not_the_selection_colour()

### Community 92 - "KnobPilot playbook"
Cohesion: 0.25
Nodes (7): arastirma, arayuz, cihaz, genel, hata, KnobPilot playbook, ozellik

### Community 93 - "test_theme.py"
Cohesion: 0.15
Nodes (9): builtin(), current(), macos_dark(), message(), test_every_stock_theme_is_readable(), test_matte_black_meaning_colours_fall_back(), test_message_carries_source(), test_omarchy_dir_matches_stock_table() (+1 more)

### Community 94 - "run_with_daemon"
Cohesion: 0.15
Nodes (9): _launchctl(), run_with_daemon(), glyph(), init(), menuNeedsUpdate_(), openSettings_(), quit_(), restart_() (+1 more)

### Community 95 - "kp_icon.h"
Cohesion: 0.27
Nodes (4): kp_icon_create(), kp_icon_draw(), kp_icon_font(), kp_icon_str()

### Community 96 - "KnobPilot @VERSION@"
Cohesion: 0.33
Nodes (5): Flash the firmware, Install (macOS 14+, Apple Silicon or Intel), KnobPilot @VERSION@, Known limits / untested, What's new

### Community 99 - "manifest.json"
Cohesion: 0.12
Nodes (15): author, barWidget, allowMultiple, category, defaultSection, description, displayName, description (+7 more)

<<<<<<< HEAD
### Community 100 - "notifications.py"
Cohesion: 0.11
Nodes (5): app_of(), macos_bluetooth_ok(), NotificationReader, parse_record(), test_no_bluetooth_without_usage_description()

### Community 101 - "task.h"
Cohesion: 0.21
Nodes (9): ble_link_start(), link_knob_id(), link_paired(), retry_cb(), ulTaskNotifyTake(), vTaskDelay(), xTaskCreatePinnedToCore(), xTaskCreatePinnedToCoreWithCaps() (+1 more)
=======
### Community 101 - "ui_init"
Cohesion: 0.22
Nodes (8): build_chrome(), build_idle(), build_toast(), sleep_gesture_init(), style_applied_strip(), style_restarted(), ui_init(), esp_reset_reason()
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

### Community 102 - "Issue #29 — Uykudan kalkma · tasarım özeti"
Cohesion: 0.33
Nodes (5): Hızlandırma (tasarımdan bağımsız, her yönde aynı), Issue #29 — Uykudan kalkma · tasarım özeti, Notlar, Puanlar (tek tur, kör inceleyici: claude), Uygulamada yapılacak cila (inceleme bulguları; ekranlara henüz işlenmedi)

### Community 103 - "os"
Cohesion: 0.06
Nodes (15): check(), duration(), _newest_live(), _read_header_and_tail(), sample(), short_name(), Tracker, _rate() (+7 more)

### Community 111 - "parse_pactl_sinks"
Cohesion: 0.40
Nodes (3): parse_pactl_sinks(), sink_label(), test_pactl_sinks()

### Community 112 - "Client"
Cohesion: 0.31
Nodes (3): Client, HAError, test_offline_marks_rows_unavailable_and_unconfigured_is_empty()

### Community 114 - "ble_link.c"
Cohesion: 0.15
Nodes (11): adv_start(), auth_timeout(), ble_link_kick(), ble_link_linked(), ble_link_send(), ble_link_state(), chr_access(), gap_event() (+3 more)

<<<<<<< HEAD
### Community 115 - "haptic.c"
Cohesion: 0.23
Nodes (9): display_panel_sleep(), haptic_effect(), haptic_init(), haptic_play(), haptic_task(), play_seq(), rd(), wr() (+1 more)

### Community 116 - "ha.py"
Cohesion: 0.20
Nodes (11): build_item(), climate_target(), clip(), _fmt_t(), _hm(), _num(), printer_message(), state_label() (+3 more)

### Community 117 - "._sessions_loop"
Cohesion: 0.17
Nodes (4): claude_meta(), context_window(), read_status(), _scan_transcript()

### Community 118 - "store.c"
Cohesion: 0.15
Nodes (6): hex(), nib(), store_open(), store_save(), store_seal(), sd_save()

### Community 119 - "asyncio"
Cohesion: 0.31
Nodes (4): _daemon(), _Device, test_pages_cmd_needs_a_knob(), test_pages_cmd_sends_off_and_returns_list()

### Community 120 - "claude_add_event"
Cohesion: 0.32
Nodes (8): ask_remove(), claude_add_event(), ov_answer(), ov_btn_cb(), ov_render_choice(), ov_show_current(), ov_tick_cb(), st_ask_hint_hook()

### Community 122 - "Settings.swift"
Cohesion: 0.17
Nodes (7): AppKit, Foundation, SystemPane, accessibility, fullDisk, ServiceManagement, SwiftUI

### Community 123 - "test_link_order.py"
Cohesion: 0.24
Nodes (11): linktest(), radios(), run(), test_auto_wifi_first_then_alternates(), test_ble_order_starts_on_bluetooth(), test_host_order_applies_when_not_linked(), test_linked_radio_stays(), test_only_what_is_possible() (+3 more)

### Community 131 - "clean_entities"
Cohesion: 0.25
Nodes (5): build_items(), clean_entities(), kind_of(), test_clean_entities_validates_caps_and_infers_kind(), test_items_colours_values_and_unavailable()

### Community 135 - "wifi_link_cmd"
Cohesion: 0.21
Nodes (22): pct_load(), pct_store_task(), device_key(), on_pages(), pages_load(), pages_mask(), palette_load(), style_load() (+14 more)

### Community 143 - "pwr_count"
Cohesion: 0.29
Nodes (4): sample_cb(), pwr_count(), lv_touch_read_cb(), touch_read()

### Community 145 - "contrast"
Cohesion: 0.67
Nodes (3): contrast(), lin(), rel()

## Knowledge Gaps
- **31 isolated node(s):** `PackageDescription`, `accessibility`, `fullDisk`, `ServiceManagement`, `PATH` (+26 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 907 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **49 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.
=======
### Community 116 - "ha.py"
Cohesion: 0.13
Nodes (17): build_item(), build_items(), clean_entities(), climate_target(), clip(), _fmt_t(), _hm(), kind_of() (+9 more)

## Knowledge Gaps
- **31 isolated node(s):** `knobpilot`, `PackageDescription`, `Darwin`, `.socketPath`, `.configURL` (+26 more)
  These have ≤1 connection - possible missing edges or undocumented components. (Counts symbols only; 807 node(s) total have ≤1 connection when file, concept and rationale nodes are included.)
- **24 thin communities (<3 nodes) omitted from report** — run `graphify query` to explore isolated nodes.
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))

## Suggested Questions
_Questions this graph is uniquely positioned to answer:_

<<<<<<< HEAD
- **Why does `BleConn` connect `BleConn` to `test_ble.py`?**
  _High betweenness centrality (0.027) - this node is a cross-community bridge._
- **Are the 2 inferred relationships involving `Daemon` (e.g. with `Device` and `_daemon()`) actually correct?**
  _`Daemon` has 2 INFERRED edges - model-reasoned connections that need verification._
- **What connects `PackageDescription`, `accessibility`, `fullDisk` to the rest of the system?**
  _31 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `make()` connect `make` to `subprocess`, `menubar.py`, `run_with_daemon`, `settings_logic.py`?**
  _High betweenness centrality (0.026) - this node is a cross-community bridge._
- **Are the 4 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `lvgl_port_lock()`) actually correct?**
  _`ui_on_host_msg()` has 4 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.12473118279569892 - nodes in this community are weakly interconnected._
=======
- **Why does `Daemon` connect `Daemon` to `NotificationReader`, `battery_log.py`, `daemon.py`, `cli.py`, `macos.py`, `test_wifi_nets.py`, `DbusNotificationReader`, `sessions.py`, `Device`, `idle_refresh`, `HAPort`?**
  _High betweenness centrality (0.036) - this node is a cross-community bridge._
- **Are the 8 inferred relationships involving `Daemon` (e.g. with `BatteryLog` and `Device`) actually correct?**
  _`Daemon` has 8 INFERRED edges - model-reasoned connections that need verification._
- **What connects `knobpilot`, `PackageDescription`, `Darwin` to the rest of the system?**
  _31 weakly-connected nodes found - possible documentation gaps or missing edges._
- **Should `issue-9/tools/gen.py` be split into smaller, more focused modules?**
  _Cohesion score 0.07587719298245614 - nodes in this community are weakly interconnected._
- **Why does `Host → knob` connect `ui_on_host_msg` to `theme.py`, `KnobPilot wire protocol`?**
  _High betweenness centrality (0.032) - this node is a cross-community bridge._
- **Are the 10 inferred relationships involving `ui_on_host_msg()` (e.g. with `on_host_msg()` and `battery_mv()`) actually correct?**
  _`ui_on_host_msg()` has 10 INFERRED edges - model-reasoned connections that need verification._
- **Should `on_theme` be split into smaller, more focused modules?**
  _Cohesion score 0.1330049261083744 - nodes in this community are weakly interconnected._
>>>>>>> 784156c (wip: ucanpc 23:06 (Hangar aktarım))
