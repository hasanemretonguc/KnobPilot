# Issue #9 — Farklı tasarımlar · görev listesi

## Cihaz bağlamı (persona'ya ek)
- KnobPilot: masa üstü kontrol düğmesi. **360×360 yuvarlak ekran** (ekranlar 1:1 çizildi); çerçeveye yakın yazı kırpılır.
- Girdi: **düğmeyi çevirme** (düğmeye basma yok), ekranda **kaydırma**, **dokunma**, **basılı tutma**. Her kaydırma, dokunma,
  basılı tutma ya da bir çevirme hareketi = **1 tık**. Kaydırma yönü = parmağın hareket yönü.
- Sayfalar yan yana: Theme, **Home**, System, Keys, Inbox, Claude, Battery. Home'da düğme = ses, parmak yukarı = müzik kuyruğu.
  30 sn dokunulmazsa uyku yüzü (büyük saat + özet). Oyun açıkken oyun ekranı perde gibi sayfaların üstündedir.
- Claude Code bir araç için izin isterse onay katmanı açılır: **Deny / Allow / Terminal**; düğme seçer, dokunma onaylar.
- Ekrandaki yazılar İngilizce.

## Bugün ne var
- Tek çizim dili (**Halo**): halkalar, ortada büyük sayı, yuvarlak tuşlar, Montserrat. Issue #7 ile 12 renk paleti geldi
  (Theme sayfası, Auto/Manual). Palet yalnız renkleri değiştirir; şekil, yerleşim ve yazı tipi aynı kalır.
- Anlam renkleri sabit: FPS ≥60 yeşil, 30–59 sarı, <30 kırmızı; sarı = ses; mavi = mesaj; mor = oyun sürüyor.

## İstek (issue)
Yalnız renk değil, **gerçekten farklı** bir sürü tasarım; her biri cihazda denenebilsin.
Her yön bir **stil** önerir: yerleşim, ana öğe, yazı tipi, ses/FPS/onay gösterimi. Stil her palette çalışır.

## Stil seçimi (bütün yönlerde aynı mekanizma)
Theme sayfasının üstünde iki hap: **Colors | Style**. Style'a dokununca düğme stiller arasında döner; sayfa odaktaki
stille çizilir; **Apply** uygular, **Cancel** vazgeçer. Palet seçimi (Colors) issue #7'deki gibi kalır.

## Ortak sahte durum
- Palet: **Tokyo Night** (Auto). Saat 21:47.
- Müzik: **Midnight City (Live at the Greek Theatre)** — M83 · Live at the Greek; çalıyor; kapak var. Ses %62.
- System: CPU 34 %, GPU 69 %, RAM 58 %, disk 71 %, ağ ↓ 12.4 MB/s ↑ 0.8 MB/s.
- Inbox: 2 yeni; en üstte Discord #raid "Deniz: 5 dk sonra başlıyoruz", sonra Messages "Annem: Akşam yemeğe geliyor musun?".
- Claude: `knobpilot` projesinde onay bekleyen istek — araç `mcp__very_long_tool_name_here`, açıklama
  "Which of the three database migration strategies would you like me to use for the production customer table…".
- Oyun: `bg3_dx11`, 75 FPS (T5'te ayrıca **Matte Black** paletinde 24 FPS), GPU %69, 71 °C, müzik çalıyor.
- **Başlangıç ekranı: Home** (bu yönün stiliyle, Tokyo Night).

## Görevler
- **T1** Home'a bir bakışta: ses kaç, hangi şarkı, müzik çalıyor mu? Uyku yüzünde aynı bilgiler okunuyor mu?
- **T2** Sesi **40**'a indir, sonra **sonraki şarkıya** geç. Çevirirken değer ve ses olduğu belli mi; tuş kolay bulunuyor mu?
- **T3** Claude onay isteğini oku (hangi araç, hangi proje, ne istiyor) ve **Allow** ile onayla. Yanlış seçeneğe basma riski var mı?
- **T4** System'de CPU ve RAM kaç; Inbox'ta en üst mesaj kimden, ne diyor? Yoğun yazı bu stilde okunuyor mu?
- **T5** Oyun ekranında 75 FPS ve 24 FPS (Matte Black, ses çevrilirken): iyi/kötü FPS bir bakışta anlaşılıyor mu, ses yayı FPS'e karışıyor mu?
- **T6** Home'dan bu stile geç (Theme sayfası, Style). Ayrıca açık palette (**Catppuccin Latte**, Colors'tan seçilmiş hali çizili) Home okunuyor mu?
  Bu stil bugünkü Halo'dan yalnız renk olarak değil, gerçekten farklı mı?

## Ölçülmüş tık sayısı (Tur 2; sayım Home'dan başlar)

Tur 2'de bütün yönlerde ortak: Claude onayı **Terminal'de açılır**, sıra Allow · Terminal · Deny. Allow'a bir çevirme, Deny'a ters yönde bir çevirme.
Stil listesi 7: Halo, Dot Matrix, Tuner, Headline, Bento, Hi-Fi, Orbit. v5 Hi-Fi ve v6 Yörünge Tur 2'de eklendi.

| Görev | v1 Nokta Matris | v2 Döner Skala | v3 Manşet | v4 Bento | v5 Hi-Fi | v6 Yörünge |
|---|---|---|---|---|---|---|
| T1 Bir bakış | 0 | 0 | 0 | 0 | 0 | 0 |
| T2 Ses 40 + sonraki | 2 | 2 | 2 | 2 | 2 | 2 |
| T3 Allow | 2 (çevir, dokun) | 2 (çevir: skala Allow'u ibreye getirir, dokun) | 2 (çevir, dokun) | 2 (Allow karosuna dokun, tekrar dokun) | 2 (çevir: LED Allow'a geçer, dokun) | 2 (çevir: Allow gezegeni büyür, dokun) |
| T4 System + Inbox | 3 | 3 | 3 | 3 | 3 | 3 |
| T5 Oyun | 0 | 0 | 0 | 0 | 0 | 0 |
| T6 Stile geç | 4 (parmak sağa, Style, çevir, Apply) | 4 | 4 | 4 | 4 | 4 |

## Tur 1 ölçümü (kayıt; sayım Home'dan başlar)

| Görev | v1 Nokta Matris | v2 Döner Skala | v3 Manşet | v4 Bento |
|---|---|---|---|---|
| T1 Bir bakış | 0 | 0 | 0 | 0 |
| T2 Ses 40 + sonraki | 2 (çevir, ⏭ dokun) | 2 (çevir, ⏭ dokun) | 2 (çevir, “next” satırına dokun) | 2 (çevir, ⏭ karosuna dokun) |
| T3 Allow | 2 (çevir Allow'a, dokun) | 2 (çevir: skala Allow'u ibreye getirir, dokun) | 2 (çevir, dokun) | 1 (Allow karosuna dokun) |
| T4 System + Inbox | 3 (parmak sola ×3) | 3 | 3 | 3 |
| T5 Oyun | 0 | 0 | 0 | 0 |
| T6 Stile geç | 4 (parmak sağa, Style, çevir, Apply) | 4 | 4 | 4 |
