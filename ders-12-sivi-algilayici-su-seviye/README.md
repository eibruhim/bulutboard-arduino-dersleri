# Ders 12 — Sıvı Algılayıcı Bulutcuk ile Su Seviyesi ve Taşma Alarmı

[⬅️ Ders 11](../ders-11-toprak-nem-akilli-saksi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 13 ➡️](../ders-13-mikrofon-alkis-anahtari/README.md)

## 🎯 Dersin Amacı
**Port D (`A7`) analog girişini** kullanmayı, paralel bakır izli **sıvı seviye sensörünü** kalibre etmeyi ve **çok kademeli görsel + işitsel alarm** arayüzü geliştirmeyi öğrenmek.

## 🧩 Kullanılan Modüller
- **Sıvı Algılayıcı Bulutcuk**
- **Trafik Lambası Bulutcuk** (3× adreslenebilir LED)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Dahili Buzzer (`D2`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Sıvı Algılayıcı Bulutcuk** | **Port D (Sarı)** | `A7` *(Yalnızca analogRead!)* |
| **Trafik Lambası Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Sensörün alt yüzeyinde iç içe geçmiş paralel iletken şeritler bulunur.
- Su şeritlerin ne kadar yükseğine çıkarsa şeritler arasındaki iletkenlik o kadar artar ve `A7` pininden okunan ADC değeri yükselir (`kuru ≈ 0`, `tam daldırılı ≈ 500–700`).
- Nokia 5110 ekranda `dolulukH = map(yuzde, 0, 100, 0, 30)` ile deponun içi **aşağıdan yukarıya doğru** dolar!

> **⚠️ Güvenlik Notu:** Sensörün **yalnızca çizgili alt bölümünü** suya batırın! Üstteki soket ve elektronik parçaları kesinlikle ıslatmayın. Deney sonrası sensörü kurulayın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `TASMA!` alarmını `%85` yerine `%70` seviyesine çekin.
2. **Orta:** Su `%5`'in altına düştüğünde ("DEPODA SU KALMADI") farklı ve yavaş bir uyarı sesi ekleyin.
3. **Zor:** Saf su ve tuzlu su arasındaki ADC farkını ölçüp neden tuzlu suyun daha yüksek okuma verdiğini `README` notlarınıza ekleyin!

## 🔍 Kodun Adım Adım Açıklaması

- `siviOku()`: `Port D (A7)` üzerinden 10 örneklemelik ortalama okur.
- 5 seviyeli sınıflandırma (`BOS`, `DUSUK`, `ORTA`, `YUKSEK`, `TASMA!`) ile Trafik Lambası ve buzzer senkronize çalışır.
- Nokia 5110'da sol taraftaki depo dikdörtgeni `fillRect(6, 44 - dolulukH, 22, dolulukH, BLACK)` formülüyle **aşağıdan yukarıya** dolar.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-12-sivi-algilayici-su-seviye.ino](ders-12-sivi-algilayici-su-seviye.ino)

```cpp
/**
 * Ders 12 — Sıvı Algılayıcı Bulutcuk ile Su Seviyesi ve Taşma Alarmı
 *
 * Bir bardaktaki/depodaki suyun seviyesini ölçer, ekranda canlı olarak
 * dolan bir su deposu çizer ve taşma tehlikesinde alarm verir!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Trafik lambası LED sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_SIVI   = A7; // Sıvı algılayıcı pini (Port D = A7, sadece analog!)
constexpr uint8_t PIN_TRAFIK = 6; // Trafik lambası pini (Port E = D6)
constexpr uint8_t PIN_BUZZER = 2; // Taşma alarmı buzzer pini (2)

Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800); // 3'lü trafik lambasını tanıt

constexpr int SIVI_MAKS_ADC = 620; // Sensör suya tam batınca okunan en yüksek sayı

unsigned long sonAlarmMs = 0; // Son alarm sesinin zamanını tutar

int siviOku() { // 10 ölçümün ortalamasını alan fonksiyon
  long toplam = 0; // Toplam kutusu
  for (int i = 0; i < 10; i++) { // 10 kere ölçüm al
    toplam += analogRead(PIN_SIVI); // Her ölçümü toplama ekle
    delay(3); // 3 ms bekle
  } // for döngüsü biter
  return (int)(toplam / 10); // Ortalamayı döndür
} // siviOku() biter

void trafikGoster(bool krm, bool sri, bool ysl) { // Trafik lambasındaki 3 ışığı kontrol eden fonksiyon
  trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0); // Üst kırmızı
  trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0); // Orta sarı
  trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0); // Alt yeşil
  trafik.show(); // Renkleri lambaya gönder
} // trafikGoster() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  trafik.begin(); // Trafik lambasını başlat
  trafik.setBrightness(50); // Parlaklığı 50/255 yap
  trafikGoster(false, false, false); // Başta bütün lambalar kapalı

  Serial.println(F("Ders 12: Su Seviyesi ve Tasma Alarmi hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  int ham = siviOku(); // Ortalama sıvı sensörü sayısını oku
  int yuzde = constrain(map(ham, 40, SIVI_MAKS_ADC, 0, 100), 0, 100); // %0-100 su seviyesine çevir

  const char* durum = "BOS"; // Başlangıç durum etiketi
  bool flas = ((millis() / 250) % 2 == 0); // Çeyrek saniyede bir true/false değişen flaş anahtarı

  if (yuzde < 5) { // %5'ten azsa...
    durum = "BOS"; // "BOS"
    trafikGoster(false, false, false); // Bütün ışıklar kapalı
    noTone(PIN_BUZZER); // Alarm kapalı
  } else if (yuzde < 35) { // %5 - %34 arasıysa...
    durum = "DUSUK"; // "DUSUK"
    trafikGoster(false, false, true); // Sadece yeşil yanar
    noTone(PIN_BUZZER); // Alarm kapalı
  } else if (yuzde < 65) { // %35 - %64 arasıysa...
    durum = "ORTA"; // "ORTA"
    trafikGoster(false, true, true); // Yeşil + sarı yanar
    noTone(PIN_BUZZER); // Alarm kapalı
  } else if (yuzde < 85) { // %65 - %84 arasıysa...
    durum = "YUKSEK"; // "YUKSEK"
    trafikGoster(false, true, false); // Sadece sarı yanar (dikkat!)
    noTone(PIN_BUZZER); // Alarm kapalı
  } else { // %85 ve üstüyse taşma riski!
    durum = "TASMA!"; // "TASMA!"
    trafikGoster(flas, false, false); // Kırmızı ışık yanıp söner
    if (millis() - sonAlarmMs >= 500) { // Yarım saniyede bir alarm çal
      sonAlarmMs = millis(); // Zamanı güncelle
      tone(PIN_BUZZER, flas ? 1600 : 1100, 180); // İki farklı tonda siren sesi ver
    } // alarm zaman if bloğu biter
  } // seviye karar bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("SU DEPOSU")); // Başlık
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

  ekran.drawRect(4, 12, 26, 34, BLACK); // Sol tarafta boş su deposu kutusu çiz
  int dolulukH = map(yuzde, 0, 100, 0, 30); // Su yüzdesini kutu içi yüksekliğe çevir
  if (dolulukH > 0) { // Biraz su varsa...
    ekran.fillRect(6, 44 - dolulukH, 22, dolulukH, BLACK); // ...aşağıdan yukarıya doğru siyah doldur!
  } // if bloğu biter

  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(36, 13); // Deponun sağına geç
  ekran.print(yuzde); // Yüzde sayısını büyük yaz
  ekran.setTextSize(1); // Küçük yazı
  ekran.print(F("%")); // % işareti ekle

  ekran.setCursor(36, 31); // Alt satıra in
  ekran.print(durum); // Durum kelimesini yaz

  ekran.setCursor(36, 40); // En alt satır
  ekran.print(F("ADC:")); // Ham değer etiketi
  ekran.print(ham); // Ham ADC sayısını yaz
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("ADC=")); // Bilgisayara ADC etiketi
  Serial.print(ham); // Ham sayı
  Serial.print(F(" | Seviye=%")); // Seviye etiketi
  Serial.print(yuzde); // Yüzde
  Serial.print(F(" | Durum=")); // Durum etiketi
  Serial.println(durum); // Durum yazıp alt satıra geç

  delay(200); // 0.2 saniye bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `92` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <Adafruit_NeoPixel.h>` | Trafik lambası LED sürücüsü |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_SIVI   = A7;` | Sıvı algılayıcı pini (Port D = A7, sadece analog!) |
| `15` | `constexpr uint8_t PIN_TRAFIK = 6;` | Trafik lambası pini (Port E = D6) |
| `16` | `constexpr uint8_t PIN_BUZZER = 2;` | Taşma alarmı buzzer pini (2) |
| `18` | `Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800);` | 3'lü trafik lambasını tanıt |
| `20` | `constexpr int SIVI_MAKS_ADC = 620;` | Sensör suya tam batınca okunan en yüksek sayı |
| `22` | `unsigned long sonAlarmMs = 0;` | Son alarm sesinin zamanını tutar |
| `24` | `int siviOku() {` | 10 ölçümün ortalamasını alan fonksiyon |
| `25` | `long toplam = 0;` | Toplam kutusu |
| `26` | `for (int i = 0; i < 10; i++) {` | 10 kere ölçüm al |
| `27` | `toplam += analogRead(PIN_SIVI);` | Her ölçümü toplama ekle |
| `28` | `delay(3);` | 3 ms bekle |
| `29` | `}` | for döngüsü biter |
| `30` | `return (int)(toplam / 10);` | Ortalamayı döndür |
| `31` | `}` | siviOku() biter |
| `33` | `void trafikGoster(bool krm, bool sri, bool ysl) {` | Trafik lambasındaki 3 ışığı kontrol eden fonksiyon |
| `34` | `trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0);` | Üst kırmızı |
| `35` | `trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0);` | Orta sarı |
| `36` | `trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0);` | Alt yeşil |
| `37` | `trafik.show();` | Renkleri lambaya gönder |
| `38` | `}` | trafikGoster() biter |
| `40` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `41` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `42` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `44` | `ekran.begin();` | Ekranı başlat |
| `45` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `47` | `trafik.begin();` | Trafik lambasını başlat |
| `48` | `trafik.setBrightness(50);` | Parlaklığı 50/255 yap |
| `49` | `trafikGoster(false, false, false);` | Başta bütün lambalar kapalı |
| `51` | `Serial.println(F("Ders 12: Su Seviyesi ve Tasma Alarmi hazir!"));` | Açılış mesajı |
| `52` | `}` | setup() biter |
| `54` | `void loop() {` | Sürekli tekrar eder |
| `55` | `int ham = siviOku();` | Ortalama sıvı sensörü sayısını oku |
| `56` | `int yuzde = constrain(map(ham, 40, SIVI_MAKS_ADC, 0, 100), 0, 100);` | %0-100 su seviyesine çevir |
| `58` | `const char* durum = "BOS";` | Başlangıç durum etiketi |
| `59` | `bool flas = ((millis() / 250) % 2 == 0);` | Çeyrek saniyede bir true/false değişen flaş anahtarı |
| `61` | `if (yuzde < 5) {` | %5'ten azsa... |
| `62` | `durum = "BOS";` | "BOS" |
| `63` | `trafikGoster(false, false, false);` | Bütün ışıklar kapalı |
| `64` | `noTone(PIN_BUZZER);` | Alarm kapalı |
| `65` | `} else if (yuzde < 35) {` | %5 - %34 arasıysa... |
| `66` | `durum = "DUSUK";` | "DUSUK" |
| `67` | `trafikGoster(false, false, true);` | Sadece yeşil yanar |
| `68` | `noTone(PIN_BUZZER);` | Alarm kapalı |
| `69` | `} else if (yuzde < 65) {` | %35 - %64 arasıysa... |
| `70` | `durum = "ORTA";` | "ORTA" |
| `71` | `trafikGoster(false, true, true);` | Yeşil + sarı yanar |
| `72` | `noTone(PIN_BUZZER);` | Alarm kapalı |
| `73` | `} else if (yuzde < 85) {` | %65 - %84 arasıysa... |
| `74` | `durum = "YUKSEK";` | "YUKSEK" |
| `75` | `trafikGoster(false, true, false);` | Sadece sarı yanar (dikkat!) |
| `76` | `noTone(PIN_BUZZER);` | Alarm kapalı |
| `77` | `} else {` | %85 ve üstüyse taşma riski! |
| `78` | `durum = "TASMA!";` | "TASMA!" |
| `79` | `trafikGoster(flas, false, false);` | Kırmızı ışık yanıp söner |
| `80` | `if (millis() - sonAlarmMs >= 500) {` | Yarım saniyede bir alarm çal |
| `81` | `sonAlarmMs = millis();` | Zamanı güncelle |
| `82` | `tone(PIN_BUZZER, flas ? 1600 : 1100, 180);` | İki farklı tonda siren sesi ver |
| `83` | `}` | alarm zaman if bloğu biter |
| `84` | `}` | seviye karar bloğu biter |
| `86` | `ekran.clearDisplay();` | Ekranı temizle |
| `87` | `ekran.setTextSize(1);` | Küçük yazı |
| `88` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `89` | `ekran.print(F("SU DEPOSU"));` | Başlık |
| `90` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `92` | `ekran.drawRect(4, 12, 26, 34, BLACK);` | Sol tarafta boş su deposu kutusu çiz |
| `93` | `int dolulukH = map(yuzde, 0, 100, 0, 30);` | Su yüzdesini kutu içi yüksekliğe çevir |
| `94` | `if (dolulukH > 0) {` | Biraz su varsa... |
| `95` | `ekran.fillRect(6, 44 - dolulukH, 22, dolulukH, BLACK);` | ...aşağıdan yukarıya doğru siyah doldur! |
| `96` | `}` | if bloğu biter |
| `98` | `ekran.setTextSize(2);` | Büyük yazı |
| `99` | `ekran.setCursor(36, 13);` | Deponun sağına geç |
| `100` | `ekran.print(yuzde);` | Yüzde sayısını büyük yaz |
| `101` | `ekran.setTextSize(1);` | Küçük yazı |
| `102` | `ekran.print(F("%"));` | % işareti ekle |
| `104` | `ekran.setCursor(36, 31);` | Alt satıra in |
| `105` | `ekran.print(durum);` | Durum kelimesini yaz |
| `107` | `ekran.setCursor(36, 40);` | En alt satır |
| `108` | `ekran.print(F("ADC:"));` | Ham değer etiketi |
| `109` | `ekran.print(ham);` | Ham ADC sayısını yaz |
| `110` | `ekran.display();` | Çizimleri ekrana gönder |
| `112` | `Serial.print(F("ADC="));` | Bilgisayara ADC etiketi |
| `113` | `Serial.print(ham);` | Ham sayı |
| `114` | `Serial.print(F(" \| Seviye=%"));` | Seviye etiketi |
| `115` | `Serial.print(yuzde);` | Yüzde |
| `116` | `Serial.print(F(" \| Durum="));` | Durum etiketi |
| `117` | `Serial.println(durum);` | Durum yazıp alt satıra geç |
| `119` | `delay(200);` | 0.2 saniye bekle |
| `120` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 12: Su Seviyesi ve Tasma Alarmi hazir!
ADC=18 | Seviye=%0 | Durum=BOS
ADC=490 | Seviye=%77 | Durum=YUKSEK
ADC=610 | Seviye=%98 | Durum=TASMA!
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Su şeritleri ıslak kalırsa sudan çıkardıktan sonra da yüksek değer okuyabilir; peçeteyle kurulayın.
- **Sadece çizgili alt kısmı** suya batırın!

---

[⬅️ Ders 11](../ders-11-toprak-nem-akilli-saksi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 13 ➡️](../ders-13-mikrofon-alkis-anahtari/README.md)
