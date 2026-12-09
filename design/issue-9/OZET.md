# Issue #9 — Farklı tasarımlar · tasarım özeti

Kullanıcı Tur 1'den sonra şunu söyledi: "Daha fazla tasarım istiyorum, hepsini kurup sürekli değiştireceğim." Bu yüzden ürün
**tek kazanan** değil, bir **stil listesi**. Bütün stiller Theme sayfasındaki **Style** sekmesine girer ve 12 paletin hepsiyle çalışır.
Hangar'daki seçim, **ilk uygulanacak** stili belirler. Diğerleri aynı altyapının üstüne sırayla eklenir.

## Puanlar (akış puanı · görev ortalaması, 1–5; yalnız claude)

| Yön (cihazdaki adı) | Tur 1 | Tur 2 | Tur 2 görevleri T1–T6 | Engel |
|---|---|---|---|---|
| **v3 Manşet (Headline)** | 3 · 3.50 | **4 · 4.33** | 5 4 4 4 5 4 | 0 |
| v4 Bento | 4 · 3.67 | 4 · 3.83 | 4 4 3 4 4 4 | 0 |
| v1 Nokta Matris (Dot Matrix) | 3 · 3.33 | 4 · 3.67 | 4 4 3 3 4 4 | 0 |
| v5 Hi-Fi (Tur 2'de eklendi) | — | 3 · 3.67 | 4 3 3 4 4 4 | 0 |
| v2 Döner Skala (Tuner) | 3 · 3.67 | 3 · 3.50 | 4 4 3 4 3 3 | 0 |
| v6 Yörünge (Orbit, Tur 2'de eklendi) | — | 3 · 3.50 | 4 4 3 3 4 3 | 0 |

agy iki turda da kota hatası verdi (429, ~83 saat sonra sıfırlanıyor). agy hücreleri boş. Hiçbir yönde engel yok.
Araştırılan 13 adayın listesi ve elenme gerekçeleri `adaylar.md`'de. #7'de çizilen Gauge, Term ve Neon da sonradan bu listeye eklenebilir.

## Yönler
- **v3 Manşet:** Halka yok. Dev dar rakamlar, yatay çizgiler, yazı tuşlar ve tam genişlikte bir ses çubuğu var. Onay seçenekleri tam genişlikte satırlar. Her turda en okunur yön; T1 ve T5'te 5 aldı.
- **v4 Bento:** Ekran düz renkli karolara bölünüyor ve karo aynı zamanda dokunma hedefi. Tur 1'in tek 4'ünü aldı. Zayıf yanı iki dokunuşlu onay: "tap again" etiketi Allow'un yerini alıyor.
- **v1 Nokta Matris:** Yuvarlak nokta yazı tipi (Doto), yarım ton kapak bandı, iki sıra nokta ses göstergesi. Tur 1'de "Halo'ya fazla benziyor" eleştirisi alınca yerleşim değişti ve 3'ten 4'e çıktı. Karakteri en güçlü yön.
- **v5 Hi-Fi:** Cam pencerede 7 segment rakamlar, seviye merdivenleri, basılabilir tuşlar ve LED. Onaydaki seçim yalnız küçük bir LED ile belli oluyor. Merdiven sesi değil müzik seviyesini gösteriyor, bu da kafa karıştırıyor.
- **v2 Döner Skala:** Düğme çevrilince skala dönüyor, ibre sabit kalıyor. Sorunu şu: skala ses dışındaki sayfalarda başka bir şeyi ölçüyor ve ortadaki FPS ya da CPU sayısının skalası sanılıyor. Kavisli yazı için `lv_arclabel` gerekiyor.
- **v6 Yörünge:** Değerler yörüngede dönen gezegenler. Gezegenin konumu bir değer söylüyor ama ölçeği yok, o yüzden okunmuyor. Bazı dokunma hedefleri küçük. Yeni yazı tipi gerektirmiyor.

## Öneri: önce v3 Manşet, sonra sırayla diğerleri
Tur 2'nin en yüksek puanını aldı (4 · 4.33) ve engeli yok. Halo'dan en uzak çizim dili bu, ama okunurluktan ödün vermiyor.
Önerilen uygulama sırası: **Headline → Bento → Dot Matrix → Hi-Fi → Tuner → Orbit**. Her stil kendi `build_*` takımını getiriyor. Tuner ile Orbit aşağıdaki cilalardan sonra listeye girsin.

## Uygulamada yapılacak cila (Tur 2 bulguları)
1. **Bütün stillerde:** Onay katmanı Terminal'de açılsın; sıra Allow · Terminal · Deny. Araç adı mono yazılsın ve iki satıra kırılsın. Açıklama 3 satır gösterilsin, yukarı kaydırınca devamı gelsin; Inbox'ta odaktaki mesaj da 2–3 satır olsun. Bütün ikincil yazılar en az 13 px olsun. Host bağlantısı koparsa değerler soluklaşsın ve "offline" yazsın. Onay açıldığında 300 ms boyunca düğme yok sayılsın, ses çevirmek seçimi değiştirmesin.
2. **Headline:** PREV / PAUSE / NEXT satırı yukarı ve içe çekilsin, çünkü kenarda dokunma alanı daralıyor. Odak Deny'dayken çizimi tanımlansın. Sayılara birim eklensin.
3. **Bento:** Seçili karoda Allow etiketi kalsın. Onay "tap again" yerine basılı tutmayla ya da 0,5 sn gecikmeyle olsun. Mesaj rozeti kapak karosundan ayrı bir köşeye taşınsın.
4. **Dot Matrix:** Odak göstergesi Allow'un yeşilinden ayrı olsun (çerçeve ya da ok). Yarım ton kapak host'ta hazırlansın (cover yolu).
5. **Hi-Fi:** Merdiven ses değerine bağlansın; ses her yerde sarı olsun. Onayda seçili tuş dolgulu ve renkli çizilsin, LED tek başına yetmiyor.
6. **Tuner:** Ses dışındaki sayfalarda skala sayıları gizlensin, yalnız çentikler kalsın.
7. **Orbit:** Her gezegenin yanında etiket ve değer olsun, dokunma hedefleri en az 44 px olsun.

## Ekrana sığma düzeltmesi (Tur 2'den sonra)
Kullanıcı "bazı arayüzler ekrana tam sığmıyor" dedi. Bunun üzerine `tools/fitcheck.py` yazıldı: her yüzü headless Chrome'da ölçer ve şunları raporlar:
- **OUT:** yazı güvenli dairenin dışında (r = 174)
- **TAP:** tuş ya da karo çerçeveye giriyor
- **OVER:** iki yazı üst üste biniyor
- **WRAP:** tek satır olması gereken yazı kırılıyor
- **SPILL / TIGHT:** yazı içinde durduğu kutudan taşıyor ya da kenara 3 px'ten yakın
- **CLIP:** yazı üç noktasız kesiliyor

İlk ölçümde 84 sorun çıktı, gözle bakınca 2 kırılma daha bulundu. Hepsi düzeltildi; 24 ekranın hepsi **0 sorun**:
- **Manşet:** PREV / PAUSE / NEXT satırı yukarı ve içe alındı. Oyundaki büyük FPS rakamı küçültüldü ve içe alındı. Onay satırları ve "CLAUDE ASKS" bandı tek satıra sığıyor; proje adı ayrı satırda.
- **Bento:** Üst sıradaki karolar kenardan içe alındı. System karoları küçüldü. Onay karoları daraldı.
- **Döner Skala:** İbre hapı çerçeveden aşağı indi ve kapsül oldu. Onaydaki kavisli seçenekler daha içteki bir yaya taşındı. Hapın yanındaki skala sayıları gizlendi.
- **Hi-Fi, Nokta Matris, Döner Skala:** Alt ipucu satırları kısaldı ve yukarı alındı.
- **Yörünge:** Oyunda mesaj gezegeni CPU/GPU/RAM gezegenlerinden ayrıldı.
- **Bütün stiller:** "applied" şeridi güvenli alanda ve tek satır.

Uygulamada her stil `ui-fit-reviewer` ile yine denetlenmeli. `fitcheck.py` maketler için; cihazdaki ölçüm `scripts/ui-fit-snap.sh` ile yapılır.

## Uygulama notları
- **Altyapı:** NVS'te `style_id` tutulsun. Stil değişince ekran nesneleri silinsin, ardından `build_home/system/inbox/claude/game/idle` o stilin fonksiyon tablosundan yeniden çağrılsın; bu #7'deki yeniden başlatmasız palet geçişinin aynısı. `style_t` yapısı her sayfa için bir build fonksiyonu ve stilin yazı tiplerini tutsun. Halo bugünkü kod olarak kalsın.
- **Yazı tipleri (flash):** Headline'ın Barlow Condensed rakamları ~120 KB. Bento'nun Nunito'su ~80 KB, Dot Matrix'in Doto ve Space Mono'su ~110 KB, Hi-Fi'ın VT323'ü ~60 KB, Tuner'ın Space Grotesk'i ~70 KB; Orbit Montserrat kullandığı için 0. Büyük rakam yazı tiplerinde yalnız `0-9 : %` glifleri olsun. Uzun yazılar için Latin Extended-A gerekiyor (Türkçe harfler). Hi-Fi'ın 7 segment rakamları yazı tipi değil, çizim (`lv_obj` dikdörtgenleri).
- **Style sekmesi:** Theme sayfasına Colors | Style hapları eklensin. Çevirmek stili değiştirsin, ortada canlı mini önizleme olsun. Düğme durunca #7'deki tam ekran önizleme açılsın. Apply sonrası 2 sn'lik üst şerit gösterilsin.
- **UI fit:** Her stil yeni ekran içeriği demek. Her stil için `ui-fit-reviewer` çalıştırılsın ve `tools/ui-fit/` fikstürleri (uzun araç adı, uzun şarkı adı, system-worst) her stilde render edilsin.
