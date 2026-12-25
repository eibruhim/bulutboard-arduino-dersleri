# Ekstra Proje 03 — Evrensel Analog Sensör Kalibrasyon Aracı

[⬅️ Ekstra 02: Reaksiyon Oyunu](../02-reaksiyon-oyunu/README.md) | [🏠 Ana Sayfa](../../README.md)

## 🎯 Projenin Amacı
`POT`, `Işık (LDR)`, `Sıcaklık (LM35)`, `Toprak Nem`, `Sıvı Algılayıcı`, `Mikrofon` veya `Joystick` modüllerinin gerçek ortamınızdaki **Min / Max / Voltaj / Önerilen Eşik** değerlerini 10 saniyede bulmanızı sağlayan pratik atölye aracı!

## 🧩 Kontroller
- **Sarı Buton (`A3`):** Ölçülen pini değiştir (`A6 → A7 → A4 → A5`)
- **Mavi Buton (`A1`):** Min / Max istatistiklerini sıfırla

## 🖥️ Beklenen Seri Monitör Çıktısı (Serial Plotter uyumlu)
```text
Ekstra 03: Sensor Kalibrasyon Araci hazir!
Sari(A3)=Pin degistir | Mavi(A1)=Min/Max sifirla
Anlik	Min	Max	Esik
482	478	488	483
915	478	915	696
```

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Dosya: [03-sensor-kalibrasyon-araci.ino](03-sensor-kalibrasyon-araci.ino)

```cpp
/**
 * Ekstra Proje 03 — Evrensel Analog Sensör Kalibrasyon Aracı
 *
 * Herhangi bir analog sensörün en küçük (Min), en büyük (Max),
 * anlık voltaj ve önerilen orta eşik değerini canlı olarak gösterir!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_SEC_BTN   = A3; // Sarı buton: ölçülen pini değiştir
constexpr uint8_t PIN_SIFIR_BTN = A1; // Mavi buton: Min/Max kayıtlarını sıfırla
constexpr uint8_t PIN_BUZZER    = 2; // Onay bip sesi için buzzer (2)

constexpr uint8_t ANALOG_PINLER[4] = {A6, A7, A4, A5}; // Sırayla gezilecek 4 analog pin
const char* const PIN_ETIKET[4]    = {"PORT B (A6)", "PORT D (A7)", "PORT C (A4)", "PORT C (A5)"}; // Pinlerin port adları

uint8_t seciliIdx = 0; // Başlangıçta Port B (A6) seçili olsun
int minDeger = 1023; // En düşük okumayı yakalamak için en büyük değerden başla
int maxDeger = 0; // En yüksek okumayı yakalamak için en küçük değerden başla
unsigned long sonBtnMs = 0; // Buton ark önleme zamanı
unsigned long sonRaporMs = 0; // Ekran ve Seri Monitör güncelleme zamanı

void istatistikSifirla() { // Min ve Max değerlerini sıfırlayan fonksiyon
  minDeger = 1023; // Minimumu yeniden başa al
  maxDeger = 0; // Maksimumu yeniden başa al
  tone(PIN_BUZZER, 900, 60); // Kısa onay sesi
  Serial.print(F(">> Sifirlandi: ")); // Bilgisayara etiket
  Serial.println(PIN_ETIKET[seciliIdx]); // Hangi pin sıfırlandı yaz
} // istatistikSifirla() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SEC_BTN, INPUT_PULLUP); // Sarı buton giriş
  pinMode(PIN_SIFIR_BTN, INPUT_PULLUP); // Mavi buton giriş
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  Serial.println(F("Ekstra 03: Sensor Kalibrasyon Araci hazir!")); // Açılış mesajı
  Serial.println(F("Sari(A3)=Pin degistir | Mavi(A1)=Min/Max sifirla")); // Kullanım talimatı
  Serial.println(F("Anlik\tMin\tMax\tEsik")); // Serial Plotter sütun başlıkları
} // setup() biter

void loop() { // Sürekli tekrar eder
  unsigned long simdi = millis(); // Kartın saatini oku

  if (digitalRead(PIN_SEC_BTN) == LOW && (simdi - sonBtnMs >= 280)) { // Sarı butona basıldıysa...
    sonBtnMs = simdi; // Zamanı kaydet
    seciliIdx = (seciliIdx + 1) % 4; // Bir sonraki analog pine geç (0->1->2->3->0)
    istatistikSifirla(); // Yeni pin için Min/Max sıfırla
  } // pin seç if bloğu biter
  if (digitalRead(PIN_SIFIR_BTN) == LOW && (simdi - sonBtnMs >= 280)) { // Mavi butona basıldıysa...
    sonBtnMs = simdi; // Zamanı kaydet
    istatistikSifirla(); // Aynı pinin Min/Max kaydını temizle
  } // sıfırla if bloğu biter

  uint8_t pin = ANALOG_PINLER[seciliIdx]; // Şu an seçili pin numarası
  (void)analogRead(pin); // İlk okumayı at (kanal oturması için)
  long toplam = 0; // Toplam kutusu
  for (uint8_t i = 0; i < 8; i++) { // 8 ölçüm al
    toplam += analogRead(pin); // Toplama ekle
  } // for döngüsü biter
  int anlik = (int)(toplam / 8); // Kararlı ortalama değer

  if (anlik < minDeger) minDeger = anlik; // Yeni en düşük değer bulunduysa kaydet
  if (anlik > maxDeger) maxDeger = anlik; // Yeni en yüksek değer bulunduysa kaydet

  int ortaEsik = (minDeger + maxDeger) / 2; // İki ucun tam ortasını eşik olarak öner!
  long voltajMv = (long)anlik * 5000L / 1023L; // Anlık sayıyı milivolt'a (mV) çevir

  if (simdi - sonRaporMs >= 150) { // Her 150 ms'de bir güncelle
    sonRaporMs = simdi; // Zamanı kaydet

    Serial.print(anlik);    Serial.print('\t'); // Anlık değer + sekme
    Serial.print(minDeger); Serial.print('\t'); // En düşük değer + sekme
    Serial.print(maxDeger); Serial.print('\t'); // En yüksek değer + sekme
    Serial.println(ortaEsik); // Önerilen orta eşik ve alt satır

    ekran.clearDisplay(); // Ekranı temizle
    ekran.setTextSize(1); // Küçük yazı
    ekran.setCursor(0, 0); // Sol üst köşe
    ekran.print(PIN_ETIKET[seciliIdx]); // Seçili port adını yaz
    ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

    ekran.setTextSize(2); // Büyük yazı
    ekran.setCursor(0, 12); // Sol orta
    ekran.print(anlik); // Anlık ADC sayısını büyük yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.setCursor(50, 16); // Sağ orta
    ekran.print(voltajMv); // Voltajı yaz
    ekran.print(F("mV")); // Milivolt birimi

    int barW = constrain(map(anlik, 0, 1023, 0, 80), 0, 80); // 0-1023'ü çubuk genişliğine çevir
    ekran.drawRect(0, 29, 84, 6, BLACK); // Çubuk çerçevesi
    ekran.fillRect(2, 31, barW, 2, BLACK); // Çubuk doluluğu

    ekran.setCursor(0, 39); // En alt sol
    ekran.print(F("Mn:")); ekran.print(minDeger); // Min değeri yaz
    ekran.setCursor(42, 39); // En alt sağ
    ekran.print(F("Mx:")); ekran.print(maxDeger); // Max değeri yaz
    ekran.display(); // Ekranda göster
  } // rapor if bloğu biter
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `81` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `11` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `13` | `constexpr uint8_t PIN_SEC_BTN   = A3;` | Sarı buton: ölçülen pini değiştir |
| `14` | `constexpr uint8_t PIN_SIFIR_BTN = A1;` | Mavi buton: Min/Max kayıtlarını sıfırla |
| `15` | `constexpr uint8_t PIN_BUZZER    = 2;` | Onay bip sesi için buzzer (2) |
| `17` | `constexpr uint8_t ANALOG_PINLER[4] = {A6, A7, A4, A5};` | Sırayla gezilecek 4 analog pin |
| `18` | `const char* const PIN_ETIKET[4]    = {"PORT B (A6)", "PORT D (A7)", "PORT C (A4)", "PORT C (A5)"};` | Pinlerin port adları |
| `20` | `uint8_t seciliIdx = 0;` | Başlangıçta Port B (A6) seçili olsun |
| `21` | `int minDeger = 1023;` | En düşük okumayı yakalamak için en büyük değerden başla |
| `22` | `int maxDeger = 0;` | En yüksek okumayı yakalamak için en küçük değerden başla |
| `23` | `unsigned long sonBtnMs = 0;` | Buton ark önleme zamanı |
| `24` | `unsigned long sonRaporMs = 0;` | Ekran ve Seri Monitör güncelleme zamanı |
| `26` | `void istatistikSifirla() {` | Min ve Max değerlerini sıfırlayan fonksiyon |
| `27` | `minDeger = 1023;` | Minimumu yeniden başa al |
| `28` | `maxDeger = 0;` | Maksimumu yeniden başa al |
| `29` | `tone(PIN_BUZZER, 900, 60);` | Kısa onay sesi |
| `30` | `Serial.print(F(">> Sifirlandi: "));` | Bilgisayara etiket |
| `31` | `Serial.println(PIN_ETIKET[seciliIdx]);` | Hangi pin sıfırlandı yaz |
| `32` | `}` | istatistikSifirla() biter |
| `34` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `35` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `36` | `pinMode(PIN_SEC_BTN, INPUT_PULLUP);` | Sarı buton giriş |
| `37` | `pinMode(PIN_SIFIR_BTN, INPUT_PULLUP);` | Mavi buton giriş |
| `38` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer çıkış |
| `40` | `ekran.begin();` | Ekranı başlat |
| `41` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `43` | `Serial.println(F("Ekstra 03: Sensor Kalibrasyon Araci hazir!"));` | Açılış mesajı |
| `44` | `Serial.println(F("Sari(A3)=Pin degistir \| Mavi(A1)=Min/Max sifirla"));` | Kullanım talimatı |
| `45` | `Serial.println(F("Anlik\tMin\tMax\tEsik"));` | Serial Plotter sütun başlıkları |
| `46` | `}` | setup() biter |
| `48` | `void loop() {` | Sürekli tekrar eder |
| `49` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `51` | `if (digitalRead(PIN_SEC_BTN) == LOW && (simdi - sonBtnMs >= 280)) {` | Sarı butona basıldıysa... |
| `52` | `sonBtnMs = simdi;` | Zamanı kaydet |
| `53` | `seciliIdx = (seciliIdx + 1) % 4;` | Bir sonraki analog pine geç (0->1->2->3->0) |
| `54` | `istatistikSifirla();` | Yeni pin için Min/Max sıfırla |
| `55` | `}` | pin seç if bloğu biter |
| `56` | `if (digitalRead(PIN_SIFIR_BTN) == LOW && (simdi - sonBtnMs >= 280)) {` | Mavi butona basıldıysa... |
| `57` | `sonBtnMs = simdi;` | Zamanı kaydet |
| `58` | `istatistikSifirla();` | Aynı pinin Min/Max kaydını temizle |
| `59` | `}` | sıfırla if bloğu biter |
| `61` | `uint8_t pin = ANALOG_PINLER[seciliIdx];` | Şu an seçili pin numarası |
| `62` | `(void)analogRead(pin);` | İlk okumayı at (kanal oturması için) |
| `63` | `long toplam = 0;` | Toplam kutusu |
| `64` | `for (uint8_t i = 0; i < 8; i++) {` | 8 ölçüm al |
| `65` | `toplam += analogRead(pin);` | Toplama ekle |
| `66` | `}` | for döngüsü biter |
| `67` | `int anlik = (int)(toplam / 8);` | Kararlı ortalama değer |
| `69` | `if (anlik < minDeger) minDeger = anlik;` | Yeni en düşük değer bulunduysa kaydet |
| `70` | `if (anlik > maxDeger) maxDeger = anlik;` | Yeni en yüksek değer bulunduysa kaydet |
| `72` | `int ortaEsik = (minDeger + maxDeger) / 2;` | İki ucun tam ortasını eşik olarak öner! |
| `73` | `long voltajMv = (long)anlik * 5000L / 1023L;` | Anlık sayıyı milivolt'a (mV) çevir |
| `75` | `if (simdi - sonRaporMs >= 150) {` | Her 150 ms'de bir güncelle |
| `76` | `sonRaporMs = simdi;` | Zamanı kaydet |
| `78` | `Serial.print(anlik);    Serial.print('\t');` | Anlık değer + sekme |
| `79` | `Serial.print(minDeger); Serial.print('\t');` | En düşük değer + sekme |
| `80` | `Serial.print(maxDeger); Serial.print('\t');` | En yüksek değer + sekme |
| `81` | `Serial.println(ortaEsik);` | Önerilen orta eşik ve alt satır |
| `83` | `ekran.clearDisplay();` | Ekranı temizle |
| `84` | `ekran.setTextSize(1);` | Küçük yazı |
| `85` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `86` | `ekran.print(PIN_ETIKET[seciliIdx]);` | Seçili port adını yaz |
| `87` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `89` | `ekran.setTextSize(2);` | Büyük yazı |
| `90` | `ekran.setCursor(0, 12);` | Sol orta |
| `91` | `ekran.print(anlik);` | Anlık ADC sayısını büyük yaz |
| `92` | `ekran.setTextSize(1);` | Küçük yazı |
| `93` | `ekran.setCursor(50, 16);` | Sağ orta |
| `94` | `ekran.print(voltajMv);` | Voltajı yaz |
| `95` | `ekran.print(F("mV"));` | Milivolt birimi |
| `97` | `int barW = constrain(map(anlik, 0, 1023, 0, 80), 0, 80);` | 0-1023'ü çubuk genişliğine çevir |
| `98` | `ekran.drawRect(0, 29, 84, 6, BLACK);` | Çubuk çerçevesi |
| `99` | `ekran.fillRect(2, 31, barW, 2, BLACK);` | Çubuk doluluğu |
| `101` | `ekran.setCursor(0, 39);` | En alt sol |
| `102` | `ekran.print(F("Mn:")); ekran.print(minDeger);` | Min değeri yaz |
| `103` | `ekran.setCursor(42, 39);` | En alt sağ |
| `104` | `ekran.print(F("Mx:")); ekran.print(maxDeger);` | Max değeri yaz |
| `105` | `ekran.display();` | Ekranda göster |
| `106` | `}` | rapor if bloğu biter |
| `107` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 💡 Hangi Derste İşe Yarar?
- **Ders 09 (`LDR`):** Oda ışığı ve el gölgesi değerlerini ölçüp histerezis eşiklerini belirleyin.
- **Ders 11 (`Toprak Nem`):** Kuru ve ıslak toprak değerlerini doğrudan `KURU_DEGER` / `ISLAK_DEGER` sabitlerine yazın.
- **Ders 12 (`Sıvı`):** Tam daldırılı okumayı `SIVI_MAKS_ADC` olarak girin.
- **Ders 15 (`Joystick`):** X (`A5`) ve Y (`A4`) eksenlerinin merkez ve uç değerlerini kontrol edin.

[⬅️ Ekstra 02: Reaksiyon Oyunu](../02-reaksiyon-oyunu/README.md) | [🏠 Ana Sayfa](../../README.md)
