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

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-08-potansiyometre-ve-pwm.ino](ders-08-potansiyometre-ve-pwm.ino)

```cpp
/**
 * Ders 08 — Potansiyometre (POT) ile Parlaklık, Renk ve Ses Kontrolü
 *
 * Potansiyometre Bulutcuk (Port B -> A6, YALNIZCA ANALOG!) çevrildikçe:
 *  - Sokak Lambası (Port D -> D5~) parlaklığı 0..255 arası değişir
 *  - Rengarenk Bulutcuk (Port E -> D6) sıcak soğuk renk spektrumunda döner
 *  - Seri Çizici (Serial Plotter) üzerinden ham ADC ve voltaj izlenir
 *  - Yeşil butona (A0) basılı tutarken POT frekansı değiştirerek "teremin" sesi üretir!
 *
 * Bağlantılar:
 *  - Potansiyometre Bulutcuk -> Port B (Mavi, A6 — yalnızca analogRead!)
 *  - Sokak Lambası Bulutcuk  -> Port D (Sarı, D5~ PWM)
 *  - Rengarenk Bulutcuk      -> Port E (Mor,  D6)
 */

#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_POT         = A6; // Port B analog pini (DİKKAT: sadece analogRead!)
constexpr uint8_t PIN_SOKAK_LAMBA = 5;  // Port D (Sarı, D5~ PWM)
constexpr uint8_t PIN_RENGARENK   = 6;  // Port E (Mor,  D6)
constexpr uint8_t PIN_BUZZER      = 2;
constexpr uint8_t PIN_SES_BTN     = A0; // Yeşil buton: basılı tut -> ses üret

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_SES_BTN, INPUT_PULLUP);

  halka.begin();
  halka.setBrightness(40);

  Serial.println(F("ADC\tPWM\tVoltaj_mV"));
}

void loop() {
  // 10-bit analog okuma: 0 .. 1023
  int hamDeger = analogRead(PIN_POT);

  // Voltaj hesabı (milivolt) ve PWM eşlemesi (0 .. 255)
  long voltajMv = (long)hamDeger * 5000L / 1023L;
  int pwmDeger  = constrain(map(hamDeger, 0, 1023, 0, 255), 0, 255);

  // 1) Sokak lambası parlaklığı
  analogWrite(PIN_SOKAK_LAMBA, pwmDeger);

  // 2) Rengarenk halka renk çemberi (mavi -> yeşil -> sarı -> kırmızı)
  uint16_t hsvTon = map(hamDeger, 0, 1023, 43690, 0); // 43690=mavi, 0=kırmızı
  uint32_t renk = halka.gamma32(halka.ColorHSV(hsvTon));
  for (uint8_t i = 0; i < 4; i++) {
    halka.setPixelColor(i, renk);
  }
  halka.show();

  // 3) Yeşil buton basılıysa potansiyometreyle ton üret (mini teremin)
  if (digitalRead(PIN_SES_BTN) == LOW) {
    int frekans = map(hamDeger, 0, 1023, 200, 1400);
    tone(PIN_BUZZER, frekans);
  } else {
    noTone(PIN_BUZZER);
  }

  // Serial Plotter uyumlu çıktı
  Serial.print(hamDeger);
  Serial.print('\t');
  Serial.print(pwmDeger);
  Serial.print('\t');
  Serial.println(voltajMv / 5); // Grafik ölçeğine sığsın diye /5

  delay(40);
}
```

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
