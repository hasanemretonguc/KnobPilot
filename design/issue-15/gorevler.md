# Issue #15 — Apple Watch arayüzü · görev listesi

## Cihaz bağlamı (persona'ya ek)
- KnobPilot: masa üstü kontrol düğmesi. **360×360 yuvarlak ekran** (ekranlar 1:1 çizildi); çerçeveye yakın yazı kırpılır.
- Girdi: **düğmeyi çevirme** (düğmeye **basma yok**, saatin "crown"una basmanın karşılığı yok), ekranda **kaydırma**,
  **dokunma**, **basılı tutma**. Her kaydırma, dokunma, basılı tutma ya da bir çevirme hareketi = **1 tık**
  (kaç çentik çevrildiği fark etmez). Kaydırma yönü = parmağın hareket yönü.
- Ekrandaki yazılar İngilizce.

## Bugün ne var
- Sayfalar yan yana, parmak sola/sağa ile tek tek geçilir: **Theme · Home · System · Inbox · Claude · Battery**.
  Altta 6 sayfa noktası (yalnız konum gösterir, dokunulmaz, haber/rozet göstermez).
- Home'da düğme = **ses**, dokunma = sessiz; Home'da parmak yukarı = müzik **kuyruğu** (Queue).
  System'de düğme = **ekran parlaklığı**. Inbox / Claude / Battery'de düğme listede gezinir.
- Alt kenarın ortasından yukarı çekme = ses çıkışı paneli. Boş yere çift dokunma = uyku yüzü.
- Claude Code izin isterse **onay katmanı** her şeyin üstünde açılır (Deny / Allow / Terminal; düğme seçer).
- Oyun açıkken **oyun perdesi** sayfaların üstündedir; perdede parmak aşağı = sayfalara in.
- 7 çizim stili var (Halo, Headline, Bento, Dot Matrix, Hi-Fi, Tuner, Orbit); her sayfa seçili stille çizilir.
- Kullanılmayan hareketler: **basılı tutma** ve **üst kenardan aşağı çekme**.

## İstek (issue)
"Menülerde rahat gezebilmek için aynı şekilde çalışan bir ana menü istiyorum" — Apple Watch'taki gibi:
bütün sayfaların toplandığı tek bir ana menü; düğme (crown) menüde gezdirir, dokunma açar, tek hareketle menüye dönülür.
Her yön menünün **yerleşimini**, **nasıl açıldığını** ve **sayfaları yana kaydırmanın kalıp kalmadığını** farklı çözer.

## Ortak sahte durum
- Stil **Halo**, palet KnobPilot (koyu). Saat 21:47.
- Müzik: **Midnight City (Live at the Greek Theatre)** — M83; çalıyor. Ses %62. Kuyrukta 3 şarkı.
- System: CPU 34 %, RAM 58 %, disk 71 %.
- Inbox: **2 yeni**; en üstte Discord #raid "Deniz: 5 dk sonra başlıyoruz".
- Claude: `hangar` oturumu **bekliyor** (sıra sende), `knobpilot` çalışıyor.
- Battery: Keychron K2 **%24** (şarjda), AirPods Pro **%9** (düşük), MX Master 3S %72.
- **Başlangıç ekranı: Home** (aksi yazmıyorsa).

## Görevler
- **T1** Home'dan **Battery**'ye git (en uzak sayfa).
- **T2** Battery'deyken **Home'a dön** ve sesi biraz aç.
- **T3** Hangi sayfada yeni bir şey var (okunmamış mesaj, sıra bekleyen Claude, düşük pil)? Bir bakışta anla.
- **T4** Menüyü yanlışlıkla açtın: hiçbir şey değiştirmeden kapat; Home'da kal, ses değişmesin.
- **T5** Home'dan **Inbox**'a git (yakın sayfa; bugün 2 kaydırma).
- **T6** İlk kez kullanan biri: menünün var olduğunu ve nasıl açıldığını kendi başına fark edebilir mi?
  Ayrıca onay katmanı, oyun perdesi ve uyku yüzü menüyle çakışıyor mu?

## Ölçülmüş tık sayısı (Home'dan; menüyü açan hareket dahil)

| Görev | Bugün (yana kaydırma) | v1 Petek | v2 Liste | v3 Kadran |
|---|---|---|---|---|
| T1 Battery'ye git | 4 (sola ×4) | 2 (basılı tut, Battery balonuna dokun) | 2 (üstten çek, Battery satırına dokun; liste kısa, hepsi görünür) | 2 (aşağı kaydır, halkadaki Battery simgesine dokun) ya da 3 (aşağı, çevir, ortaya dokun) |
| T2 Home'a dön + ses | 5 (sağa ×4, çevir) | 3 (basılı tut, ortadaki Home'a dokun, çevir) | 3 (üstten çek, Home satırına dokun, çevir) | 3 (aşağı kaydır, Home simgesine dokun, çevir) |
| T3 Ne yeni? | ≥4 (sayfaları gez; noktalar haber göstermez) | 1 (basılı tut: balonlarda rozet) | 1 (üstten çek: satırlarda canlı özet + rozet) | 1 (aşağı kaydır: halkada rozet, ortada özet) |
| T4 Yanlış açılış | — | 1 (parmak aşağı ya da 5 sn bekle) | 1 (parmak yukarı ya da 5 sn bekle) | 1 (ortaya dokun: imleç zaten Home'da) |
| T5 Inbox'a git | 2 (sola ×2) | 2 (basılı tut, Inbox'a dokun) · sola ×2 da kalıyor | 2 (üstten çek, Inbox'a dokun) · sola ×2 da kalıyor | 2 (aşağı kaydır, Inbox simgesine dokun) · yana kaydırma yok |
| T6 Keşif | — | ilk açılışta bir kez ipucu; uzun basma görünmez | üst kenarda sürekli ince tutamak | aşağı kaydırma her sayfada aynı; sayfa noktaları yok |
