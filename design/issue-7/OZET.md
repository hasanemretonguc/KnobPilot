# Issue #7 — Temalar · tasarım özeti

## Puanlar (akış puanı · görev ortalaması, 1–5)

| Yön | Tur 1 claude | Tur 1 agy | Tur 2 claude | Tur 2 agy | Tur 3 claude | Tur 3 agy | Engel (T1 → T2 → T3) |
|---|---|---|---|---|---|---|---|
| **v1 Kartela** | 3 · 3.33 | 3 · 3.00 | 4 · 3.67 | 3 · 3.17 | **4 · 3.83** | — (kota) | 2 → 0 → 0 |
| v2 Stil + renk | 3 · 3.17 | 3 · 2.83 | 3 · 3.83 | — (kota) | — | — | 3 → 0 |
| v3 Dünyalar | 2 · 2.50 | — (kota) | elendi | — | — | — | 0 |
| v4 Sistem aynası | 3 · 2.83 | — (kota) | elendi | — | — | — | 1 |

agy, Tur 1'de v3 ve v4 için, Tur 2'de v2 için, Tur 3'te v1 için kota hatası verdi (429, ~96 saat sonra sıfırlanıyor). Bu hücreler boş.
Tur 3 yalnız v1 için bir düzeltme turuydu. Görev puanları (claude): T1 4, T2 3, T3 4, T4 4, T5 4, T6 4. Bulgular: 5 önemli, 11 küçük, 3 soru, engel yok.

### Tur 3'te v1'de değişenler (Tur 2 bulgularından)
- **Tek ad:** “Follow system”, “pinned” ve “ignored” kalktı. Sistemi izlemenin adı artık yalnız **Auto**. Elle seçilen tema “manual” diye geçiyor.
- **Tam ekran önizleme:** Düğme durunca 0,6 sn sonra önizleme 1:1 açılıyor. Üstte küçük bir ad çipi, altta Cancel / Apply var. Theme sayfası çevirirken sayfanın tamamını odaktaki paletle çiziyor.
- **Görünür Cancel:** Theme sayfasında ve önizlemede Cancel duruyor. Soldaki “‹” kalktı.
- Auto odaktayken hedef tema yazıyor (“Auto uses Omarchy: Gruvbox”). Swatch'larda sayaç var (4/13).
- **Home'da giriş ipucu:** Sayfa noktalarının başında dört renkli palet diski var.
- **Manual'deyken kart:** Omarchy değişince 6 sn kart çıkıyor, üstünde “Use Auto” eylemi var (T4 = 1 tık). Oyun sürerken kart yerine üstte ince bir şerit çıkıyor.
- Uyku yüzünde sarı “vol 62%” ve dolgulu mavi rozet var, ikisi de 16 px. Inbox'ta kartlar sayfadan açık ve ince çizgili. Oyun ekranında durgun ses yayı daha belirgin, oyun adı daha açık. Temanın rengi oyun ekranında yarıları ayıran çizgide görünüyor.
- `gorevler.md`: T2, Home'dan sayılınca 4 tık (Tur 2'de 3 yazıyordu).

## Yönler
- **v1 Kartela:** Tema yalnız renk paleti. Home'un solunda bir Theme sayfası var: üst yayda renkler, çevirirken sayfanın tamamı o paletle çiziliyor, düğme durunca tam ekran önizleme açılıyor, altta Cancel / Apply. Tek kavram var: Auto ya da manual. Bugünkü palet altyapısına en yakın yön. Üç turda da en yüksek akış puanını aldı.
- **v2 Stil + renk:** Stil (Halo/Gauge/Term) ve renk ayrı seçiliyor, üst kenardaki tutamaktan çekilen hızlı panelde. "Bir sürü tasarım" isteğini en iyi karşılayan yön bu. Görev ortalaması yüksek, ama Auto'nun durumu belirsiz, Done ile anlık Auto farklı onay mantığı izliyor, panel önizlenecek üst yarıyı kapatıyor ve tutamak ile Perde'nin "sayfalara" hareketi birbirine çok yakın. Ayrıca her stil her sayfanın ayrıca çizilmesi demek.
- **v3 Dünyalar:** Neon, Medallion ve Tabletop dünyaları açılış animasyonlarıyla uyumlu ve en gösterişli yön. Ama renk seçimi gizli bir basılı tutmaya ve adsız küçük noktalara bağlı. Tur 1'de elendi.
- **v4 Sistem aynası:** Düğmede seçici yok, renkler birebir yansıtılıyor. T1 düğmeden yapılamıyor (engel). Matte Black'te ses, oyun ve kötü FPS aynı kırmızıya düşüyor. Tur 1'de elendi. Duvar kâğıdını uyku yüzüne taşıma fikri ileride eklenebilir.

## Öneri: v1 Kartela
Akış puanı en yüksek yön (Tur 3'te claude 4 · 3.83; Tur 2'de agy 3) ve engeli yok. Mevcut `theme` mesajı ve palet yapısının doğal devamı. Omarchy uyumu, Auto ile elle seçim arasındaki ayrımı açıkça gösteriyor.
v2'nin **Style** ekseni ileride ayrı bir iş olarak v1'in Theme sayfasına ikinci bir satır olarak eklenebilir. Bu, issue'daki "bir sürü tasarım" isteğinin ikinci adımı olur.

## Uygulamada yapılacak cila (Tur 3 bulgularından)
1. **Kazara giriş (önemli):** Theme sayfası Home'un hemen yanında. Ses açmak isterken yanlışlıkla bu sayfaya geçen kişi düğmeyi çevirince tam ekran önizleme açılıyor. Theme sayfasında çevirme yalnız odağı kaydırsın; tam önizleme otomatik açılmasın, önizlemeye dokunarak girilsin.
2. **Önizleme belli olsun (önemli):** Önizlemenin çevresine ince kesik bir çerçeve çizilsin. Çipte “Preview · Catppuccin” yazsın; Home ya da Game bilgisi ayrı ve açık olsun (çipteki “↕ Home” gidilecek yer mi, bulunulan yer mi, belli değil). Home/Game geçişi parmak yukarı/aşağı yerine iki hapla olsun, çünkü Home'da parmak yukarı müzik kuyruğunu açıyor. Önizlemede çevirme bir sonraki temaya geçsin.
3. **Terim (önemli):** Kartlarda ve “Now:” satırında yalnız **Auto** ve **Manual** geçsin. “Auto off”, “from Omarchy” ve “uses Omarchy” tek kalıba insin, ör. “Auto · Omarchy: Gruvbox” ve “Manual · Catppuccin”.
4. **“Use Auto” kartı (önemli):** Kart pause tuşunun üstüne biniyor. Kart üst yarıya, saatle ses sayısının arasına taşınsın; 3 sn'lik Omarchy kartı da şarkı adını örtmesin.
5. **Giriş ipucu (önemli):** Palet diski tek başına yetmiyor. İlk açılışta ve Home'da ilk sağa kaydırma denemesinde kısa bir “Themes” etiketi gösterilsin.
6. Önizlemedeki Cancel / Apply ses etiketini örtüyor. Düğmeler 2 sn sonra soluklaşsın ya da daha ince bir hap satırına insin. Mini önizlemede yazılar kaldırılsın, yalnız renk alanları ve büyük ses sayısı kalsın.
7. **Oyun ekranı:** Ayırıcı çizgideki tema rengi bir anlam rengine yakınsa (Matte Black'te turuncu ses rengine yakın) çizgi nötr griye düşsün. Yük çubuğu etiketleri en az 13 px olsun. Durgun ses yayı da aynı sarı tonda kalsın, fark yalnız kalınlıkla verilsin. Oyundaki tema şeridinde yalnız ad yazsın (“Gruvbox”).
8. **Açık tema:** Inbox'taki kaynak satırları (“Discord · #raid”) koyulaştırılsın (≥ 4.5:1). Home'da temanın açık yüzeyi transport tuşlarında görünsün. Theme sayfasında açık temaların satırına “sleep face dark” yazılsın.
9. T4 ekranında etkin tema adı başlıkta da yazsın (“Now: Catppuccin · manual”), yalnız küçük ✓ ile kalmasın.
10. **Çizilmemiş durumlar:** Host bağlı değilken Auto ne gösterecek (“Auto · host offline, last: Gruvbox”)? Omarchy teması gömülü 12 tema arasında yoksa ne olacak (host paleti gönderir; satırda “Auto · Omarchy: <ad>”)?
11. Tur 2'den kalan, hâlâ geçerli olanlar: Anlam renkleri host'ta (`theme.py`) düzeltilsin; palete `game`, `mail`, `bar` anahtarları eklensin; açık temada `dim` en az 4.5:1 olsun. Açık temada uyku yüzü temanın koyu eşine geçsin.

## Uygulama notları
- **Yeniden başlatmasız tema:** Bugün palet değişince çip yeniden başlıyor. Theme sayfası ve canlı önizleme bunu kaldırmayı gerektiriyor. UI yeniden kurulsun (ekran nesneleri silinip `build_*` yeniden çağrılsın) ve 0,4 sn karartma yapılsın. Tam önizleme gerçek Home/Game ekranının kendisi; aynı build fonksiyonları aday paletle çağrılır, üstüne ad çipi ve Cancel / Apply katmanı eklenir. Theme sayfasındaki küçük önizleme basitleştirilmiş bir kartela olabilir.
- **Gömülü temalar:** 12 Omarchy paleti firmware'de sabit tablo olarak tutulsun (~13×4 bayt her biri). Host bağlı değilken de seçilebilsin. Seçim NVS'te kalsın: `theme_mode` (auto/manual) + `theme_id`.
- **Protokol:** `{"t":"theme",...}` Auto'dayken aynı kalır. Manual'de düğme host'a `{"t":"theme_mode","auto":false,"id":"catppuccin"}` göndersin ki host gereksiz yere palet yollamasın. Omarchy değiştiğinde host yine adı göndersin (`name`), düğme “Not applied” kartını gösterebilsin.
- Sayfa sırasına Home'un soluna yeni bir tile eklenir (`PG_THEME`). Sayfa noktaları 7 olur, ilk nokta simge.
- UI değişikliği olduğu için uygulamada `ui-fit-reviewer` zorunlu. Uzun tema adlarının (Catppuccin Latte, Flexoki Light) ve "now: …" satırının en kötü durumları test edilsin.
