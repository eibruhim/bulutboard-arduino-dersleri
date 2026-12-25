# Ders 08 — Potansiyometre ile Işık, Renk ve Ses Kontrolü

[⬅️ Ders 07](../ders-07-sokak-lambasi-ve-dokunmatik/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 09 ➡️](../ders-09-isik-sensoru-akilli-sokak/README.md)

## 🎯 Dersin Amacı
**10-bit ADC (`analogRead`, 0–1023)**, voltaj dönüşümü, `map()` / `constrain()` fonksiyonları ve **Serial Plotter (Seri Çizici)** kullanımını öğrenmek.

## 🧩 Kullanılan Modüller
- **Potansiyometre Bulutcuk (`POT`)**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Yeşil Buton (`A0`)** ve **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **POT Bulutcuk** | **Port B (Mavi)** | `A6` *(Yalnızca analogRead!)* |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- ATmega328P üzerindeki analog-dijital dönüştürücü (ADC) **10 bitliktir**: `0 V → 0`, `2.5 V → 512`, `5 V → 1023`.
- **`map(ham, 0, 1023, 0, 255)`** ifadesi bu aralığı doğrudan PWM çıkışına orantılar.
- Arduino IDE'de **Araçlar → Seri Çizici (Serial Plotter)** penceresini açıp potansiyometreyi çevirdiğinizde canlı grafiği izleyebilirsiniz!

> **⚠️ Altın Kural (`A6` / `A7`):** Port B (`A6`) ve Port D (`A7`) pinleri ATmega328P'de **yalnızca analog giriş** destekler. `digitalRead(A6)` veya `pinMode(A6, OUTPUT)` çalışmaz.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Rengarenk halkanın `setPixelColor` rengini sabit yapıp sadece parlaklığını potansiyometreyle ayarlayın.
2. **Orta:** Potansiyometrenin `0–255`, `256–511`, `512–767`, `768–1023` bölgelerine göre halkadaki 1, 2, 3 veya 4 LED'i yakarak **LED seviye göstergesi** yapın.
3. **Zor:** 256 yerine `map(ham, 0, 1023, 255, 0)` kullanarak ters yönlü çalışan bir dimmer hazırlayın.

## 🔍 Kodun Adım Adım Açıklaması

- `analogRead(PIN_POT)`: `A6` üzerinden `0–1023` arası 10-bit değer okur.
- `constrain(map(...), 0, 255)`: PWM sınırlarını taşmaya karşı garanti altına alır.
- `Serial.print('\t')`: Sekme (`TAB`) ayırıcılı çıktı sayesinde **Arduino Serial Plotter**'da 3 canlı eğri aynı anda çizilir!

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-08-potansiyometre-ve-pwm.ino](ders-08-potansiyometre-ve-pwm.ino)

```cpp
/**
 * Ders 08 — Potansiyometre (POT) ile Parlaklık, Renk ve Ses Kontrolü
 *
 * Çevirmeli potansiyometre düğmesini çevirdikçe sokak lambası parlaklığı,
 * Rengarenk halkanın rengi ve (yeşil butona basınca) buzzer sesi değişir!
 */

#include <Adafruit_NeoPixel.h> // Rengarenk halkayı süren kütüphaneyi ekle

constexpr uint8_t PIN_POT         = A6; // Potansiyometre pini (Port B = A6, sadece analog!)
constexpr uint8_t PIN_SOKAK_LAMBA = 5; // Sokak lambası pini (Port D = D5, PWM destekli)
constexpr uint8_t PIN_RENGARENK   = 6; // Rengarenk Bulutcuk pini (Port E = D6)
constexpr uint8_t PIN_BUZZER      = 2; // Buzzer pini (2)
constexpr uint8_t PIN_SES_BTN     = A0; // Yeşil buton: basılı tutunca ses çıkar (teremin!)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li Rengarenk halkayı tanıt

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambası pinini çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer pinini çıkış yap
  pinMode(PIN_SES_BTN, INPUT_PULLUP); // Yeşil butonu iç yay dirençli giriş yap

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(40); // USB dostu parlaklık: 40/255

  Serial.println(F("ADC\tPWM\tVoltaj_mV")); // Serial Plotter için 3 sütun başlığı yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  int hamDeger = analogRead(PIN_POT); // Potansiyometreyi 0 (sol uç) ile 1023 (sağ uç) arasında oku

  long voltajMv = (long)hamDeger * 5000L / 1023L; // Okunan sayıyı milivolt cinsine (0-5000 mV) çevir
  int pwmDeger  = constrain(map(hamDeger, 0, 1023, 0, 255), 0, 255); // 0-1023'ü 0-255 parlaklığa oranla ve sınırda tut

  analogWrite(PIN_SOKAK_LAMBA, pwmDeger); // Sokak lambasını bu parlaklıkta yak

  uint16_t hsvTon = map(hamDeger, 0, 1023, 43690, 0); // POT'u mavi (43690) -> kırmızı (0) renk tonuna çevir
  uint32_t renk = halka.gamma32(halka.ColorHSV(hsvTon)); // Yumuşak ve canlı RGB rengi üret
  for (uint8_t i = 0; i < 4; i++) { // Halkadaki 4 LED'in hepsi için dön
    halka.setPixelColor(i, renk); // LED'e seçilen rengi ver
  } // for döngüsü biter
  halka.show(); // Renkleri halkaya gönder

  if (digitalRead(PIN_SES_BTN) == LOW) { // Yeşil buton basılı tutuluyorsa...
    int frekans = map(hamDeger, 0, 1023, 200, 1400); // ...POT konumunu 200-1400 Hz ses notasına çevir
    tone(PIN_BUZZER, frekans); // ...buzzer'dan o notayı çal!
  } else { // Yeşil buton bırakıldıysa...
    noTone(PIN_BUZZER); // ...sesi sustur
  } // if/else bloğu biter

  Serial.print(hamDeger); // Grafik 1. çizgi: ham ADC değeri
  Serial.print('\t'); // Sütun ayırıcı sekme (TAB)
  Serial.print(pwmDeger); // Grafik 2. çizgi: PWM parlaklık değeri
  Serial.print('\t'); // Sütun ayırıcı sekme (TAB)
  Serial.println(voltajMv / 5); // Grafik 3. çizgi: ölçeğe sığsın diye voltaj/5 ve alt satır

  delay(40); // Grafiğin rahat okunması için 40 ms bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `40` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_NeoPixel.h>` | Rengarenk halkayı süren kütüphaneyi ekle |
| `10` | `constexpr uint8_t PIN_POT         = A6;` | Potansiyometre pini (Port B = A6, sadece analog!) |
| `11` | `constexpr uint8_t PIN_SOKAK_LAMBA = 5;` | Sokak lambası pini (Port D = D5, PWM destekli) |
| `12` | `constexpr uint8_t PIN_RENGARENK   = 6;` | Rengarenk Bulutcuk pini (Port E = D6) |
| `13` | `constexpr uint8_t PIN_BUZZER      = 2;` | Buzzer pini (2) |
| `14` | `constexpr uint8_t PIN_SES_BTN     = A0;` | Yeşil buton: basılı tutunca ses çıkar (teremin!) |
| `16` | `Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);` | 4 LED'li Rengarenk halkayı tanıt |
| `18` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `19` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `20` | `pinMode(PIN_SOKAK_LAMBA, OUTPUT);` | Sokak lambası pinini çıkış yap |
| `21` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer pinini çıkış yap |
| `22` | `pinMode(PIN_SES_BTN, INPUT_PULLUP);` | Yeşil butonu iç yay dirençli giriş yap |
| `24` | `halka.begin();` | Rengarenk halkayı başlat |
| `25` | `halka.setBrightness(40);` | USB dostu parlaklık: 40/255 |
| `27` | `Serial.println(F("ADC\tPWM\tVoltaj_mV"));` | Serial Plotter için 3 sütun başlığı yaz |
| `28` | `}` | setup() biter |
| `30` | `void loop() {` | Sürekli tekrar eder |
| `31` | `int hamDeger = analogRead(PIN_POT);` | Potansiyometreyi 0 (sol uç) ile 1023 (sağ uç) arasında oku |
| `33` | `long voltajMv = (long)hamDeger * 5000L / 1023L;` | Okunan sayıyı milivolt cinsine (0-5000 mV) çevir |
| `34` | `int pwmDeger  = constrain(map(hamDeger, 0, 1023, 0, 255), 0, 255);` | 0-1023'ü 0-255 parlaklığa oranla ve sınırda tut |
| `36` | `analogWrite(PIN_SOKAK_LAMBA, pwmDeger);` | Sokak lambasını bu parlaklıkta yak |
| `38` | `uint16_t hsvTon = map(hamDeger, 0, 1023, 43690, 0);` | POT'u mavi (43690) -> kırmızı (0) renk tonuna çevir |
| `39` | `uint32_t renk = halka.gamma32(halka.ColorHSV(hsvTon));` | Yumuşak ve canlı RGB rengi üret |
| `40` | `for (uint8_t i = 0; i < 4; i++) {` | Halkadaki 4 LED'in hepsi için dön |
| `41` | `halka.setPixelColor(i, renk);` | LED'e seçilen rengi ver |
| `42` | `}` | for döngüsü biter |
| `43` | `halka.show();` | Renkleri halkaya gönder |
| `45` | `if (digitalRead(PIN_SES_BTN) == LOW) {` | Yeşil buton basılı tutuluyorsa... |
| `46` | `int frekans = map(hamDeger, 0, 1023, 200, 1400);` | ...POT konumunu 200-1400 Hz ses notasına çevir |
| `47` | `tone(PIN_BUZZER, frekans);` | ...buzzer'dan o notayı çal! |
| `48` | `} else {` | Yeşil buton bırakıldıysa... |
| `49` | `noTone(PIN_BUZZER);` | ...sesi sustur |
| `50` | `}` | if/else bloğu biter |
| `52` | `Serial.print(hamDeger);` | Grafik 1. çizgi: ham ADC değeri |
| `53` | `Serial.print('\t');` | Sütun ayırıcı sekme (TAB) |
| `54` | `Serial.print(pwmDeger);` | Grafik 2. çizgi: PWM parlaklık değeri |
| `55` | `Serial.print('\t');` | Sütun ayırıcı sekme (TAB) |
| `56` | `Serial.println(voltajMv / 5);` | Grafik 3. çizgi: ölçeğe sığsın diye voltaj/5 ve alt satır |
| `58` | `delay(40);` | Grafiğin rahat okunması için 40 ms bekle |
| `59` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
ADC	PWM	Voltaj_mV
0	0	0
512	127	500
1023	255	1000
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- `A6` pininde `digitalRead()` **çalışmaz**, daima `analogRead()` kullanın.
- Kendi sensör uç değerlerinizi ölçmek için [Ekstra 03: Kalibrasyon Aracı](../ekstra-projeler/03-sensor-kalibrasyon-araci/README.md) idealdir.

---

[⬅️ Ders 07](../ders-07-sokak-lambasi-ve-dokunmatik/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 09 ➡️](../ders-09-isik-sensoru-akilli-sokak/README.md)
