# 🧸 Çocuklar İçin Robotik ve Arduino Sözlüğü (Basit ve Eğlenceli!)

[🏠 Ana Sayfa](../README.md) | [🏅 Rozet Kartı](ROZET_VE_ILERLEME_KARTI.md) | [🧯 Kırmızı Yazı Çevirmeni](EKRAN_VE_HATA_MESAJLARI.md)

Kodlama öğrenirken karşına çıkan garip İngilizce kelimeleri **günlük hayattan örneklerle** tek bakışta anlaman için hazırlandı!

---

## Temel Yapı ve Akış

| Kelime | Günlük Hayattan Benzetme | Ne İşe Yarar? | İlk Ders |
| --- | --- | --- | --- |
| **`setup()`** | Sabah okula gitmeden önce çantanı hazırlamak | Kart açılınca **yalnızca 1 kere** çalışır; ayarlar burada yapılır. | Ders 01 |
| **`loop()`** | Saatin yelkovanının durmadan dönmesi | `setup()` bitince **sonsuza kadar** tekrar tekrar çalışır. | Ders 01 |
| **`{` ve `}`** | Kutu kapağını açmak ve kapatmak | Bir kod grubunun nerede başlayıp nerede bittiğini gösterir. | Ders 01 |
| **`;` (noktalı virgül)** | Cümle sonundaki nokta (`.`) | Arduino'ya "bu emir bitti" der; unutursan kızar! | Ders 01 |
| **`//` (yorum)** | Defterin kenarına çizdiğin küçük not | Arduino bu satırı **okumaz**, insanlar rahat anlasın diye yazılır. | Ders 01 |
| **`constexpr` / `const`** | Kalıcı etiketli yapıştırma | Program boyunca **hiç değişmeyecek** sayıları (ör. pin numarası) saklar. | Ders 01 |
| **Değişken (`int`, `bool`, `float`)** | Üzerinde isim yazan saklama kutusu | `int` tam sayı (`5`), `bool` evet/hayır (`true`/`false`), `float` virgüllü sayı (`24.5`) tutar. | Ders 01 |
| **`delay(ms)`** | "Bekle!" deyip donup kalmak | Verilen **milisaniye** boyunca bekler (`1000` = 1 saniye). Bu sürede butonlara bakamaz! | Ders 01 |
| **`millis()`** | Kartın kol saati | Kart açıldığından beri geçen süreyi sayar; **donmadan** zamanlama yapar! | Ders 03 |

## Elektrik, Pinler ve Sinyaller

| Kelime | Günlük Hayattan Benzetme | Ne İşe Yarar? | İlk Ders |
| --- | --- | --- | --- |
| **Pin (`D2`, `A0`...)** | Kartın bacakları / soket delikleri | LED, buton ve sensörlerin beyne (ATmega328P) bağlandığı noktalardır. | Ders 00 |
| **`5V` / `VCC`** | Su deposundaki musluk (enerji kaynağı) | Parçalara çalışma enerjisi (5 Volt) verir. | Ders 00 |
| **`GND` (Toprak)** | Suyun geri aktığı gider | Devrenin tamamlanması için enerjinin dönüş yoludur. | Ders 00 |
| **`HIGH` / `LOW`** | Işık anahtarını AÇMAK / KAPAMAK | `HIGH` = 5 V (açık / `1`), `LOW` = 0 V (kapalı / `0`). | Ders 01 |
| **`pinMode()`** | Kapıyı "giriş" mi "çıkış" mı diye etiketlemek | `OUTPUT` = emir verir (LED/buzzer), `INPUT` = bilgi okur (buton/sensör). | Ders 01 |
| **`INPUT_PULLUP`** | Kapıyı açık tutan yumuşak yay | Boşta duran butonu gürültüden korur; basınca `LOW (0)`, bırakınca `HIGH (1)` olur. | Ders 03 |
| **Dijital** | Sadece "EVET" veya "HAYIR" cevabı | Yalnızca iki değer bilir: `0` (LOW) ya da `1` (HIGH). | Ders 01 |
| **Analog (`analogRead`)** | Termometre ya da ses düğmesi | `0` ile `1023` arasında **1024 farklı** ara değeri ölçer! | Ders 04 |
| **ADC** | Cetvelle ölçen tercüman | Voltajı (`0–5 V`) Arduino'nun anlayacağı sayıya (`0–1023`) çevirir. | Ders 08 |
| **`PWM` (`analogWrite`)** | Göz kırpar gibi çok hızlı açıp kapatmak | `0–255` arası değerle LED'i kısık/parlak yakar veya fan hızını ayarlar. | Ders 07 |
| **Gerilim Bölücü** | Pastayı iki arkadaşın dirence göre paylaşması | Makey pad'lerde meyve/el dokunuşunu voltaj düşüşüyle algılarız. | Ders 04 |

## Akıllı Kodlama Teknikleri

| Kelime | Günlük Hayattan Benzetme | Ne İşe Yarar? | İlk Ders |
| --- | --- | --- | --- |
| **`if / else if / else`** | "Yağmur yağıyorsa şemsiye al, yoksa güneş gözlüğü!" | Şarta göre farklı kararlar vermeyi sağlar. | Ders 03 |
| **`for` döngüsü** | "10 kere zıpla!" | Bir işi belli sayıda otomatik tekrar ettirir. | Ders 01 |
| **`while` döngüsü** | "Yağmur dinene kadar içeride kal!" | Bir şart doğru kaldığı sürece tekrar eder. | Ders 13 |
| **Dizi (Array `[]`)** | Numaralı dolap sırası | Benzer bilgileri (ör. 4 buton pini, şarkı notaları) tek kutu grubunda toplar. | Ders 02 |
| **Fonksiyon (`void ...()`)** | Yemek tarifi | Tekrar kullanacağın adımlara isim verir, kodunu tertemiz yapar! | Ders 01 |
| **`enum` & Durum Makinesi** | Trafik lambası planı (Kırmızı → Sarı → Yeşil) | Karmaşık işleri düzenli adımlara/durumlara böler. | Ders 06 |
| **Debounce (Ark Önleme)** | Titrek düğme susturucusu | Bir kez basılan mekanik tuşun 10 kez sayılmasını önler (`25 ms` bekler). | Ders 03 |
| **Kenar Algılama** | Zil sesi gibi sadece *basıldığı anı* fark etmek | Parmağı basılı tutsan bile yalnızca **1 kere** işlem yapar. | Ders 07 |
| **`map()` & `constrain()`** | Sayı çevirici & güvenlik çiti | `0–1023`'ü `0–255`'e çevirir; `constrain` sınır dışına taşmasını engeller! | Ders 08 |
| **Histerezis** | Kararsızlığı önleyen iki çizgi | Alacakaranlıkta lambanın ya da `27 °C`'de fanın titremesini durdurur. | Ders 09 |
| **Ortalama / Medyan Filtre** | 3 arkadaşa sorup en mantıklıyı seçmek | Sensördeki anlık zıplamaları ve gürültüyü temizler. | Ders 10 / 16 |
| **Ölü Bölge (Deadzone)** | Joystick'in dinlenme yastığı | Kol ortadayken ufak kaymaları yok sayar, oyun karakteri kendi kendine yürümez. | Ders 15 |
| **`PROGMEM` & `F()`** | Küçük not defteri (2 KB) yerine büyük çanta (32 KB) | Yazıları ve resimleri **Flash** bellekte saklar, **RAM** dolup kart çökmez! | Ders 14 |
| **`EEPROM`** | Elektrik gitse bile silinmeyen günlük | Oyun rekorlarını kalıcı olarak saklar (`EEPROM.update()` ömrünü korur!). | Ders 15 |

## Donanım ve Modüller

| Kelime | Ne İşe Yarar? | İlk Ders |
| --- | --- | --- |
| **Buzzer (`tone`)** | Farklı hızlarda titreşerek nota ve alarm sesi çıkarır (`Hz` = saniyedeki titreşim). | Ders 02 |
| **WS2812B (NeoPixel)** | Tek kablodan **16 milyon renk** verebilen akıllı LED! | Ders 05 |
| **LDR (Işık Sensörü)** | Üzerine ışık düştükçe direnci değişen "ışık gözü". | Ders 09 |
| **LM35 (Sıcaklık Sensörü)** | Her `1 °C`'de `10 mV` voltaj artıran mini termometre. | Ders 10 |
| **Nokia 5110 (GLCD)** | `84 × 48` noktalı minik ekran (eski telefon ekranı gibi!). | Ders 10 / 14 |
| **HC-SR04 (Mesafe)** | Yarasa gibi ses dalgası yollayıp yankı süresinden uzaklık ölçer! | Ders 16 |
| **SG90 Servo** | `0°` ile `180°` arası tam istediğin açıya dönen akıllı motor. | Ders 17 |
| **Röle** | Küçük sinyalle daha güçlü bir devreyi "tık!" diye açıp kapatan anahtar. | Ders 18 |
| **Bluetooth (HC-06) & UART** | Telefonla kartın kablosuz mesajlaşmasını (`9600 baud`) sağlar! | Ders 19 |
