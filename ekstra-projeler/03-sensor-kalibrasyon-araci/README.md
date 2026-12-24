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

## 💻 Tam Arduino Kodu

📄 Dosya: [03-sensor-kalibrasyon-araci.ino](03-sensor-kalibrasyon-araci.ino)

```cpp
/**
 * Ekstra Proje 03 — Evrensel Analog Sensör Kalibrasyon Aracı
 *
 * Herhangi bir analog Bulutcuk sensörünü (POT, Işık/LDR, LM35, Toprak Nem,
 * Sıvı Algılayıcı, Mikrofon, Joystick) takın; bu araç seçtiğiniz pin için:
 *   - Anlık ADC (0 - 1023) ve Voltaj (mV)
 *   - Oturum boyunca görülen EN DÜŞÜK (Min) ve EN YÜKSEK (Max) değerler
 *   - Önerilen orta eşik değeri: (Min + Max) / 2
 *   - Canlı çubuk grafik + Serial Plotter uyumlu çıktı!
 *
 * Kontroller:
 *  - Sarı buton (A3): Pin değiştir (A6 -> A7 -> A4 -> A5)
 *  - Mavi buton (A1): Min / Max kayıtlarını sıfırla
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_SEC_BTN   = A3; // Sarı buton: pin seç
constexpr uint8_t PIN_SIFIR_BTN = A1; // Mavi buton: min/max sıfırla
constexpr uint8_t PIN_BUZZER    = 2;

constexpr uint8_t ANALOG_PINLER[4] = {A6, A7, A4, A5};
const char* const PIN_ETIKET[4]    = {"PORT B (A6)", "PORT D (A7)", "PORT C (A4)", "PORT C (A5)"};

uint8_t seciliIdx = 0;
int minDeger = 1023;
int maxDeger = 0;
unsigned long sonBtnMs = 0;
unsigned long sonRaporMs = 0;

void istatistikSifirla() {
  minDeger = 1023;
  maxDeger = 0;
  tone(PIN_BUZZER, 900, 60);
  Serial.print(F(">> Sifirlandi: "));
  Serial.println(PIN_ETIKET[seciliIdx]);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SEC_BTN, INPUT_PULLUP);
  pinMode(PIN_SIFIR_BTN, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);

  Serial.println(F("Ekstra 03: Sensor Kalibrasyon Araci hazir!"));
  Serial.println(F("Sari(A3)=Pin degistir | Mavi(A1)=Min/Max sifirla"));
  Serial.println(F("Anlik\tMin\tMax\tEsik"));
}

void loop() {
  unsigned long simdi = millis();

  if (digitalRead(PIN_SEC_BTN) == LOW && (simdi - sonBtnMs >= 280)) {
    sonBtnMs = simdi;
    seciliIdx = (seciliIdx + 1) % 4;
    istatistikSifirla();
  }
  if (digitalRead(PIN_SIFIR_BTN) == LOW && (simdi - sonBtnMs >= 280)) {
    sonBtnMs = simdi;
    istatistikSifirla();
  }

  uint8_t pin = ANALOG_PINLER[seciliIdx];
  // 8 örneklemelik ortalama (kararlı ölçüm)
  (void)analogRead(pin);
  long toplam = 0;
  for (uint8_t i = 0; i < 8; i++) {
    toplam += analogRead(pin);
  }
  int anlik = (int)(toplam / 8);

  if (anlik < minDeger) minDeger = anlik;
  if (anlik > maxDeger) maxDeger = anlik;

  int ortaEsik = (minDeger + maxDeger) / 2;
  long voltajMv = (long)anlik * 5000L / 1023L;

  if (simdi - sonRaporMs >= 150) {
    sonRaporMs = simdi;

    Serial.print(anlik);    Serial.print('\t');
    Serial.print(minDeger); Serial.print('\t');
    Serial.print(maxDeger); Serial.print('\t');
    Serial.println(ortaEsik);

    ekran.clearDisplay();
    ekran.setTextSize(1);
    ekran.setCursor(0, 0);
    ekran.print(PIN_ETIKET[seciliIdx]);
    ekran.drawFastHLine(0, 9, 84, BLACK);

    ekran.setTextSize(2);
    ekran.setCursor(0, 12);
    ekran.print(anlik);
    ekran.setTextSize(1);
    ekran.setCursor(50, 16);
    ekran.print(voltajMv);
    ekran.print(F("mV"));

    int barW = constrain(map(anlik, 0, 1023, 0, 80), 0, 80);
    ekran.drawRect(0, 29, 84, 6, BLACK);
    ekran.fillRect(2, 31, barW, 2, BLACK);

    ekran.setCursor(0, 39);
    ekran.print(F("Mn:")); ekran.print(minDeger);
    ekran.setCursor(42, 39);
    ekran.print(F("Mx:")); ekran.print(maxDeger);
    ekran.display();
  }
}
```

## 💡 Hangi Derste İşe Yarar?
- **Ders 09 (`LDR`):** Oda ışığı ve el gölgesi değerlerini ölçüp histerezis eşiklerini belirleyin.
- **Ders 11 (`Toprak Nem`):** Kuru ve ıslak toprak değerlerini doğrudan `KURU_DEGER` / `ISLAK_DEGER` sabitlerine yazın.
- **Ders 12 (`Sıvı`):** Tam daldırılı okumayı `SIVI_MAKS_ADC` olarak girin.
- **Ders 15 (`Joystick`):** X (`A5`) ve Y (`A4`) eksenlerinin merkez ve uç değerlerini kontrol edin.

[⬅️ Ekstra 02: Reaksiyon Oyunu](../02-reaksiyon-oyunu/README.md) | [🏠 Ana Sayfa](../../README.md)
