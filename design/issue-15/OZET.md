# Issue #15 — Apple Watch arayüzü · özet

Şablon quick: 3 yön, kör inceleyici claude, 1 tur (Tur 2 yok). Görevler: `gorevler.md` (T1–T6).

## Puanlar (Tur 1 · claude · 1–5)

| Yön | Akış | T1 | T2 | T3 | T4 | T5 | T6 | Görev ort. | Engel | Önemli bulgu |
|---|---|---|---|---|---|---|---|---|---|---|
| v1 Petek | 3 | 4 | 4 | 3 | 4 | 3 | 2 | 3,33 | 0 | 7 |
| **v2 Liste** | **4** | 4 | 4 | 3 | 4 | 4 | 3 | **3,67** | 0 | 6 |
| v3 Kadran | 3 | 4 | 3 | 3 | 3 | 4 | 2 | 3,17 | 0 | 8 |

## Yönler
- **v1 Petek** (basılı tut, bal peteği): uzak sayfa 2 tık, ama açan hareket görünmüyor (T6: 2). Balonlarda ad yok,
  "Hold anywhere" ipucu, düğmelerle dolu Home'da doğru değil.
- **v2 Liste** (üst kenardan çek, kavisli liste + canlı özet): en yüksek puan. Kalıcı tutamak keşfi kolaylaştırıyor,
  satır adları ve özetler simge ezberi istemiyor. Kenar satırları küçük kalıyor, tutamak oyun perdesinde boşuna duruyor.
- **v3 Kadran** (aşağı kaydır, kenar halkası, yana kaydırma yok): yuvarlak ekrana en özgün yön, ama simgelerin adı yok,
  ⌄ ipucu görünmüyor ve aşağı kaydırma listelerle çakışıyor. Yana kaydırmanın kalkması, yakın sayfada bir kazanç getirmeden alışkanlığı bozuyor.

Üç yönde ortak bulgu: rozet dili karışık, çünkü pil rozetindeki "9" okunmamış sayısı gibi okunuyor. Ayrıca menüyü açmadan
yeni bir şey olduğu anlaşılmıyor.

## Öneri: v2 Liste
En yüksek akış ve görev puanı, en az önemli bulgu. Ad + canlı özet sayesinde T3 ("ne yeni") gerçekten okunuyor.
Yana kaydırma kaldığı için mevcut alışkanlık bozulmuyor; menü yalnız ek bir kısayol olarak geliyor.

## Uygulamada yapılacak cila (inceleme bulgularından)
1. **Rozet dili:** sayı yalnız Inbox okunmamışı için kullanılacak. Claude bekliyorsa "!", düşük pilde pil simgesi ya da "!"
   gösterilecek, satır özeti "AirPods 9%" olacak.
2. **Menüyü açmadan haber:** bekleyen bir şey varsa tutamağın yanında renkli bir nokta yanacak (mavi mesaj, sarı Claude,
   kırmızı pil). Sayfa noktaları da aynı rengi alabilir.
3. **Tutamak:** Home'da saat tutamağın altına kayacak, üst üste binmeyecek. Oyun perdesinde tutamak çizilmeyecek; perdede
   "aşağı = sayfalar" ipucu kalacak.
4. **Kenar satırları:** ad en az 15 px, özet en az 13 px olacak. Theme ve Battery satırlarında özet olmayacak, yalnız ad ve rozet.
   Headline gibi stillerde kenar satırına en küçük iç boşluk verilecek.
5. **Inbox özeti** önce kaynağı yazacak ("#raid · Deniz: …"), uzun metin "…" ile kesilecek (host kısa gönderecek).
6. **Kapatma ipucu:** menü açıkken altta kısa bir "↑ close" yazacak. 5 sn zaman aşımı, düğme her çevrildiğinde yeniden başlayacak.
7. **Onay katmanı** açılınca arka plan tamamen karartılacak; menü satırları arkadan görünmeyecek.
8. **Queue:** Home satırının altında girintili bir alt satır olarak duracak; sayfa noktalarıyla sayı tutarsızlığı açıklanmış olacak.
9. Kenardan çekme bölgesinin yüksekliği cihazda ölçülecek; Inbox/Claude listelerinde yanlışlıkla açılma denenecek.
10. UI-fit incelemesi (`ui-fit-reviewer`) uygulamada zorunlu: en uzun özetler ve 7 stil.
