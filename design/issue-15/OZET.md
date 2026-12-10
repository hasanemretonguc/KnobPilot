# Issue #15 — Apple Watch arayüzü · özet

Şablon quick, kör inceleyici claude, 2 tur. Görevler: `gorevler.md` (T1–T6).
Tur 1'den sonra kullanıcının geri bildirimi şuydu: "Apple Watch uygulama menüsünü iyice araştır, istediğim çıkmamış;
bütün tasarımlarla (7 çizim stili) uyumlu olsun." Tur 2 bu yüzden baştan yapıldı: üç yönün üçü de Apple Watch'un
**petek ana ekranı**, her biri 7 stilin hepsinde çizildi.

## Araştırma (Apple Watch uygulama menüsü)
- **Grid view (petek):** asıl uygulama menüsü yuvarlak simgelerden oluşuyor. Kalabalık ızgarada ortadaki simgeler büyük,
  kenara yaklaşanlar küçük; "Hareket azaltma" açıkken hepsi eşit boy (Apple Watch kullanma kılavuzu).
  Apple'ın sayfaları "crown'u çevirerek bütün uygulamaları gör" diyor; yakınlaştırma davranışı belgelerde yazmıyor,
  forumlarda crown'un ızgarayı büyütüp küçülttüğü anlatılıyor.
- **List view:** alternatif görünüm, uygulamaları alfabetik diziyor (watchOS 4 ile geldi). Tur 1'deki v2 buna karşılık geliyordu.
- **watchOS 27 dinamik ızgara:** crown'a basınca açılan yeni varsayılan ekran. Ortada Siri, çevresinde duruma ve kullanıma
  göre seçilen 5 uygulama var; alttaki kısayol bütün listeyi (petek ya da liste) açıyor. Tur 2'deki v5 bu modelden geliyor.
- **Dönüş:** crown'a basmak uygulamadan ana ekrana döndürür. Düğmede basma olmadığı için bunun yerine her sayfaya
  bir menü düğmesi kondu.

## Puanlar (claude · 1–5)

| Yön | Tur | Akış | T1 | T2 | T3 | T4 | T5 | T6 | Görev ort. | Engel | Önemli |
|---|---|---|---|---|---|---|---|---|---|---|---|
| v1 Petek (basılı tut) | 1 | 3 | 4 | 4 | 3 | 4 | 3 | 2 | 3,33 | 0 | 7 |
| v2 Liste | 1 | 4 | 4 | 4 | 3 | 4 | 4 | 3 | 3,67 | 0 | 6 |
| v3 Kadran | 1 | 3 | 4 | 3 | 3 | 3 | 4 | 2 | 3,17 | 0 | 8 |
| v4 Petek · düğme kaydırır | 2 | 3 | 4 | 4 | 3 | 4 | 4 | 2 | 3,50 | 0 | 7 |
| v5 Akıllı petek (watchOS 27) | 2 | 3 | 3 | 4 | 3 | 3 | 4 | 3 | 3,33 | 0 | 11 |
| **v6 Petek · düğme yakınlaştırır** | 2 | 3 | 4 | 4 | 3 | 4 | 4 | 3 | **3,67** | 0 | 7 |

Tur 2'de inceleyici daha sert davrandı. Tur 2 yönleri 7 stilin hepsini gösterdiği için stiller arası tutarsızlıklar da
puana girdi. Puanlar turlar arasında doğrudan karşılaştırılamaz.

## Yönler (Tur 2)
- **v4 Petek · düğme kaydırır:** düğmeye en uygun yön. Her çentik sıradaki bubble'a gider. Eksiği: hedefin kaç çentik
  ötede olduğu kestirilemiyor, menü düğmesi küçük kalıyor (T6: 2).
- **v5 Akıllı petek:** "ne bekliyor" sorusuna en iyi cevabı veriyor. Eksiği: halkanın sırası değiştiği için yer belleği oluşmuyor,
  aynı sayfa All'da başka yerde duruyor (11 önemli bulgu, en çok).
- **v6 Petek · düğme yakınlaştırır:** Apple'ın crown davranışına en yakın yön, görev ortalaması en yüksek. Uzak görünüm
  10 öğeyi ve rozetleri tek bakışta gösteriyor. Riski: alışkanlıkla düğmeyi çevirmek istenmeyen bir sayfayı açabilir.

Üç yönde ortak bulgular:
- **Bubble adları:** Halo, Bento, Hi-Fi, Tuner ve Orbit'te bubble'larda ad yok, Headline ve Dot Matrix'te var. Stiller arasında bilgi eşit değil.
- **Menü düğmesi:** küçük, duraklat düğmesine yakın ve ses paneli hareketinin başladığı yerde.
- **Tek nokta:** düğmedeki renkli nokta bekleyen üç şeyi tek renge indiriyor.
- **✕ düğmesi:** küçük ve çerçeveye çok yakın.

## Öneri: v6 Petek · düğme yakınlaştırır (v4'ün gezintisiyle birlikte)
Kullanıcının istediği "aynı şekilde çalışan" menüye en yakın yön bu: crown gibi çevir, petek büyüsün, ortadaki açılsın.
Görev ortalaması da en yüksek. Asıl riski olan yanlışlıkla açmayı ve hareket azaltma modunu v4'ün davranışıyla kapatıyoruz.

## Uygulamada yapılacak cila
1. **Açma güvenliği:** tam yakınlaşmada ortadaki bubble'ın çevresinde ~0,5 sn dolan bir halka gösterilecek. Sayfa ancak
   çevirme sürerse ya da dokununca açılacak. Menü kapandıktan sonraki 1 sn düğme yok sayılacak (sesi yanlışlıkla değiştirmemek için).
2. **Hareket azaltma / tercih:** yakınlaştırma yerine v4 davranışı kullanılacak: düğme odağı gezdirir, petek odağa doğru kayar, dokunma açar.
3. **Adlar, bütün stillerde aynı:** her bubble'ın altında 11–12 px tam ad (Battery, System, Colors) yazacak, kısaltma olmayacak.
   Kenardaki küçük bubble'larda ad yalnız odaklanınca görünecek. Uzak görünümde de odaktaki adın etiketi duracak.
4. **Menü düğmesi:** en az 44×44 dokunma alanı olacak, oynatma tuşlarından en az 12 px uzakta duracak, petek biçiminde olacak.
   Bekleyen her tür için ayrı küçük nokta yanacak (en çok 3, ≥ 8 px). Ses paneli çekme bölgesi düğmeyle örtüşmeyecek
   şekilde yeniden ayarlanacak.
5. **Kapatma:** ✕ 44 px olacak ve kenardan en az 24 px içeride duracak. Menü düğmesine yeniden dokunmak da kapatacak.
   Otomatik kapanmadan önce 1 sn kararma gösterilecek.
6. **"Buradasın":** menünün açıldığı sayfanın bubble'ında ince bir dış halka olacak. Yana kaydırırken sayfa adı 1 sn görünecek
   (sayfa noktalarının yerine).
7. **Rozetler:** yazı ≥ 11 px olacak. Sayı yalnız okunmamış mesaj için; Claude "!", düşük pil "9%". Home bubble'ında "♪ 62" yazacak.
8. **Stiller:** Hi-Fi tuşları sayfa rengini ışık olarak koruyacak. Her stilde yerleşim, boy, rozet ve davranış aynı kalacak;
   yalnız çizim, yazı tipi ve ad etiketi stilin kitinden gelecek.
9. Battery listesi en düşük pil üstte olacak şekilde sıralanacak.
10. UI-fit incelemesi (`ui-fit-reviewer`) zorunlu: 7 stil, en uzun adlar, uzak ve yakın görünüm.
