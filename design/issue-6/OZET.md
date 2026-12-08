# Issue #6 — Game Modu · tasarım özeti

## Puanlar (akış puanı · görev ortalaması, 1–5)

| Yön | Tur 1 claude | Tur 1 agy | Tur 2 claude | Tur 2 agy | Engel (T1 → T2) |
|---|---|---|---|---|---|
| **v1 Üst kat** | 3 · 3.83 | 3 · 3.33 | **4 · 4.50** | — (kota) | 1 → 0 |
| v2 Perde | 3 · 3.50 | 3 · 3.67 | 3 · 3.83 | — (kota) | 2 → 0 |
| v3 Sayfa çarkı | 3 · 3.83 | 3 · 3.67 | 4 · 4.00 | — (kota) | 0 → 0 |
| v4 Düğme modu | 3 · 3.50 | — (kota) | elendi | — | 0 |

agy, Tur 1'de v4 için ve Tur 2'nin tamamında kota hatası verdi (429, ~105 saat sonra sıfırlanıyor). Tur 2'yi yalnız claude puanladı.

## Yönler
- **v1 Üst kat:** Oyun ekranı sayfa sırasının üstünde duruyor. Kuyruk Home'un altında yerinde kalıyor, bu yüzden dikey hareketler çakışmıyor. Her sayfada mor “GAME · 75” hapı ile oyuna dönülüyor. T4'te 2, T5'te 3 tık. En temiz ve en yüksek puanlı yön.
- **v2 Perde:** Bölünmüş oyun/müzik yüzü iyi okunuyor. Ama dönüş yazısız bir alt kenar şeridine bağlı ve Home'daki “parmak yukarı = kuyruk” ile aynı yönde. 30 sn sonra oyuna kendiliğinden dönmesi de mesaj okurken ekranı elden kaçırıyor.
- **v3 Sayfa çarkı:** Çark 6 sayfaya tek dokunuşla gidiyor ve FPS halkası güçlü. Ama sayfalardan oyuna dönüş gizli bir hareket ve 2 adım sürüyor. Halkanın doluluğu ile rengi de farklı şey söylüyor.
- **v4 Düğme modu:** Düğmenin işi gizli bir moda bağlıydı (aynı çevirme bazen sesi, bazen parçayı değiştiriyor). Tur 1'de elendi.

## Öneri: v1 Üst kat
Ayrıca v3'ün sayfa çarkı ileride “oyun ekranında parmak aşağı” için ek bir özellik olabilir, ama ilk sürüme gerekmiyor.

## Uygulamada yapılacak cila (Tur 2 bulgularından)
1. GAME hapının dokunma alanını ≥44 px yap (ext click area), hapa “⌄” işareti ekle. Bu hap, liste ortadayken de çalışan birincil dönüş yolu.
2. ✉ rozetinin dokunma alanını 44 px yap. Rozet 0 iken gizlensin.
3. Bağlantı koparsa FPS gri ve “—” olsun (`proto_host_alive`). Eski değer canlı gibi kalmasın.
4. Kuyrukta odak, seçim ve çalan parça ayrı görünsün: odak çerçevesi, ▶ çalan.
5. Renk kuralı: mor (yeni palet anahtarı `game`, temayla değişebilir) yalnız “oyun sürüyor” için. Kuyruk başlık noktası sarı kalabilir, ama dökümanda “sarı = ses + müzik” diye yazılsın.
6. 10 dk sonra %40 parlaklık ve 2 px kayma: mevcut idle drift/backlight koduyla yapılsın. Oyun sürerken `s_off_ms` uygulanmasın.

## Uygulama notları
- Host: `stats` içinde `game` adı ve `frametime_ms` zaten `gaming.py`'de var. Bunları ayrı `{"t":"game","name","fps","ms","on"}` mesajı olarak göndermek oyunun açılış ve kapanışını net yapar. Monitör Hz'i host'tan (`hz`) gelsin.
- Firmware: tileview'e satır −1'de oyun döşemesi eklensin, yalnız oyun açıkken. Ya da `lv_tileview` yerine elle kaydırma kullanılsın. Oyun kapanınca döşeme kaldırılıp Home açılsın, 3 sn “Game closed” kartı gösterilsin.
- UI fit kuralı: uygulama sırasında `ui-fit-reviewer` ile uzun oyun adı (`Cyberpunk2077.exe`), 3 haneli FPS (`240`) ve uzun parça adı denensin.

## Kullanıcı geri bildirimi (Tur 2 sonrası)
Kullanıcı **v2 Perde**'yi beğendi ve iki değişiklik istedi; ikisi de v2 ekranlarına işlendi (yeniden incelenmedi, tur sınırı doldu):
- Üst yarıya **CPU / GPU / RAM yük çubukları** eklendi (renkler System sayfasıyla aynı: CPU turkuaz, GPU mavi; RAM nötr gri, çünkü sarı = ses). GPU satırında sıcaklık da var: `69% · 71°C`.
- **FPS sayısı ile “FPS” yazısı** artık yan yana, 6 px boşlukla; frame time birimin altında.
- Oyun ekranında bağlantı noktası kaldırıldı (üstte “⌄ pages” ipucu var); host koparsa FPS gri “—” olur.

v2 seçilirse Tur 2 bulgularından uygulanacak cila: mor alt şeride “⌃ GAME 75” yazısı ve ≥44 px çekme bölgesi; ≡ simgesini büyütüp şarkı satırını belirgin dokunma hedefi yap; boşta ses değeri daha okunur; 30 sn sonra oyuna kendiliğinden dönüş Inbox'ta mesaj okurken iptal olsun (liste kaydırılınca sayaç sıfırlanır); normal sayfalarda mor şerit üstünde canlı FPS.
- **Müzik yokken** (host'ta medya oturumu yok) müzik yarısı hiç çizilmez: şarkı adı, ≡, ⏮ ⏯ ⏭ gizli; oyun bloğu (FPS + yük çubukları) yüzün ortasına iner, çubuklar genişler. Ses yayı ve “vol %” kalır (düğme = sistem sesi). Müzik **duraklatılmışsa** kontroller kalır, ▶ ile devam edilir. Uygulama: `state` mesajında başlık boşsa ve `playing` false ise müzik yarısını gizle.
