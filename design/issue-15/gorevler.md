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

## Tur 2 (kullanıcı geri bildirimi: Apple Watch'un uygulama menüsüne sadık olsun, 7 çizim stilinin hepsiyle uyumlu olsun)
Tur 2 yönlerinin hepsi Apple Watch'un **petek (honeycomb) ana ekranını** temel alır: yuvarlak bubble'lar, ortadaki büyük,
kenara yaklaşan küçülür (fisheye), dokununca bubble büyüyerek sayfaya döner; "Hareket azaltma"da bubble'lar eşit boy.
Hepsinde ortak:
- **Menüye giriş:** sayfa noktalarının yerine her sayfanın altında küçük bir **menü düğmesi** (petek simgesi): dokun = menü.
  Boş yere basılı tutmak da açar. Bir sayfada bekleyen şey varsa düğmede renkli nokta yanar.
- Menüde **10 öğe**: Home, Inbox, Claude, Battery, Queue, System + Audio (ses çıkışı), Colors, Style, Sleep.
- Rozet dili: sayı yalnız okunmamış mesaj için; Claude bekliyorsa "!", düşük pil "9%".
- Menü açıkken düğme ses/parlaklık değiştirmez. ✕ ya da 5 sn = açıldığı sayfa. Sola/sağa sayfa geçişi kalır.
- Her yönün 4 ekranı var: menu (akış, Halo), stil1 + stil2 (diğer 6 stil), durum (onay katmanı, oyun perdesi, bir sayfa).

Yönler, **düğmenin menüde ne yaptığıyla** ayrılır:
- **v4 Petek · düğme kaydırır:** her çentik sıradaki bubble'a odaklanır, petek ona doğru kayar.
- **v5 Akıllı petek (watchOS 27 gibi):** ortada Home, çevresinde duruma göre seçilmiş 5 sayfa, altta "All" (bütün petek).
- **v6 Petek · düğme yakınlaştırır (crown gibi):** düğme yakınlaştırır/uzaklaştırır, parmak kaydırır; sonuna kadar yakınlaştırınca ortadaki açılır.

| Görev | v4 Petek kaydır | v5 Akıllı petek | v6 Petek yakınlaştır |
|---|---|---|---|
| T1 Battery'ye git | 2 (menü düğmesi, Battery bubble'ına dokun) | 2 (menü düğmesi, ilk halkadaki Battery'ye dokun; pil düşük olmasa: düğme, All, dokun = 3) | 2 (menü düğmesi, Battery'ye dokun) ya da 3 (düğme, sürükle, çevir) |
| T2 Home'a dön + ses | 3 (menü düğmesi, Home'a dokun, çevir) | 3 (menü düğmesi, ortadaki Home, çevir) | 3 (menü düğmesi, Home'a dokun, çevir) |
| T3 Ne yeni? | 0–1 (düğmedeki nokta “bir şey var”; menüde rozetler) | 0–1 (ilk halka bekleyenlere göre dizili) | 0–1 (uzak görünüm hepsini rozetle gösterir) |
| T4 Yanlış açılış | 1 (✕ ya da 5 sn) | 1 (düğmeye yeniden dokun ya da 5 sn) | 1 (✕, ters çevir ya da 5 sn) |
| T5 Inbox'a git | 2 (menü + dokun) · sola ×2 da kalıyor | 2 · sola ×2 da kalıyor | 2 · sola ×2 da kalıyor |
| T6 Keşif + stiller | düğme her sayfada görünür; 7 stilde aynı petek | aynı | aynı |
