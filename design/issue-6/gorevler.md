# Issue #6 — Game Modu · görev listesi

## Cihaz bağlamı (persona'ya ek)
- KnobPilot: masa üstü kontrol düğmesi. **360×360 yuvarlak ekran** (ekranlar 1:1 çizildi), kenarı çerçeveye yakın yazı kırpılır.
- Girdi: **düğmeyi çevirme** (basma yok), ekranda **kaydırma** ve **dokunma**. Her kaydırma, dokunma ya da bir çevirme hareketi = **1 tık**.
- **Kaydırma yönü = parmağın hareket yönü.** "Parmak yukarı" = parmak ekranda aşağıdan yukarı gider.
- Bugünkü düzen: 6 sayfa yan yana (Home, System, Keys, Inbox, Claude, Battery; parmak sola/sağa). Home'da parmak yukarı = müzik kuyruğu.
  30 sn dokunulmazsa ekran uyku yüzüne geçer, 10 dk sonra arka ışık söner.
- Kullanıcı oyun oynarken düğmeye göz ucuyla bakar; elinin biri fare/klavyede. Hızlı, bakmadan yapılabilen hareket ister.
- Ekrandaki yazılar cihazın dili olan İngilizce.

## İstek (issue)
Oyun açıkken: FPS, müzik kontrolü, ses kontrolü olan bir oyun ekranı. Oyun modunda ekran uykuya girmesin. Oyun ekranından aşağı/yukarı
kaydırınca normal sayfalara geçilsin, ters yönde kaydırınca oyun ekranına dönülsün. Bunların hepsi yalnız oyun açıkken.
"Aşağı kaydır" iki türlü okunabildiği için yönler iki farklı geometriyle çizildi (bkz. v1/v4 ve v2/v3).

## Ortak sahte durum
- Oyun: `bg3_dx11` (host oyunun çalıştırılabilir adını bilir), **75 FPS**, 13.3 ms, GPU %69, 71 °C, 9.8 GB VRAM. Monitör 144 Hz.
- Müzik: **Midnight City (Live at the Greek Theatre)** — M83 · Live at the Greek; çalıyor. Kuyrukta önce "Wait", sonra "Outro".
- Ses %62. Saat 21:47.
- Inbox: 2 yeni; en üstte Discord #raid "Deniz: 5 dk sonra başlıyoruz".
- Oyun açılınca oyun ekranı kendiliğinden gelir. **Başlangıç ekranı: oyun ekranı.** Oyun açılmadan önce son bakılan sayfa Home.

## Görevler
- **T1** Oyun ekranına bak: FPS iyi mi kötü mü, bir bakışta anla.
- **T2** Sesi %62'den %40'a indir.
- **T3** Sonraki parçaya geç.
- **T4** Inbox'taki Discord mesajını oku, sonra oyun ekranına geri dön.
- **T5** Kuyruktan "Outro"yu seçip çal, sonra oyun ekranına geri dön.
- **T6** Oyun açıkken 10 dk düğmeye dokunma; ekran ne yapar? Sonra oyunu kapat: düğme nereye döner, oyun göstergesi kalır mı?

## Ölçülmüş tık sayısı (Tur 2 — v1, v2, v3 düzeltildi; v4 Tur 1'de elendi)

| Görev | v1 Üst kat | v2 Perde | v3 Sayfa çarkı | v4 Düğme modu (Tur 1) |
|---|---|---|---|---|
| T1 FPS'i oku | 0 (renk: ≥60 yeşil, 30–59 sarı, <30 kırmızı) | 0 | 0 | 0 |
| T2 Ses 62→40 | 1 (çevir, 11 tık) | 1 | 1 | 1 (çip ses modundaysa) |
| T3 Sonraki parça | 1 (⏭) | 1 (⏭) | 1 (⏭) | 2 |
| T4 Inbox'a git, dön | 2 (✉ rozeti, “GAME” hapı ya da parmak aşağı) | 2 (✉ rozeti, alt kenardan yukarı çek) | 3 (✉ rozeti, üst kenardan aşağı çek, çarkın ortası) | 5 |
| T5 Kuyruk, dön | 3 (şarkı adı ≡, Outro, parmak aşağı ya da hap) | 3 (şarkı adı ≡, Outro, alt kenardan yukarı çek) | 2 (şarkı adı ≡, Outro; oyuna kendiliğinden döner) | 4 |
| T6 Uyku / oyun kapanınca | 0 | 0 | 0 | 0 |

Notlar: renkler — mor yalnız “oyun sürüyor”, sarı ses, mavi mesaj. Dikey listelerde (Inbox, kuyruk) oyuna dönüş hareketi listenin kendi
kaydırmasını engellemez: v1'de liste en üstteyken parmak aşağı, v2'de yalnız alt kenar şeridinden başlayan çekiş, v3'te üst kenardan çekiş.
v2'de normal sayfada 30 sn dokunulmazsa uyku yerine oyun ekranına dönülür; v1 ve v3'te oyun sürerken hiçbir sayfa uyumaz.
