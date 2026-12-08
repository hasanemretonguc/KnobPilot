# KnobPilot × LegacyMultimedia Entegrasyon Araştırması (#5)

> **Amaç:** Waveshare **ESP32-S3-Knob-Touch-LCD-1.8** tabanlı `KnobPilot` cihazının, 2006–2009 Subaru Legacy (LHD) için geliştirilen Raspberry Pi 4 + Hudiy + Waydroid araç multimedya sisteminde (`LegacyMultimedia`) **aracın genel kontrol knobu** (BMW iDrive / Mazda Commander tarzı döner kontrolcü) olarak nasıl kullanılabileceğini donanım, bağlantı, yazılım, UX ve montaj boyutlarıyla incelemek.

---

## 1. Yönetici Özeti

**Kısa sonuç:** `KnobPilot`, `LegacyMultimedia` için yalnızca bir ses düğmesi değil, **gözü yoldan ayırmadan (eyes-free) tüm multimedya, Hudiy/Android Auto menü gezintisi, uygulama değiştirme, gelen çağrı ve araç telemetrisini yöneten ana kontrol ünitesi** olmaya doğrudan uygundur.

Araştırmada ortaya çıkan **5 kritik gerçek**:

1. **Hudiy'de `handleKeyboardEvents: false` ayarlı — USB HID klavye yolu kapalı, Hudiy TCP API açık:** `LegacyMultimedia` canlı yapılandırmasında Hudiy'nin klavye olayları kasıtlı olarak kapatılmıştır (`squeekboard` sanal klavye çakışmasını önlemek için). Ayrıca ESP32-S3'te BOOT tuşu olmadığından TinyUSB açılmamalıdır. Bunun yerine Hudiy'nin yerel TCP API'si (`127.0.0.1:44405`, `Api.proto`) **`MSG_KEY_EVENT (36)`** üzerinden **`KEY_TYPE_SCROLL_LEFT (5)` / `SCROLL_RIGHT (6)` / `ENTER (7)` / `BACK (8)` / `HOME (9)` / `VOICE_COMMAND (21)`** olaylarını doğrudan destekler — yani Hudiy ve Android Auto içinde gerçek bir iDrive döner kontrolcü gibi çalışabilir.
2. **2DIN panel sürücü kanadına (31.4 mm) sığmaz → Orta konsol / küllük konumuna monte edilmeli:** KnobPilot **Ø66 mm × 22 mm** ölçülerindedir (`cad/controls.py` sürücü kanadı yalnız ~31.4 mm). Orta konsolda (vites çevresi / küllük yuvası / kolçak önü) konumlandırılması ergonomik olarak çok daha üstündür; ayrıca henüz baskıya verilmemiş 2DIN sürücü kanadındaki EC11 + 3 tuş tasarımını basitleştirme veya tamamen iptal etme (8 Pi GPIO'su kazanma) seçeneği doğurur.
3. **LiPo batarya araç içinde kesinlikle sökülmeli:** Standart Waveshare modelindeki 800 mAh LiPo, kapalı araçta yazın 65–80 °C sıcaklığa çıkıldığında ciddi şişme/yangın riski taşır; üstelik mevcut firmware'de USB kesilince derin uyku (deep sleep) yoktur. Kart doğrudan Pi'nin ACC-kontrollü 5V USB hattından beslenmelidir.
4. **USB-Serial-JTAG en iyi taşıma katmanıdır — ama iki Espressif cihazı çakışır:** Pi 4 Wi-Fi'ı 5 GHz Android Auto hotspot'u çalıştırdığı için 2.4 GHz ESP32-S3 Wi-Fi kullanamaz; UART2 (`GPIO0/1`) ise `esp32/gauge` tarafından alınmıştır. USB-C üzerinden mevcut `KnobPilot` protokolü (~12 Mbps) albüm kapağı dahil sorunsuz çalışır; ancak `esp32/gauge` (ESP32-C6) ve `KnobPilot` (ESP32-S3) aynı **`303A:1001`** VID:PID'i paylaşır — **`ATTRS{serial}` tabanlı udev kuralı** ve `esp_gauge_feed.py`'de `/dev/ttyAMA2` sabitlemesi zorunludur.
5. **Faz 0 sıfır firmware değişikliğiyle hemen çalışır:** Mevcut `KnobPilot` protokolündeki `state`, `stats` (`fps` alanı = anlık hız), `keys` (8 kısayol), `ask` (gelen telefon araması cevapla/reddet) ve `art` (albüm kapağı) mesajlarıyla yalnız host tarafı köprüsü yazılarak ilk gün çalışan bir araç prototipi çıkarılabilir.

---

## 2. Sistem Mimarisi ve Veri Akışı

`LegacyMultimedia` üzerindeki mevcut servislerle `KnobPilot` arasındaki önerilen mimari:

```mermaid
flowchart LR
    subgraph CAR["Araç & Kokpit Donanımı"]
        KP["KnobPilot\nESP32-S3 · 1.8'' 360x360 IPS\nRotary + Touch + DRV2605 Haptik\n(Orta Konsol / El Altı)"]
        GAUGE["esp32/gauge\nESP32-C6 · 1.43'' AMOLED\n(Göz Hizası · Pasif Gösterge)"]
        SWC["Direksiyon Tuşları (i85)\n+ ACC / REV / ILL"]
    end

    subgraph PI["Raspberry Pi 4 (labwc Wayland · ACC Power-Gated)"]
        USB["USB2 Hub\n/dev/knobpilot\n(udev ATTRS{serial})"]
        UART["UART2 /dev/ttyAMA2\n(GPIO 0/1 · 115200)"]
        BRIDGE["KnobPilot Car Daemon\n(device.py + artwork.py\n+ legacymm backend)"]
        GFEED["esp_gauge_feed.py"]
        HUDIY["Hudiy Headunit\nTCP API 127.0.0.1:44405\n(DISPATCH_ACTION + KEY_EVENT)"]
        WEB["lm_media_web.py\nHTTP 127.0.0.1:8099\n(/car, /state, /nav_info, /cmd)"]
        PW["PipeWire / wpctl\nhudiy_equalizer_sink\n+ lm_vol_osd.py"]
        WM["labwc / wlrctl\nWaydroid · lmmusic · lmvideo · Stremio"]
        SIG["car_signals.py\nobd_monitor.py · gps_bridge.py"]
    end

    KP <-->|"USB-C (303A:1001)\nJSON Satırları + Base64 Kapak"| USB
    USB <--> BRIDGE
    GAUGE <-->|"UART2 JSON / LMCMD"| UART
    UART <--> GFEED
    SWC --> SIG

    BRIDGE <-->|"KEY_EVENT (iDrive)\nDISPATCH_ACTION · EQ · Call"| HUDIY
    BRIDGE <-->|"GET /car /state /nav_info\nPOST /cmd /seek /launch"| WEB
    BRIDGE <-->|"wpctl volume/mute"| PW
    BRIDGE -->|"Pencere odak / minimize"| WM
    GFEED <--> WEB
    GFEED -->|"Arama eylemleri"| HUDIY
    SIG --> WEB
    SIG --> HUDIY
```

### Mevcut `esp32/gauge` (ESP32-C6) ile Rol Ayrımı

`LegacyMultimedia` deposunda halihazırda **Waveshare ESP32-C6-Touch-AMOLED-1.43** (`esp32/gauge`) için gelişmiş bir yuvarlak gösterge yazılımı vardır. İki cihaz birbiriyle çakışmaz, aksine kokpitte birbirini tamamlar:

| Özellik | `esp32/gauge` (ESP32-C6, 1.43" AMOLED) | `KnobPilot` (ESP32-S3, 1.8" IPS + Knob) |
|---|---|---|
| **Kokpit konumu** | Göz hizası (gösterge üstü / A sütunu) | El altı (orta konsol / küllük / vites yanı) |
| **Ana rol** | **Bak-geç (glanceable) pasif telemetri** | **Bakmadan-yönet (eyes-free) aktif kontrol** |
| **Giriş donanımı** | Yalnız dokunmatik ekran | Mekanik döner halka + dokunmatik + DRV2605 LRA haptik |
| **İşlem gücü / RAM** | Tek çekirdek 160 MHz, PSRAM yok (~10–12 fps) | Çift çekirdek 240 MHz, 8 MB PSRAM (~60 fps, albüm kapağı) |
| **Bağlantı** | Pi UART2 (`/dev/ttyAMA2`, 115200 bps) | Pi USB-Serial-JTAG (`/dev/knobpilot`, 12 Mbps) |
| **Öne çıkan işlev** | Hız, RPM, su sıcaklığı, DTC, G-kuvveti, nav okları | Ses, medya + kapak, Hudiy/AA iDrive gezinti, uygulama seçici, çağrı, EQ |

> **Tek cihaz konsolidasyonu mümkün mü?** İstenirse iki yuvarlak ekran yerine yalnızca `KnobPilot` da kullanılabilir (OBD/DTC/navigasyon sayfaları eklenerek). Ancak göz hizasındaki pasif gösterge + el altındaki döner kontrolcü ikilisi sürüş ergonomisi açısından belirgin biçimde daha güvenlidir.

---

## 3. Donanım Analizi, Fiziksel Kısıtlar ve Araç İçi Güvenlik

### 3.1 KnobPilot Donanım Yetenekleri ve Kısıtları

Kaynak: `firmware/main/board.h`, `knob.c`, `touch.c`, `haptic.c`, `display.c`, `battery.c`, `sdkconfig.defaults`.

- **Boyutlar:** **Ø66.0 mm çap × 22.0 mm yükseklik** (Waveshare ESP32-S3-Knob-Touch-LCD-1.8).
- **MCU & Bellek:** ESP32-S3R8 (240 MHz dual-core), 16 MB Flash, 8 MB Octal PSRAM (~7 MB boş PSRAM alanı — çift çerçeve ekran tamponu + çift albüm kapağı tamponu toplam ~1.04 MB kullanır).
- **Ekran:** 1.8" yuvarlak 360×360 IPS LCD (ST77916, 80 MHz QSPI, 60 fps). Arka ışık `GPIO47` üzerinde 20 kHz 10-bit kuadratik LEDC PWM ile kesintisiz parlaklık ayarı destekler (`{"t":"brightness","v":0..100}`).
- **Türkçe Karakterler:** `kp_font_{14,16,20,28}` tam Latin Extended-A (`ğ Ğ ş Ş ı İ ö Ö ü Ü ç Ç`) içerir. **Not:** Büyük saat/hız/ses yazısı için kullanılan yerleşik `lv_font_montserrat_48` yalnız ASCII + sembol içerir (sayısal hız/ses için sorun değil, Türkçe metin yazılmamalı).
- **Döner Mekanizma:** Kuadratür enkoder değil, **iki yönlü mekanik anahtar** (`GPIO8` = CW darbe, `GPIO7` = CCW darbe, 3 ms örnekleme, ≥6 ms debounce, 8 ms hızlı çevirme birleştirme). **Fiziksel basma tuşu (push switch) YOKTUR** — dokunmatik ekran (CST816) onay/seçim görevi görür.
- **Dokunmatik (CST816, I2C `0x15`):** Auto-sleep devre dışı (`0xFE = 0x01`) olduğu için ilk dokunuşu yutmaz. Şu an tek dokunuş, çift dokunuş (uyku) ve kaydırma (swipe) kullanılıyor. **Uzun basma (`LV_EVENT_LONG_PRESSED`)** henüz `ui.c`'de tanımlı değil ama CST816 sürekli basılı durumu raporladığı için sürücü değişikliği olmadan eklenebilir.
- **Haptik (DRV2605 + LRA, I2C `0x5A`):** 123 efektlik ROM kütüphanesi + kuyruklu FreeRTOS görevi (`haptic.c`). Araçta gözü yoldan ayırmadan kullanım için dev avantaj:
  - Her enkoder adımında keskin tık (`HAPTIC_TICK`, efekt `24`)
  - Ses %0 / %100 sınırında veya buton onayında tok tık (`HAPTIC_CLICK`, efekt `1`)
  - Gelen çağrı / hararet ≥105 °C / düşük akü uyarısında çift darbe (`HAPTIC_ALERT`, `[52, pause 150ms, 52]`)
  - Farklı modlara (Medya ↔ iDrive ↔ Uygulamalar) geçişte ayırt edici dokunsal imza (`HAPTIC_NOTIFY`, efekt `10`)

### 3.2 Kritik Araç İçi Donanım Riskleri ve Önlemleri

| Risk | Neden Önemli | Zorunlu Önlem |
|---|---|---|
| **1. Dahili 800 mAh LiPo Batarya + Yaz Sıcağı** | Güneş altında park halindeki araç içi **65–80 °C**'ye ulaşır; LiPo şişme/yangın riski taşır. Ayrıca mevcut firmware'de USB kesilince deep-sleep yoktur — kontak kapanınca CPU (240 MHz), PSRAM, ST77916 ve CST816 pili bitirene kadar çalışır. | **PH1.25 LiPo soketini sök** (veya `-EN` bataryasız sürüm kullan). Kartı yalnızca Pi'nin **ACC-kontrollü 5V USB** hattından besle → kontak kapanınca (Pi 30 sn sonra kapanıp buck kesilince) 0 mA çekim, sıfır pil riski. |
| **2. USB-C Yönlü Analog Anahtar** | Fişin bir yönü ESP32-S3 (`303A:1001`), ters yönü yardımcı ESP32/CH340 (`1A86:7523`). | Montajda doğru yönü test edip **90° açılı USB-C kabloyu** yuva içinde mekanik olarak sabitle (ters takmayı imkânsız yap). |
| **3. BOOT Tuşu Yok / TinyUSB Yasağı** | S3 tarafında fiziksel BOOT butonu yoktur; kurtarma ve flash yalnız native USB-Serial-JTAG üzerinden yapılır. | Firmware'de **asla TinyUSB / USB HID açma**. Ayrıca `device.py`'deki `DTR=True, RTS=True` bağlantısı ve `DOWNLOAD(` kurtarma mantığı korunmalı. |
| **4. Yüksek Kabin Sıcaklığı (Termal Koruma)** | `esp32/gauge`'teki QMI8658 IMU sıcaklık koruması (45/55/65 °C) KnobPilot'ta henüz yok. | ESP32-S3 **dahili sıcaklık sensörü** (`driver/temperature_sensor.h`) ile aynı 3 kademeli termal parlaklık kısma (örn. 55 °C → %50, 65 °C → %15, 75 °C → arka ışık 0) firmware'e eklenmeli. |
| **5. Güneş Altında IPS Okunabilirlik & Gece Parlama** | 360×360 IPS ekran gece %80 parlaklıkta göz alır; gündüz koyu tema soluk kalabilir. | LegacyMultimedia `ILL` (park lambası) ve `sun_mode.py` durumuna göre `{"t":"brightness","v":...}` otomatik ayarlanmalı (gündüz %85–100, gece %15–25). |
| **6. 3D Baskı Yuva Malzemesi** | Standart PLA 55 °C'de, bazı PETG'ler 75–80 °C'de araç içinde yumuşar/eğilir. | Orta konsol montaj adaptörü **ASA** veya **ABS** (en azından yüksek sıcaklık PETG/PC-blend) ile basılmalı. |
| **7. Fiziksel Basma Butonu Yokluğu** | Sürüşte küçük dokunmatik butonlara basmak zordur; eldiven/nemli parmak kapasitif dokunmayı zayıflatabilir. | Her sayfada **tüm orta alan (≥Ø180 px)** tek büyük dokunma hedefi olmalı; dokunma anında güçlü `HAPTIC_CLICK` verilmeli; "Geri / Home" için küçük ikon yerine **uzun basma** veya **geniş kenar kaydırma** kullanılmalı. |

### 3.3 Fiziksel Montaj Konumları

2006–2009 Subaru Legacy (LHD) iç mekânı ve `LegacyMultimedia/cad/` ölçüleri ışığında montaj seçenekleri:

1. **Seçenek A — Küllük / Çakmaklık Yuvası veya Vites Çevresi (Önerilen — OEM+ iDrive Konumu):**
   - LHD Legacy'de vitesin hemen önündeki küllük bölmesi veya el freni/bardaklık çevresi, Ø66 mm × 22 mm gövde için doğal genişliğe sahiptir.
   - Sürücü kolunu kolçakta tutarken gözünü yoldan ayırmadan düğmeye ulaşır.
   - 90° açılı USB-C kablosu orta konsol trimi altından 2DIN boşluğundaki Pi 4 USB hub'ına tamamen gizli yürütülebilir (~1.0–1.2 m kablo, kaliteli 22AWG güç damarlı).
   - **Tasarım notu:** `board.h`'deki `DISPLAY_ROTATE_180` ayarı (veya yeni 0/90/180/270 rotasyon seçeneği) kablo çıkış yönünün ön tarafa/konsol içine bakmasını sağlar.
2. **Seçenek B — Orta Kolçak Önü / Bardaklık Adaptörü:**
   - Bardaklık çapı (~70–75 mm) Ø66 mm knob için çıkarılabilir (delme/kesme gerektirmeyen) bir adaptörle prototip ve deneme sürüşü için en hızlı çözümdür.
3. **Seçenek C — 2DIN Panel Sürücü Kanadı (`cad/controls.py`) — UYGUN DEĞİL:**
   - Mevcut 2DIN panelde sürücü kanadı genişliği yalnız **~31.4 mm** (`x=95..126.4`), yolcu kanadı **~22 mm**. Ø66 mm gövde buraya fiziksel olarak sığmaz.

---

## 4. Bağlantı ve Pi 4 Kaynak Bütçesi Analizi

### 4.1 Taşıma Katmanları Karşılaştırması

| Yöntem | Hız / Gecikme | Güç | Pi 4 Uyumluluğu | Karar |
|---|---|---|---|---|
| **USB-Serial-JTAG (Kablolu USB-C → USB2 Hub)** | 12 Mbps (<5 ms gecikme; 360×360 albüm kapağı ~1.1 sn) | Tek kablodan 5V (ACC kontrollü) | Pi 4 USB2 4-portlu beslemeli hub'a takılır. Normal trafik <5 KB/sn; kapak akışı ~250 KB/sn (CVBS kamera ile çakışma yaratmaz) | **ÖNERİLEN** |
| **Pi 4 Donanım UART (`UART4` GPIO 8/9)** | 115200 bps (albüm kapağı ~25 sn — kullanılamaz) | Ayrı 5V kablo gerekir | `GPIO0/1` (UART2) `esp32/gauge`, `GPIO14/15` (UART0) GPS tarafından dolu. Knob kartında dışa açık UART soketi yok (lehim gerekir) | Uygun değil |
| **BLE 5.0** | Düşük bant genişliği (~20–50 KB/sn), ek gecikme | Yine 5V kablo şart (LiPo güvensiz) | Pi 4 BCM43455 BT zaten HFP + A2DP + ELM327 ile yoğun; ek firmware BT stack gerekir | Gerek yok |
| **Wi-Fi (TCP/WebSocket)** | Yüksek | Yine 5V kablo şart | **UYUMSUZ:** Pi 4 Wi-Fi 5 GHz (ch 36) Hudiy Android Auto hotspot'u çalıştırıyor; ESP32-S3 yalnız 2.4 GHz destekler | **Elendi** |

### 4.2 Kritik Çakışma: İki Espressif `303A:1001` Cihazı

Hem `KnobPilot` (ESP32-S3) hem `esp32/gauge` (ESP32-C6) native USB-Serial-JTAG kullandığından Linux'ta **birebir aynı `VID=303a, PID=1001`** ile görünür.

- Mevcut `esp_gauge_feed.py:388`: `glob("/dev/serial/by-id/*Espressif*")` ilk bulduğu Espressif USB portunu açar, yoksa `/dev/ttyAMA2`'ye düşer.
- Mevcut `KnobPilot/host/knobpilot/device.py:34`: İlk bulduğu `303A:1001` portunu açar.

**Zorunlu önlemler:**
1. **udev seri numarası ayrımı** (`/etc/udev/rules.d/70-knobpilot.rules`):
   ```udev
   # Pi 4 kiosk / systemd --user ortamında uaccess yerine dialout grubu daha güvenilir
   SUBSYSTEM=="tty", ATTRS{idVendor}=="303a", ATTRS{idProduct}=="1001", ATTRS{serial}=="<KNOBPILOT_S3_SERIAL>", GROUP="dialout", MODE="0660", ENV{ID_MM_DEVICE_IGNORE}="1", SYMLINK+="knobpilot"
   ```
   *(Seri numarası Pi'de `udevadm info -a /dev/ttyACM0 | grep 'ATTRS{serial}'` ile okunur.)*
2. **`esp_gauge_feed.py` port sabitleme:** Canlı Pi'deki `esp-gauge-feed.service` içine `Environment=LM_ESP_PORT=/dev/ttyAMA2` eklenmeli; böylece USB-C ile bağlı KnobPilot'u asla yanlışlıkla gösterge sanıp açmaz.
3. **`KnobPilot/host/knobpilot/device.py` iyileştirmesi:** `config.json`'dan `"port": "/dev/knobpilot"` (veya `"serial": "..."`) parametresini okuyabilmeli; belirtilmediğinde mevcut otomatik `303A:1001` taramasına düşmeli.

---

## 5. LegacyMultimedia Yazılım Kontrol Yüzeyleri

`LegacyMultimedia` sisteminde `KnobPilot`'un kontrol etmesi gereken **4 yerel arayüz** vardır:

### 5.1 Hudiy TCP API (`127.0.0.1:44405` — Ana Kontrol Yolu)

`wiboma/hudiy` (`api/Api.proto`) ve `LegacyMultimedia/pi-config-backup-20260825/hudiy_api.py` incelendiğinde, Hudiy'nin bir döner kontrolcü için **doğrudan native API desteği** sunduğu doğrulanmıştır:

#### A. `MSG_KEY_EVENT (36)` — Gerçek iDrive / Android Auto Döner Gezinti
`Api.proto` içindeki `KeyEvent.KeyType` sabitleri (`EVENT_TYPE_PRESS = 1`, `EVENT_TYPE_RELEASE = 2`):

| KeyType | Değer | KnobPilot Etkileşimi | Etkisi (Hudiy & Android Auto) |
|---|---:|---|---|
| `KEY_TYPE_SCROLL_LEFT` | `5` | Çevir CCW (`d < 0`) | Döner düğme sola kaydırma (Hudiy + AA odak geri) |
| `KEY_TYPE_SCROLL_RIGHT` | `6` | Çevir CW (`d > 0`) | Döner düğme sağa kaydırma (Hudiy + AA odak ileri) |
| `KEY_TYPE_ENTER` | `7` | Merkeze dokun (Tap) | Seçili öğeyi aç / onayla |
| `KEY_TYPE_BACK` | `8` | Uzun bas / Geri butonu | Bir ekran geri git |
| `KEY_TYPE_HOME` | `9` | Home kısayolu / Çift uzun bas | Hudiy / AA ana ekran |
| `KEY_TYPE_UP / DOWN / LEFT / RIGHT` | `1 / 2 / 3 / 4` | Ekranda 4 yön kaydırma (Swipe) | Liste / harita / yönlü odak geçişi |
| `KEY_TYPE_VOICE_COMMAND` | `21` | Sesli komut butonu / Uzun bas | Android Auto Google Assistant / sesli komut |
| `KEY_TYPE_ANSWER_CALL` / `HANGUP_CALL` | `10 / 12` | Arama katmanı onayla/reddet | Gelen aramayı cevapla / sonlandır |
| `KEY_TYPE_TOGGLE_PLAY` / `PREV` / `NEXT` | `14 / 17 / 18` | Medya kontrolleri | Oynat-duraklat / önceki / sonraki parça |
| `KEY_TYPE_PHONE_MENU` / `MEDIA_MENU` / `NAVIGATION_MENU` | `11 / 19 / 20` | Hızlı menü kısayolları | Doğrudan Telefon / Medya / Navigasyon ekranı |
| `KEY_TYPE_TOGGLE_INPUT_FOCUS` | `23` | İkincil buton | Giriş odağını değiştir |

> **Pi'de doğrulanacak kritik nokta:** `main_configuration.json`'da `handleKeyboardEvents: false` ayarlıdır. `car_signals.py` halihazırda `MSG_KEY_EVENT (36)` ile medya tuşlarını göndermektedir; ancak `SCROLL_LEFT/RIGHT/ENTER/BACK/VOICE_COMMAND` olaylarının hem Hudiy native UI içinde hem de Android Auto projeksiyonu aktifken bu ayar altında beklendiği gibi çalıştığı Pi'de canlı doğrulanmalıdır.

#### B. `MSG_DISPATCH_ACTION (43)` — Tüm Hudiy ve Özel Köprü Eylemleri
`tests/data/hudiy_known_actions.txt` ve `hudiy_kbd_bridge.py` özel eylemleri:
- **Ses:** `output_volume_up`, `output_volume_down`, `toggle_output_muted`, `toggle_input_muted`
- **Çağrı:** `answer_call`, `end_call`, `active_call`, `dialpad`
- **Panolar & Uygulamalar:** `hudiy_dashboard`, `obd_dashboard`, `car_dashboard`, `app_map`, `app_lmmusic`, `app_lmvideo`, `app_stremio`, `app_android_youtube`, `app_android_spotify`, `app_android_maps`, `app_android_close`, `resume_android_auto_projection`, `fm_radio_player`, `a2dp_music_player`
- **Kamera & Sistem:** `show_reverse_camera`, `hide_reverse_camera`, `equalizer_settings`, `app_toggle_keyboard`, `go_home`, `go_back`

#### C. Diğer Yararlı Hudiy API Mesajları
- `SET_DARK_MODE (37)` + `SET_ANDROID_AUTO_DAY_NIGHT_MODE (50)` → Gece/gündüz tek dokunuşla geçiş.
- `SET_EQUALIZER_PRESET (44)` + `SET_BASS_TREBLE_BOOST (53)` → Knob çevirerek anlık bas/tiz veya EQ profili ayarı *(Not: `TASKS.md`'ye göre canlı Pi'deki Hudiy API minor sürümü `3` raporlanmış olabilir — bu mesajların canlı Pi'de desteklendiği doğrulanmalı; desteklenmiyorsa PipeWire `hudiy_equalizer_sink` LADSPA parametreleri alternatif yoldur).*
- `MEDIA_STATUS (6)` / `MEDIA_METADATA (7)` → Hudiy içindeki Bluetooth A2DP / FM Radyo / USB medya başlık ve kapak resimlerini de KnobPilot'a yansıtmak için (şu an `lm_media_web` yalnız `lmmusic` + Waydroid'i kapsıyor).

### 5.2 `lm_media_web.py` (`127.0.0.1:8099` — Birleşik Veri & Medya IPC)

`esp_gauge_feed.py`'nin kullandığı aynı yerel HTTP sunucusu KnobPilot'u da besleyebilir:
- **Okuma (Host → Knob):**
  - `GET /state` → Aktif parça, sanatçı, oynatma durumu, kaynak, süre/konum (`lmmusic` + Android `media_session`).
  - `GET /car` → OBD (`rpm`, `speed_kph`, `coolant_c`, `battery_v`, `intake_c`, `throttle_pct`, `dtc`), araç sinyalleri (`acc`, `reverse`, `ill`), GPS (`speed_kph`, `heading`), BT telefon (`phone`) ve aktif çağrı (`call`).
  - `GET /nav_info` → Aktif navigasyon adımı (mesafe, cadde, varış süresi).
- **Yazma (Knob → Sistem):**
  - `POST /cmd/<play|pause|next|prev|toggle>`
  - `POST /seek/<saniye>` → Knob'u çevirerek parçada hassas ileri/geri sarma!
  - `POST /launch/<music|spotify|youtube|stremio|maps>`
  - `POST /open` → Aktif medya uygulamasını öne getir.
- **Not:** `lm_media_web.py` güvenlik filtresi `Host: 127.0.0.1:8099` dışını reddeder; Pi üzerinde yerel çalışan KnobPilot köprüsü bu kurala doğal olarak uyar.

### 5.3 PipeWire / WirePlumber (`wpctl`) ve Ses OSD Uyumu

- `KnobPilot/host/knobpilot/linux.py` zaten `wpctl set-volume @DEFAULT_AUDIO_SINK@` ve `wpctl set-mute` kullanır.
- `LegacyMultimedia` üzerindeki `lm_vol_osd.py`, `pactl subscribe` + `wpctl get-volume @DEFAULT_AUDIO_SINK@` dinlediği için, KnobPilot'tan `wpctl` ile ses değiştirildiğinde Waydroid / YouTube / `lmmusic` açıkken bile **7" ana ekranda ses çubuğu otomatik görünür**.
- **Dikkat:** `linux.py` içindeki `omarchy-osd` çağrısı Pi'de kaldırılmalı/profile bağlanmalı. Ayrıca Hudiy içi ses çubuğunun `wpctl` değişikliklerini anlık izleyip izlemediği Pi'de doğrulanmalı (izlemiyorsa `DISPATCH_ACTION output_volume_up/down` veya `wpctl` + Hudiy senkronu seçilir).

### 5.4 Wayland Pencere Yönetimi (`wlrctl`) ve Uygulamaya Göre Döner Gezinti (Mazda Commander)

`LegacyMultimedia` fake-fullscreen yapısında (`labwc`, dış uygulamalar `1024×510 @ 0,0`, Hudiy alt çubuğu `y >= 510` hep görünür) `hudiy_kbd_bridge.py` açık pencereler arasında `wlrctl toplevel focus/minimize` ile ~82 ms'de geçiş yapar. KnobPilot'taki bir "Uygulamalar" veya "Pencere Geçişi" eylemi doğrudan bu akışı tetikleyebilir (ör. `hudiy_kbd_bridge` özel eylemleri üzerinden `DISPATCH_ACTION` çağırarak — `wlrctl` mantığını iki yerde kopyalamadan!).

**Aktif pencereye göre döner gezinti (Commander) yönlendirmesi:**
Pi tarafındaki köprü `wlrctl` ile hangi pencerenin önde olduğunu bilerek KnobPilot'tan gelen `Gezinti (iDrive / Commander)` olaylarını bağlama uygun hedefe yönlendirebilir:

| Açık Olan Ekran | Döner Gezinti Desteği | Yönlendirme Mekanizması |
|---|---|---|
| **Hudiy Ana Arayüzü** | **Tam destek** | Hudiy TCP API `MSG_KEY_EVENT (36)` → `SCROLL_LEFT/RIGHT (5/6)`, `ENTER (7)`, `BACK (8)`, `HOME (9)`, `UP/DOWN/LEFT/RIGHT (1..4)`, `VOICE_COMMAND (21)` |
| **Android Auto** | **Tam destek (native rotary)** | Hudiy aynı `MSG_KEY_EVENT (36)` olaylarını Android Auto'nun yerleşik döner düğme protokolüne iletir |
| **`lmmusic` / `lmvideo` (QML)** | **Tam destek (özel IPC)** | Mevcut `/run/user/<uid>/legacymm-cmd` IPC'sine `nav_next` / `nav_prev` / `nav_enter` / `nav_back` komutları eklenerek QML odak zinciri doğrudan sürülür |
| **Waydroid (YouTube, Spotify, Netflix…)** | **Kısmi–İyi destek** | Köprü `waydroid shell input keyevent DPAD_UP/DOWN/LEFT/RIGHT/CENTER/BACK` ile Android odak gezintisi sağlar (medya listelerinde/YouTube'da iyi çalışır; harita gibi tamamen dokunmatik odaklı uygulamalarda sınırlıdır) |

**Mazda Commander Çift-Düğme Ergonomisi (Gezinti + Ses):**
- **Tek KnobPilot ile:** Varsayılan sayfalar arasında hızlı geçiş (ör. **çift dokunuşla `Gezinti ↔ Medya/Ses` anlık geçişi**) + ayrı `Ses / EQ` sayfası (Hudiy API 1.6 varsa `SET_EQUALIZER_PRESET (44)` / `SET_BASS_TREBLE_BOOST (53)`, API 1.3 kalıyorsa doğrudan PipeWire 15 bantlı `hudiy_equalizer_sink` LADSPA parametreleri).
- **Birebir Mazda İkilisi:** Direksiyon tuşları (`i85` SWC) veya 2DIN paneldeki küçük EC11 her an anlık **ses +/- ve mute** görevini üstlenirken, orta konsoldaki KnobPilot sürekli **Commander gezinti + kısayollar + EQ + çağrı** kontrolcüsü olarak kalır.

---

## 6. "Genel Kontrol Knobu" UX ve Sayfa Tasarımı

360×360 yuvarlak ekranda masaüstü sayfaları (`Inbox`, `Claude`, `BT`, `RunCat`) araçta gereksizdir. Bunun yerine **sürüş güvenliği odaklı (büyük hedef, yüksek kontrast, net haptik geri bildirim)** bir **Araç Profili (`car`)** önerilir:

### 6.1 Ana Sayfa Akışı (Yatay Kaydırma)

| # | Sayfa | Çevirme (CW / CCW) | Merkeze Dokunma (Tap) | Uzun Basma / Kaydırma | Ekranda Görünen |
|---|---|---|---|---|---|
| **1** | **`Medya` (Varsayılan)** | Sistem sesi `±2%` (sınırda güçlü tık) | **Oynat / Duraklat** (veya Sessize Al — ayarlanabilir) | Sola/Sağa kaydır: Önceki/Sonraki parça · Uzun bas: **Seek (sarma) modu** veya **Sesli Asistan** · Yukarı kaydır: Kaynak seçici (`Müzik`, `Spotify`, `YouTube`, `FM`, `A2DP`, `AA`) | 360×360 karartılmış albüm kapağı, dış ses halkası, saat, parça/sanatçı, büyük medya butonları |
| **2** | **`iDrive` (Gezinti)** | Hudiy `KEY_TYPE_SCROLL_RIGHT` / `SCROLL_LEFT` | `KEY_TYPE_ENTER` (Seç) | Uzun bas: `KEY_TYPE_BACK` · 4 yön kaydırma: `UP/DOWN/LEFT/RIGHT` · Alt butonlar: **Geri**, **Ana Ekran**, **Sesli Komut** | Aktif hedef göstergesi (`Hudiy` / `Android Auto`), merkez büyük onay halkası, yön ipuçları |
| **3** | **`Kısayollar` (8'li Halka)** | 8 yuvarlak ikon arasında odak gezdir (her adımda `HAPTIC_TICK`) | Seçili kısayolu çalıştır (`HAPTIC_CLICK`) | Uzun bas: `hudiy_dashboard` (Ana Ekran) | 8'li halka: **1. Ana Ekran · 2. Harita · 3. Müzik · 4. Video/YT · 5. Android Auto · 6. OBD/Araç · 7. Kamera · 8. Gece Modu** |
| **4** | **`Araç / OBD`** | Knob ekran parlaklığı `±5%` (veya alt metrik değiştir) | `obd_dashboard` / `car_dashboard` ana ekranda aç | Yukarı/Aşağı: OBD ↔ Yolculuk özeti | 3 eşmerkezli halka (**RPM**, **Su °C**, **Akü V**), merkez büyük **Anlık Hız (km/sa)**, alt özet (`14.1V · 89°C · 18 km`) |
| **5** | **`Ses / EQ`** *(Faz 3)* | Seçili bant/preset ayarı (`Bas`, `Tiz`, `EQ Preset`) | Bantlar arası geçiş (`Bas → Tiz → Preset → Balans`) | Uzun bas: Varsayılan (Flat) | Büyük dairesel kazanım halkası (`-6 dB .. +6 dB`) + aktif EQ profili |

### 6.2 Öncelikli Tam Ekran Katmanlar (Context Overlays)

Mevcut `ui.c` içindeki `s_ov` (onay katmanı) altyapısı araç olaylarına uyarlandığında gözü 7" ekrana çevirmeden kritik durumlar yönetilir:

1. **Gelen / Aktif Telefon Araması (`call.state = 1, 2, 3`):**
   - Otomatik öne gelir + `HAPTIC_ALERT` titreşimi.
   - Çevirerek **`CEVAPLA`** / **`REDDET`** / **`SESSİZ`** seç, dokunarak onayla (`answer_call`, `end_call`, `toggle_input_muted`).
   - *Not:* `LegacyMultimedia/TASKS.md`'de *"encoder/direksiyon tuşuyla arama cevaplama (donanım)"* halen açık iştir — bu katman o ihtiyacı doğrudan çözer.
2. **Kritik OBD / Araç Uyarıları:**
   - Hararet (`coolant_c >= 105 °C`), düşük akü (`< 11.8 V`) veya yeni MIL/DTC arıza kodunda kırmızı çerçeve + güçlü `HAPTIC_ALERT` (gözü yoldan ayırmadan elin altında anında hissedilir).
3. **Geri Vites (`reverse = 1`):**
   - "GERİ VİTES" / kamera aktif göstergesi; manevra sırasında yanlışlıkla müzik/uygulama tetiklenmesini engellemek için dokunma kilidi (yalnız ses kısma aktif kalabilir).
4. **Navigasyon Yaklaşımı (Toast veya Idle Yüzü):**
   - `nav_info` adım mesafesi ≤300 m olduğunda kısa üst toast (`200 m → Sağa dönün`) + hafif tek tık (`HAPTIC_TICK`).

### 6.3 Idle (Sürüş Odak) Yüzü, Tema ve Açılış Animasyonu

- **Idle Yüzü:** 30 sn etkileşim olmazsa parlaklık otomatik kısılır; sade saat + anlık hız + su sıcaklığı (veya çalan parça) 2 px/dk yörünge kaymasıyla gösterilir.
- **Gece / Gündüz (`ILL`) Senkronu:** `car_signals` → `ill=1` geldiğinde KnobPilot'a `{"t":"brightness","v":20}` gönderilir (`ill=0` → `90`). `hudiy_theme.json` renkleri de `{"t":"theme",...}` ile aktarılabilir; **ancak** mevcut `ui.c:156` tema değiştiğinde `esp_restart()` attığı için (300 ms reboot), gündüz/gece geçişinde sürüş ortasında yeniden başlatma yapmamak adına ya tema yalnız ilk açılışta senkronlanmalı ya da runtime tema yenilemesi eklenmelidir.
- **Hazır Açılış Animasyonu Bonusu!** `KnobPilot/firmware/main/boot_anim.c` içinde **indeks `3`** halihazırda **araba devir saati + Türkçe `"Hoş geldin"`** animasyonudur (`boot_anim.c:319`). Araç profilinde açılış animasyonu doğrudan bu devir saatine (hızlandırılmış ~1.8 sn süreyle) sabitlenebilir!

---

## 7. Mevcut LegacyMultimedia Kontrolleriyle Etkileşim ve Karar Matrisi

### 7.1 Direksiyon Tuşları (`SWC / i85`)
- Tamamen uyumlu ve tamamlayıcıdır: direksiyon tuşları eller direksiyondayken hızlı `Vol± / Next / Prev / Mute / Mode` sağlar; KnobPilot ise ince ayar, menü gezintisi, uygulama değiştirme, çağrı yönetimi ve görsel geri bildirim verir. İkisi de aynı `wpctl` / `hudiy_api` / `lm_media_web` katmanına yazdığı için durum her zaman senkron kalır.

### 7.2 2DIN Panel Sürücü Kanadı (`cad/controls.py` — EC11 + 3 Tuş)

`LegacyMultimedia/TASKS.md`'ye göre 2DIN panelin ilk fit-test baskısında **kumanda kanadı parçaları (`9a–9g`) tuş kararı kesinleşmediği için baskıya verilmemiştir** ve henüz kablolama/yazılımı yazılmamıştır. KnobPilot orta konsola girerse üç seçenek doğar:

| Seçenek | Artıları | Eksileri |
|---|---|---|
| **1. 2DIN sürücü kanadını tamamen sadeleştir (EC11 + 3 tuş iptal)** | Pi 4'te **8 GPIO (`5,6,10,12,13,16,19,20,21`) + WS2812B + `74AHCT125` + panel montaj işçiliği** tamamen kurtulur; arayüz PCB'si sadeleşir; tek tutarlı kontrol noktası | KnobPilot arızalanırsa veya sökülürse yedek fiziksel ses düğmesi yalnız SWC + 7" dokunmatik olur |
| **2. 2DIN kanatta yalnız 3 fiziksel kısayol tuşu bırak (EC11 iptal)** | Güç/Ekran, Home, Geri/Kamera için anlık donanım tuşu kalır; 5 GPIO (EC11 + WS2812B) kurtulur | Kanat hâlâ özel baskı ve kablo gerektirir |
| **3. İkisini birlikte tut (EC11 = yalnız ses, KnobPilot = genel iDrive)** | Yolcu tarafı/ön konsoldan hızlı ses kontrolü + orta konsoldan tam iDrive | Donanım ve kablolama karmaşıklığı en yüksek |

> **Öneri:** `radio-survey` sonrası orta konsolda KnobPilot konumu kesinleşirse **Seçenek 1 veya 2** hem Pi GPIO bütçesini rahatlatır hem de 2DIN panel montajını ciddi ölçüde sadeleştirir.

---

## 8. Yazılım Mimarisi: Köprü Kodu Nerede Yaşamalı?

| Yaklaşım | Nasıl Çalışır | Artıları | Eksileri |
|---|---|---|---|
| **A. Yalnız `KnobPilot/host/` içinde `legacymm` backend'i** | `system.py` config-tabanlı backend seçer (`macos`, `linux`, `legacymm`); `daemon.py` araç modunda yalnız gerekli döngüleri açar | `device.py`, `artwork.py`, `theme.py`, protokol tek repoda kalır | `hudiy_api.py` ve `legacymm-*` ayrıntıları `KnobPilot` reposuna kopyalanır/sızar |
| **B. Yalnız `LegacyMultimedia` içinde bağımsız daemon** | `esp_gauge_feed.py` gibi sıfırdan `lm_knob_bridge.py` yazılır | `LegacyMultimedia` `pi_sync.py` akışına tam uyar | `device.py` (DTR/RTS, `DOWNLOAD(` kurtarma) ve `artwork.py` (RGB565 parçalama/retry) iki repoda kopyalanır |
| **C. Önerilen Hibrit — `KnobPilot` genel `car` / `external` köprü desteği + ince `LegacyMultimedia` adaptörü** | 1) `KnobPilot/host/` içinde `device.py` + `artwork.py` temiz kütüphane olarak sunulur (veya `knobpilot` `config.json` `"profile": "car"` ile eklenti/backend yükler). 2) `LegacyMultimedia` tarafında `hudiy_api.py` ve `lm_media_web` ile konuşan ince adaptör (`lm_knob_bridge.py`) `knobpilot.device` + `knobpilot.artwork` kullanır | Sıfır kod kopyası; `KnobPilot` masaüstü bağımlılıklarından (Omarchy/Hyprland/Claude) tamamen arınır; `LegacyMultimedia` kendi API değişikliklerini kendi reposunda yönetir | Pi'de `knobpilot` host paketinin kurulu olması gerekir (`pip install -e` veya wheel) |

---

## 9. Aşamalı Uygulama Yol Haritası

### Faz 0 — Sıfır Firmware Değişikliği ile Çalışan Prototip (1–2 Gün)
Mevcut `KnobPilot` v0.1.0 firmware'i **hiç değiştirilmeden** araçta denenebilir:
- `Home` → `wpctl` ses + `lm_media_web /state` parça/sanatçı + `artwork.py` kapak resmi + `/cmd/<toggle|next|prev>`
- `System` → `/car` OBD verileri: 3 halka (`RPM`, `SU`, `AKÜ`), `fps` alanı → **anlık hız (km/sa)**, `net` satırı → `14.1V · 89°C`
- `Keys` → 8 araç kısayolu (`Ana Ekran`, `Harita`, `Müzik`, `YouTube`, `Android Auto`, `OBD`, `Kamera`, `Gece Modu`) → `hudiy_api.dispatch_action()`
- `Ask` overlay → `call.state == 1` geldiğinde tam ekran gelen arama kartı (`allow` → `answer_call`, `deny` → `end_call`)
- **Test ortamı:** Mac'te `esp_gauge_feed.py --demo` benzeri sahte veriyle veya `LegacyMultimedia` QEMU Pi ikizinde (`legacymm-vm`) doğrulanabilir.

### Faz 1 — Firmware Araç Modu (`KnobPilot/firmware/`)
- **Profil / Mod seçimi:** Host'tan gelen `{"t":"mode","m":"car"}` (NVS'de saklanır) veya derleme bayrağı ile:
  - Masaüstü sayfaları (`Inbox`, `Claude`, `BT`) gizlenir.
  - Yeni **`iDrive` (Gezinti)** sayfası eklenir: knob `enc` olaylarını (`{"t":"enc","page":"nav","d":steps}`) host'a iletir (şu an `ui.c` yalnız `PG_HOME`'da `enc` gönderiyor!).
  - **`LV_EVENT_LONG_PRESSED`** desteği eklenir (`{"t":"btn","page":"...","id":"...:long"}`) → Geri / Home / Sesli Asistan / Seek.
  - **`Keys` sayfası** iyileştirilir (mevcut `ui.c:1799` odak gezdiriyor ama `enc` göndermiyor — araç kısayol halkasında odak gezdirme + merkez tap zaten idealdir; `iDrive` sayfası ayrı tutulur).
  - **`boot_anim`** araç modunda doğrudan indeks `3` (devir saati + `"Hoş geldin"`) oynatılır.
  - **ESP32-S3 dahili sıcaklık sensörü** ile 3 kademeli termal parlaklık koruması ve host'a sıcaklık bildirimi (`{"t":"temp","c":...,"heat":0..3}`).
  - **Opsiyonel:** Reboot gerektirmeyen gece/gündüz parlaklık/tema geçişi.
- **Zorunlu doğrulama:** Her yeni/değişen ekran öğesi için `KnobPilot` UI fit incelemesi (`ui-fit-reviewer`, `tools/ui-fit/car-*.json`, `scripts/ui-fit-gate.sh mark`).

### Faz 2 — Donanım, Güç, udev ve Montaj
- LiPo bataryanın sökülmesi (veya `-EN` ünite kullanımı).
- Pi 4 udev kuralı (`ATTRS{serial}` → `/dev/knobpilot`, `GROUP="dialout"`, `MODE="0660"`), `esp-gauge-feed.service` için `LM_ESP_PORT=/dev/ttyAMA2` sabitlemesi.
- `systemd --user` servisi (`knobpilot-car.service`, `After=lm-media-web.service hudiy-headunit.service`).
- Orta konsol / küllük veya bardaklık **ASA** montaj adaptörünün CAD tasarımı + 90° açılı USB-C kablo güzergâhı.

### Faz 3 — Pi ve Araç Üstü Doğrulama + İleri Özellikler
- Canlı Pi'de aşağıdaki açık maddelerin doğrulanması.
- `ILL` gece/gündüz otomatik parlaklık + tema geçişi ve geri vites (`REV`) kilidi.
- EQ / Bas-Tiz sayfası (`SET_EQUALIZER_PRESET` / `SET_BASS_TREBLE_BOOST` veya PipeWire LADSPA kontrolü).
- Hudiy `MEDIA_STATUS / MEDIA_METADATA (6/7)` aboneliğiyle Bluetooth A2DP ve FM/DAB radyo bilgisinin de KnobPilot `Home` ekranına taşınması.

---

## 10. Açık Kararlar ve Pi / Araç Üstü Doğrulama Listesi

Uygulamaya geçmeden önce netleştirilmesi gereken maddeler:

1. **Pi doğrulaması — `MSG_KEY_EVENT` × `handleKeyboardEvents: false`:** `KEY_TYPE_SCROLL_LEFT (5)`, `SCROLL_RIGHT (6)`, `ENTER (7)`, `BACK (8)`, `VOICE_COMMAND (21)` olaylarının Hudiy native UI ve Android Auto projeksiyonu içinde çalıştığını canlı Pi'de test et.
2. **Pi doğrulaması — Hudiy API sürümü:** `tools/pi_report.py` çıktısında Hudiy API minor sürümünü kontrol et (`3` vs `6` — EQ, AUX metadata ve kapak resmi mesajları buna bağlı).
3. **Pi doğrulaması — Ses kaynağı tekliği:** `wpctl set-volume @DEFAULT_AUDIO_SINK@` ile değiştirilen ses düzeyinin Hudiy içindeki ses göstergesine ve `lm_vol_osd.py`'ye çakışmasız yansıdığını doğrula.
4. **Araç doğrulaması — Montaj yeri:** Subaru Legacy orta konsolunda küllük yuvası mı, vites/el freni yanı mı, yoksa bardaklık adaptörü mü seçilecek? (Kablo çıkış yönü `DISPLAY_ROTATE_180` / açı kararını belirler.)
5. **Tasarım kararı — 2DIN sürücü kanadı (`cad/controls.py`):** KnobPilot ana kontrolcüyse 2DIN paneldeki EC11 + 3 tuş iptal mi edilecek, yoksa sade 3 fiziksel tuşa mı indirilecek?
6. **Tasarım kararı — Çift ekran vs Tek ekran:** `esp32/gauge` (göz hizasında pasif gösterge) + `KnobPilot` (el altında kontrol) birlikte mi kullanılacak, yoksa `KnobPilot` tek başına mı konumlandırılacak?
7. **Güvenlik kontrolü — Batarya:** Araçta kullanılacak Waveshare ünitesinde LiPo bataryanın fiziksel olarak çıkarıldığını doğrula.
