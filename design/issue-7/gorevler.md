# Issue #7 — Temalar · görev listesi

## Cihaz bağlamı (persona'ya ek)
- KnobPilot: masa üstü kontrol düğmesi. **360×360 yuvarlak ekran** (ekranlar 1:1 çizildi), kenarı çerçeveye yakın yazı kırpılır.
- Girdi: **düğmeyi çevirme** (düğmeye basma yok), ekranda **kaydırma**, **dokunma** ve **basılı tutma**. Her kaydırma, dokunma,
  basılı tutma ya da bir çevirme hareketi = **1 tık**. Kaydırma yönü = parmağın hareket yönü.
- Sayfalar yan yana: Home, System, Keys, Inbox, Claude, Battery (parmak sola/sağa). Home'da parmak yukarı = müzik kuyruğu.
  30 sn dokunulmazsa ekran uyku yüzüne geçer (büyük saat + sayfanın özeti), 10 dk sonra arka ışık söner.
- Oyun açıkken (issue #6'da seçilen **Perde** yönü) oyun ekranı bir perde gibi sayfaların üstündedir: üst yarı FPS + yük çubukları,
  alt yarı müzik. FPS rengi kuralı: ≥60 yeşil, 30–59 sarı, <30 kırmızı. Mor yalnız "oyun sürüyor" demek; sarı = ses.
- Ekrandaki yazılar cihazın dili olan İngilizce.

## Bugün ne var (tasarımın üstüne kurulduğu şey)
- Düğmenin 13 renklik bir paleti var (bg, surf, surf2, track, text, dim, accent, claude, amber, blue, teal, green, red).
  Linux'ta host, etkin **Omarchy** temasının `colors.toml` dosyasından bu paleti türetip gönderiyor; macOS'ta varsayılan palet.
- Tema yalnız renk. Düğmede tema seçilecek bir yer yok; ayar `config.json` içinde (`auto` | `default` | yol).
- Palet değişince düğme **yeniden başlıyor** (~3 sn, açılış animasyonu). Her yönün değişikliği nasıl gösterdiği kendi ekranında yazıyor.
- Bazı Omarchy temalarında renk adları anlamıyla uyuşmuyor. Örnek: **matte-black**'te `green` = sarı (#FFC107), `yellow` = koyu kırmızı,
  `magenta` = kırmızı. Bu durumda "FPS iyi" sarı, ses kırmızı görünebilir. Her yön bu sorunu kendi kuralıyla çözüyor.
- Albüm kapağı Home'un arka planı; üstündeki yazılar her temada açık renk kalır (kapak karartılır).

## İstek (issue)
Omarchy teması ve benzeri bir sürü tasarım, her ekrana uygulanacak; oyun modu dahil. Omarchy'de sistem temasına uyum sağlansın.

## Ortak sahte durum
- Bilgisayar: Linux + Omarchy (Hyprland). Etkin sistem teması **tokyo-night**. Düğme şu an sistem temasını izliyor (Auto).
- Düğmede gömülü hazır temalar: KnobPilot (varsayılan), Tokyo Night, Catppuccin, Catppuccin Latte (açık), Gruvbox, Nord,
  Rose Pine (açık), Everforest, Matte Black, Kanagawa, Ristretto, Flexoki Light (açık). Renkler Omarchy'nin gerçek dosyalarından.
- Müzik: **Midnight City (Live at the Greek Theatre)** — M83 · Live at the Greek; çalıyor; kapak var. Ses %62. Saat 21:47.
- Inbox: 2 yeni; en üstte Discord #raid "Deniz: 5 dk sonra başlıyoruz".
- Oyun: `bg3_dx11`, 75 FPS (T6'da ayrıca 24 FPS), GPU %69, 71 °C. Müzik çalıyor.
- macOS'ta aynı düğme: Omarchy yok; "Auto" macOS'un açık/koyu görünümünü izler (yönlerin notunda ayrıntı var).
- **Başlangıç ekranı: Home** (tokyo-night renkleriyle).

## Görevler
- **T1** Düğmeden temayı **Catppuccin** yap (sistem temasını izlemeyi bırakarak).
- **T2** Uygulamadan önce Catppuccin'in Home'da ve oyun ekranında nasıl duracağını gör; beğenmezsen vazgeç, eski tema kalsın.
- **T3** Bilgisayarda Omarchy temasını tokyo-night'tan **gruvbox**'a çevir (`omarchy-theme-set gruvbox`). Düğme ne yapar,
  ne kadar sürede, kullanıcı ne görür? (Düğme Auto'dayken.)
- **T4** T1'den sonra (düğme elle Catppuccin'de) düğmeyi yeniden **sistem temasını izlemeye** döndür.
- **T5** Açık temada (Catppuccin Latte): Home (kapak üstünde), Inbox ve uyku yüzü okunuyor mu; ses değeri ve mesaj rozeti ayırt ediliyor mu?
- **T6** Oyun açıkken oyun ekranı temaya uyuyor mu? **Matte Black** temasında 75 FPS ve 24 FPS: iyi/kötü FPS bir bakışta anlaşılıyor mu,
  mor oyun rengi ve sarı ses yayı birbirine ve FPS rengine karışıyor mu?

## Ölçülmüş tık sayısı (Tur 3 — yalnız v1 Kartela düzeltildi; sayım Home'dan başlar)

| Görev | v1 Kartela |
|---|---|
| T1 Catppuccin'e geç | 3 (Home'da parmak sağa, çevir, Apply) |
| T2 Önizle, vazgeç | 4 (parmak sağa, çevir; düğme durunca tam ekran Home önizlemesi açılır; parmak yukarı = Game, Cancel) |
| T3 Omarchy değişince | 0 (≈2 sn, 0,4 sn karartma + 3 sn kart; manual'deyken 6 sn “Not applied” kartı, oyunda üstte ince şerit) |
| T4 Yeniden Auto | 1 (kart açıkken “Use Auto”) ya da 3 (parmak sağa, çevir en başa, Apply) |
| T5 Açık tema | 0 (uyku yüzü temanın koyu eşine geçer) |
| T6 Oyun · Matte Black | 0 (anlam renkleri sabit tona düşer) |

## Tur 2 ölçümü (kayıt; v1 T2'de Home'dan giriş sayılmamıştı, doğrusu 4)

| Görev | v1 Kartela | v2 Stil + renk |
|---|---|---|
| T1 Catppuccin'e geç | 3 (Home'da parmak sağa, çevir, Apply) | 3 (tutamaktan aşağı çek, çevir, Done) |
| T2 Önizle, vazgeç | 3 (çevir, Game hapına dokun, parmak sola) | 2 (çevir: alttaki sayfa canlı değişir, Cancel); oyun önizlemesi için paneli oyun ekranında aç |
| T3 Omarchy değişince | 0 (≈2 sn, 0,4 sn geçiş + 3 sn kart; elle seçimdeyken “ignored” kartı) | 0 (renkler değişir, stil kalır; 2 sn kart) |
| T4 Yeniden Auto | 3 (parmak sağa, çevir en başa, Apply) | 2 (tutamaktan aşağı çek, Auto) |
| T5 Açık tema | 0 (uyku yüzü temanın koyu eşine geçer) | 0 (aynı) |
| T6 Oyun · Matte Black | 0 (anlam renkleri sabit tona düşer) | 0 (aynı düzeltme, her stilde) |

## Tur 1 ölçümü (kayıt)

| Görev | v1 Kartela | v2 Stil + renk | v3 Dünyalar | v4 Sistem aynası |
|---|---|---|---|---|
| T1 | 3 | 4 | 4 | 0 düğmede · 3 bilgisayarda |
| T2 | 2 | 2 | 2 | — |
| T3 | 0 | 0 | 0 | 0 |
| T4 | 3 | 4 | 3 | 1–2 |
| T5 | 0 | 0 | 0 | 0 |
| T6 | 0 | 0 | 0 | 0 |
