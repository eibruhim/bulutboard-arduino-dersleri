# Ders 10 — Sıcaklık Bulutcuk (LM35) ile Dijital Termometre

[⬅️ Ders 09](../ders-09-isik-sensoru-akilli-sokak/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 11 ➡️](../ders-11-toprak-nem-akilli-saksi/README.md)

## 🎯 Dersin Amacı
**LM35** hassas analog sıcaklık sensörünün formülünü, **32 örneklemelik ortalama (oversampling)** ile gürültü azaltmayı ve **Nokia 5110 Grafik LCD** ekranı `Adafruit_GFX` + `Adafruit_PCD8544` ile ilk kez kullanmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Sıcaklık Bulutcuk (LM35)**
- **Nokia 5110 Grafik LCD** (dahili, `D8–D12`)
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Dahili Buzzer (`D2`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Sıcaklık Bulutcuk (LM35)** | **Port B (Mavi)** | `A6` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |
| Nokia 5110 LCD | Dahili | `8=CLK, 9=DIN, 10=DC, 12=CE, 11=RST` |

## 💡 Çalışma Mantığı
- **LM35** her **1 °C** artışta çıkış voltajını **10 mV** artırır: `0 °C = 0 mV`, `25 °C = 250 mV`, `35 °C = 350 mV`.
- Arduino `5000 mV / 1024 ≈ 4.88 mV` çözünürlükle okur:
  ```cpp
/**
 * Ders 10 — Sıcaklık Bulutcuk (LM35) ile Dijital Termometre
 *
 * Oda sıcaklığını °C olarak ölçer, Nokia 5110 ekranda büyük sayıyla
 * gösterir ve Rengarenk halkayı sıcaklığa göre renklendirir!
 */

#include <Adafruit_GFX.h> // Ekrana şekil ve yazı çizen yardımcı kütüphane
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücü kütüphanesi
#include <Adafruit_NeoPixel.h> // Rengarenk halkayı yöneten kütüphane

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_LM35      = A6; // LM35 sıcaklık sensörü pini (Port B = A6)
constexpr uint8_t PIN_RENGARENK = 6; // Rengarenk halka pini (Port E = D6)
constexpr uint8_t PIN_BUZZER    = 2; // Yüksek sıcaklık alarmı için buzzer (2)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li Rengarenk halkayı tanıt

constexpr float ALARM_ESIGI_C   = 32.0f; // 32 derece ve üstünde alarm çalsın!
constexpr uint8_t ORNEK_SAYISI  = 32; // Titremesiz ölçüm için 32 kez ölçüp ortalama al

float minSicaklik = 999.0f; // En düşük sıcaklığı yakalamak için başta çok büyük sayı koy
float maxSicaklik = -999.0f; // En yüksek sıcaklığı yakalamak için başta çok küçük sayı koy
unsigned long sonAlarmMs = 0; // Son alarm sesinin çaldığı an

float sicaklikOkuC() { // LM35'ten ortalama °C sıcaklık okuyan fonksiyon
  long toplam = 0; // 32 ölçümün toplamını tutar
  (void)analogRead(PIN_LM35); // İlk okumayı at (sensör kanalı yeni seçilince oturması için)
  for (uint8_t i = 0; i < ORNEK_SAYISI; i++) { // 32 kere ölçüm yap
    toplam += analogRead(PIN_LM35); // Ölçülen sayıyı toplama ekle
    delay(2); // Ölçümler arasında 2 ms bekle
  } // for döngüsü biter
  float ortalamaAdc = (float)toplam / ORNEK_SAYISI; // Toplamı 32'ye bölerek ortalama bul
  float voltajMv = (ortalamaAdc * 5000.0f) / 1024.0f; // Ortalama sayıyı milivolt'a (mV) çevir
  return voltajMv / 10.0f; // LM35 her 1°C'de 10 mV verir -> 10'a bölünce derece olur!
} // sicaklikOkuC() biter

void renkAyarla(uint8_t r, uint8_t g, uint8_t b) { // Halkanın 4 LED'ini tek renge boyayan fonksiyon
  uint32_t renk = halka.Color(r, g, b); // Kırmızı, Yeşil, Mavi değerlerini tek renge paketle
  for (uint8_t i = 0; i < 4; i++) { // 4 LED için dön
    halka.setPixelColor(i, renk); // Rengi LED'e ata
  } // for döngüsü biter
  halka.show(); // Rengi halkaya gönder
} // renkAyarla() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Nokia 5110 ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextColor(BLACK); // Yazıyı siyah yap
  ekran.setCursor(9, 16); // Yazı başlangıç noktasını ayarla
  ekran.println(F("LM35 TERMO.")); // Açılış başlığını yaz
  ekran.display(); // Ekranda göster

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(35); // Parlaklığı 35/255 yap
  halka.clear(); // Halka hafızasını temizle
  halka.show(); // Halkayı kapat
  delay(800); // Açılış yazısı 0.8 sn görünsün
} // setup() biter

void loop() { // Sürekli tekrar eder
  float sicaklikC = sicaklikOkuC(); // Güncel sıcaklığı ölç

  if (sicaklikC < minSicaklik) minSicaklik = sicaklikC; // Yeni rekor soğuksa kaydet
  if (sicaklikC > maxSicaklik) maxSicaklik = sicaklikC; // Yeni rekor sıcaksa kaydet

  const char* durumMetin = "IDEAL"; // Başlangıç durum yazısı
  if (sicaklikC < 20.0f) { // 20 derecenin altındaysa...
    renkAyarla(0, 80, 255); // ...halkayı soğuk mavi yap
    durumMetin = "SOGUK"; // Durumu "SOGUK" yaz
  } else if (sicaklikC < 27.0f) { // 20 ile 27 derece arasındaysa...
    renkAyarla(0, 220, 40); // ...halkayı ferah yeşil yap
    durumMetin = "IDEAL"; // Durumu "IDEAL" yaz
  } else if (sicaklikC < ALARM_ESIGI_C) { // 27 ile 32 derece arasındaysa...
    renkAyarla(255, 160, 0); // ...halkayı ılık sarı yap
    durumMetin = "ILIK"; // Durumu "ILIK" yaz
  } else { // 32 derece veya daha sıcaksa...
    renkAyarla(255, 0, 0); // ...halkayı kırmızı yap!
    durumMetin = "SICAK!"; // Durumu "SICAK!" yaz
    if (millis() - sonAlarmMs >= 1000) { // Saniyede en fazla 1 kere bip çal
      sonAlarmMs = millis(); // Son alarm zamanını güncelle
      tone(PIN_BUZZER, 1400, 120); // Tiz kısa uyarı sesi ver
    } // alarm zaman if bloğu biter
  } // sıcaklık karar bloğu biter

  ekran.clearDisplay(); // Ekranı yeni çizim için temizle
  ekran.setTextSize(1); // Küçük yazı boyutu
  ekran.setCursor(0, 0); // En sol üst köşe
  ekran.print(F("ISI: ")); // Üst başlığı yaz
  ekran.print(durumMetin); // Yanına durumu yaz (SOGUK/IDEAL/ILIK/SICAK!)
  ekran.drawFastHLine(0, 9, 84, BLACK); // Başlık altına çizgi çek

  ekran.setTextSize(2); // Büyük yazı boyutu
  ekran.setCursor(6, 13); // Ortaya yakın konumlan
  ekran.print(sicaklikC, 1); // Sıcaklığı virgülden sonra 1 basamakla yaz
  ekran.setTextSize(1); // Tekrar küçük boyuta dön
  ekran.print(F("C")); // Derece simgesi yerine C harfi yaz

  int barGenislik = constrain(map((int)(sicaklikC * 10), 100, 450, 0, 78), 0, 78); // 10-45°C'yi çubuk genişliğine çevir
  ekran.drawRect(2, 31, 80, 7, BLACK); // Boş çubuk çerçevesini çiz
  ekran.fillRect(3, 32, barGenislik, 5, BLACK); // Sıcaklık kadar içini siyah doldur

  ekran.setCursor(0, 40); // Alt satır sol
  ekran.print(F("Mn:")); // Minimum etiketi
  ekran.print(minSicaklik, 0); // En düşük sıcaklığı tam sayı yaz
  ekran.setCursor(44, 40); // Alt satır sağ
  ekran.print(F("Mx:")); // Maksimum etiketi
  ekran.print(maxSicaklik, 0); // En yüksek sıcaklığı tam sayı yaz
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("Sicaklik: ")); // Bilgisayara sıcaklık etiketini yaz
  Serial.print(sicaklikC, 1); // Sıcaklık değerini yaz
  Serial.print(F(" C | Min=")); // Min etiketini yaz
  Serial.print(minSicaklik, 1); // Min değerini yaz
  Serial.print(F(" | Max=")); // Max etiketini yaz
  Serial.println(maxSicaklik, 1); // Max değerini yazıp alt satıra geç

  delay(400); // Bir sonraki ölçüm için 0.4 saniye bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `98` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Ekrana şekil ve yazı çizen yardımcı kütüphane |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücü kütüphanesi |
| `10` | `#include <Adafruit_NeoPixel.h>` | Rengarenk halkayı yöneten kütüphane |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_LM35      = A6;` | LM35 sıcaklık sensörü pini (Port B = A6) |
| `15` | `constexpr uint8_t PIN_RENGARENK = 6;` | Rengarenk halka pini (Port E = D6) |
| `16` | `constexpr uint8_t PIN_BUZZER    = 2;` | Yüksek sıcaklık alarmı için buzzer (2) |
| `18` | `Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);` | 4 LED'li Rengarenk halkayı tanıt |
| `20` | `constexpr float ALARM_ESIGI_C   = 32.0f;` | 32 derece ve üstünde alarm çalsın! |
| `21` | `constexpr uint8_t ORNEK_SAYISI  = 32;` | Titremesiz ölçüm için 32 kez ölçüp ortalama al |
| `23` | `float minSicaklik = 999.0f;` | En düşük sıcaklığı yakalamak için başta çok büyük sayı koy |
| `24` | `float maxSicaklik = -999.0f;` | En yüksek sıcaklığı yakalamak için başta çok küçük sayı koy |
| `25` | `unsigned long sonAlarmMs = 0;` | Son alarm sesinin çaldığı an |
| `27` | `float sicaklikOkuC() {` | LM35'ten ortalama °C sıcaklık okuyan fonksiyon |
| `28` | `long toplam = 0;` | 32 ölçümün toplamını tutar |
| `29` | `(void)analogRead(PIN_LM35);` | İlk okumayı at (sensör kanalı yeni seçilince oturması için) |
| `30` | `for (uint8_t i = 0; i < ORNEK_SAYISI; i++) {` | 32 kere ölçüm yap |
| `31` | `toplam += analogRead(PIN_LM35);` | Ölçülen sayıyı toplama ekle |
| `32` | `delay(2);` | Ölçümler arasında 2 ms bekle |
| `33` | `}` | for döngüsü biter |
| `34` | `float ortalamaAdc = (float)toplam / ORNEK_SAYISI;` | Toplamı 32'ye bölerek ortalama bul |
| `35` | `float voltajMv = (ortalamaAdc * 5000.0f) / 1024.0f;` | Ortalama sayıyı milivolt'a (mV) çevir |
| `36` | `return voltajMv / 10.0f;` | LM35 her 1°C'de 10 mV verir -> 10'a bölünce derece olur! |
| `37` | `}` | sicaklikOkuC() biter |
| `39` | `void renkAyarla(uint8_t r, uint8_t g, uint8_t b) {` | Halkanın 4 LED'ini tek renge boyayan fonksiyon |
| `40` | `uint32_t renk = halka.Color(r, g, b);` | Kırmızı, Yeşil, Mavi değerlerini tek renge paketle |
| `41` | `for (uint8_t i = 0; i < 4; i++) {` | 4 LED için dön |
| `42` | `halka.setPixelColor(i, renk);` | Rengi LED'e ata |
| `43` | `}` | for döngüsü biter |
| `44` | `halka.show();` | Rengi halkaya gönder |
| `45` | `}` | renkAyarla() biter |
| `47` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `48` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `49` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `51` | `ekran.begin();` | Nokia 5110 ekranı başlat |
| `52` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `53` | `ekran.clearDisplay();` | Ekranı temizle |
| `54` | `ekran.setTextColor(BLACK);` | Yazıyı siyah yap |
| `55` | `ekran.setCursor(9, 16);` | Yazı başlangıç noktasını ayarla |
| `56` | `ekran.println(F("LM35 TERMO."));` | Açılış başlığını yaz |
| `57` | `ekran.display();` | Ekranda göster |
| `59` | `halka.begin();` | Rengarenk halkayı başlat |
| `60` | `halka.setBrightness(35);` | Parlaklığı 35/255 yap |
| `61` | `halka.clear();` | Halka hafızasını temizle |
| `62` | `halka.show();` | Halkayı kapat |
| `63` | `delay(800);` | Açılış yazısı 0.8 sn görünsün |
| `64` | `}` | setup() biter |
| `66` | `void loop() {` | Sürekli tekrar eder |
| `67` | `float sicaklikC = sicaklikOkuC();` | Güncel sıcaklığı ölç |
| `69` | `if (sicaklikC < minSicaklik) minSicaklik = sicaklikC;` | Yeni rekor soğuksa kaydet |
| `70` | `if (sicaklikC > maxSicaklik) maxSicaklik = sicaklikC;` | Yeni rekor sıcaksa kaydet |
| `72` | `const char* durumMetin = "IDEAL";` | Başlangıç durum yazısı |
| `73` | `if (sicaklikC < 20.0f) {` | 20 derecenin altındaysa... |
| `74` | `renkAyarla(0, 80, 255);` | ...halkayı soğuk mavi yap |
| `75` | `durumMetin = "SOGUK";` | Durumu "SOGUK" yaz |
| `76` | `} else if (sicaklikC < 27.0f) {` | 20 ile 27 derece arasındaysa... |
| `77` | `renkAyarla(0, 220, 40);` | ...halkayı ferah yeşil yap |
| `78` | `durumMetin = "IDEAL";` | Durumu "IDEAL" yaz |
| `79` | `} else if (sicaklikC < ALARM_ESIGI_C) {` | 27 ile 32 derece arasındaysa... |
| `80` | `renkAyarla(255, 160, 0);` | ...halkayı ılık sarı yap |
| `81` | `durumMetin = "ILIK";` | Durumu "ILIK" yaz |
| `82` | `} else {` | 32 derece veya daha sıcaksa... |
| `83` | `renkAyarla(255, 0, 0);` | ...halkayı kırmızı yap! |
| `84` | `durumMetin = "SICAK!";` | Durumu "SICAK!" yaz |
| `85` | `if (millis() - sonAlarmMs >= 1000) {` | Saniyede en fazla 1 kere bip çal |
| `86` | `sonAlarmMs = millis();` | Son alarm zamanını güncelle |
| `87` | `tone(PIN_BUZZER, 1400, 120);` | Tiz kısa uyarı sesi ver |
| `88` | `}` | alarm zaman if bloğu biter |
| `89` | `}` | sıcaklık karar bloğu biter |
| `91` | `ekran.clearDisplay();` | Ekranı yeni çizim için temizle |
| `92` | `ekran.setTextSize(1);` | Küçük yazı boyutu |
| `93` | `ekran.setCursor(0, 0);` | En sol üst köşe |
| `94` | `ekran.print(F("ISI: "));` | Üst başlığı yaz |
| `95` | `ekran.print(durumMetin);` | Yanına durumu yaz (SOGUK/IDEAL/ILIK/SICAK!) |
| `96` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Başlık altına çizgi çek |
| `98` | `ekran.setTextSize(2);` | Büyük yazı boyutu |
| `99` | `ekran.setCursor(6, 13);` | Ortaya yakın konumlan |
| `100` | `ekran.print(sicaklikC, 1);` | Sıcaklığı virgülden sonra 1 basamakla yaz |
| `101` | `ekran.setTextSize(1);` | Tekrar küçük boyuta dön |
| `102` | `ekran.print(F("C"));` | Derece simgesi yerine C harfi yaz |
| `104` | `int barGenislik = constrain(map((int)(sicaklikC * 10), 100, 450, 0, 78), 0, 78);` | 10-45°C'yi çubuk genişliğine çevir |
| `105` | `ekran.drawRect(2, 31, 80, 7, BLACK);` | Boş çubuk çerçevesini çiz |
| `106` | `ekran.fillRect(3, 32, barGenislik, 5, BLACK);` | Sıcaklık kadar içini siyah doldur |
| `108` | `ekran.setCursor(0, 40);` | Alt satır sol |
| `109` | `ekran.print(F("Mn:"));` | Minimum etiketi |
| `110` | `ekran.print(minSicaklik, 0);` | En düşük sıcaklığı tam sayı yaz |
| `111` | `ekran.setCursor(44, 40);` | Alt satır sağ |
| `112` | `ekran.print(F("Mx:"));` | Maksimum etiketi |
| `113` | `ekran.print(maxSicaklik, 0);` | En yüksek sıcaklığı tam sayı yaz |
| `114` | `ekran.display();` | Çizimleri ekrana gönder |
| `116` | `Serial.print(F("Sicaklik: "));` | Bilgisayara sıcaklık etiketini yaz |
| `117` | `Serial.print(sicaklikC, 1);` | Sıcaklık değerini yaz |
| `118` | `Serial.print(F(" C \| Min="));` | Min etiketini yaz |
| `119` | `Serial.print(minSicaklik, 1);` | Min değerini yaz |
| `120` | `Serial.print(F(" \| Max="));` | Max etiketini yaz |
| `121` | `Serial.println(maxSicaklik, 1);` | Max değerini yazıp alt satıra geç |
| `123` | `delay(400);` | Bir sonraki ölçüm için 0.4 saniye bekle |
| `124` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!cpp
/**
 * Ders 10 — Sıcaklık Bulutcuk (LM35) ile Dijital Termometre
 *
 * LM35 analog sıcaklık sensöründen (10 mV / °C) 32 örneklemelik
 * hareketli ortalama ile gürültüsüz sıcaklık ölçümü yapar:
 *  - Nokia 5110 LCD'de büyük °C göstergesi + min/max kayıt + çubuk grafik
 *  - Rengarenk Bulutcuk renk kodu:
 *      < 20 °C  : Mavi   (Soğuk)
 *      20–27 °C : Yeşil  (İdeal)
 *      27–32 °C : Sarı   (Ilık)
 *      >= 32 °C : Kırmızı + buzzer uyarı (Sıcak!)
 *
 * Bağlantılar:
 *  - Sıcaklık Bulutcuk (LM35) -> Port B (Mavi, A6)
 *  - Rengarenk Bulutcuk       -> Port E (Mor,  D6)
 *  - Nokia 5110 LCD           -> Dahili (8=CLK, 9=DIN, 10=DC, 12=CE, 11=RST)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

// Nokia 5110 kurucu sırası: (CLK, DIN, DC, CE/CS, RST)
Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_LM35      = A6; // Port B (A6)
constexpr uint8_t PIN_RENGARENK = 6;  // Port E (D6)
constexpr uint8_t PIN_BUZZER    = 2;

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

constexpr float ALARM_ESIGI_C   = 32.0f;
constexpr uint8_t ORNEK_SAYISI  = 32;

float minSicaklik = 999.0f;
float maxSicaklik = -999.0f;
unsigned long sonAlarmMs = 0;

// LM35: 10 mV / °C  |  5.0 V referans, 10-bit ADC (1024 adım)
float sicaklikOkuC() {
  long toplam = 0;
  // İlk okumayı at (ADC kanal geçiş stabilizasyonu)
  (void)analogRead(PIN_LM35);
  for (uint8_t i = 0; i < ORNEK_SAYISI; i++) {
    toplam += analogRead(PIN_LM35);
    delay(2);
  }
  float ortalamaAdc = (float)toplam / ORNEK_SAYISI;
  float voltajMv = (ortalamaAdc * 5000.0f) / 1024.0f;
  return voltajMv / 10.0f;
}

void renkAyarla(uint8_t r, uint8_t g, uint8_t b) {
  uint32_t renk = halka.Color(r, g, b);
  for (uint8_t i = 0; i < 4; i++) {
    halka.setPixelColor(i, renk);
  }
  halka.show();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);
  ekran.clearDisplay();
  ekran.setTextColor(BLACK);
  ekran.setCursor(9, 16);
  ekran.println(F("LM35 TERMO."));
  ekran.display();

  halka.begin();
  halka.setBrightness(35);
  halka.clear();
  halka.show();
  delay(800);
}

void loop() {
  float sicaklikC = sicaklikOkuC();

  if (sicaklikC < minSicaklik) minSicaklik = sicaklikC;
  if (sicaklikC > maxSicaklik) maxSicaklik = sicaklikC;

  // Durum rengi ve alarm
  const char* durumMetin = "IDEAL";
  if (sicaklikC < 20.0f) {
    renkAyarla(0, 80, 255);
    durumMetin = "SOGUK";
  } else if (sicaklikC < 27.0f) {
    renkAyarla(0, 220, 40);
    durumMetin = "IDEAL";
  } else if (sicaklikC < ALARM_ESIGI_C) {
    renkAyarla(255, 160, 0);
    durumMetin = "ILIK";
  } else {
    renkAyarla(255, 0, 0);
    durumMetin = "SICAK!";
    if (millis() - sonAlarmMs >= 1000) {
      sonAlarmMs = millis();
      tone(PIN_BUZZER, 1400, 120);
    }
  }

  // Nokia 5110 arayüzü (84x48 piksel)
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("ISI: "));
  ekran.print(durumMetin);
  ekran.drawFastHLine(0, 9, 84, BLACK);

  ekran.setTextSize(2);
  ekran.setCursor(6, 13);
  ekran.print(sicaklikC, 1);
  ekran.setTextSize(1);
  ekran.print(F("C"));

  // Çubuk grafik (10°C .. 45°C aralığı)
  int barGenislik = constrain(map((int)(sicaklikC * 10), 100, 450, 0, 78), 0, 78);
  ekran.drawRect(2, 31, 80, 7, BLACK);
  ekran.fillRect(3, 32, barGenislik, 5, BLACK);

  ekran.setCursor(0, 40);
  ekran.print(F("Mn:"));
  ekran.print(minSicaklik, 0);
  ekran.setCursor(44, 40);
  ekran.print(F("Mx:"));
  ekran.print(maxSicaklik, 0);
  ekran.display();

  Serial.print(F("Sicaklik: "));
  Serial.print(sicaklikC, 1);
  Serial.print(F(" C | Min="));
  Serial.print(minSicaklik, 1);
  Serial.print(F(" | Max="));
  Serial.println(maxSicaklik, 1);

  delay(400);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Sicaklik: 24.3 C | Min=24.1 | Max=24.6
Sicaklik: 32.5 C | Min=24.1 | Max=32.5
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Sıcaklık beklenenden ±5 °C sapıyorsa USB 5 V hattı `4.7 V` civarında olabilir; gerçek VCC voltajını multimetreyle ölçüp `5000.0f` yerine girebilirsiniz.
- Ekran soluk/koyuysa `setContrast(55)` değerini ayarlayın.

---

[⬅️ Ders 09](../ders-09-isik-sensoru-akilli-sokak/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 11 ➡️](../ders-11-toprak-nem-akilli-saksi/README.md)
