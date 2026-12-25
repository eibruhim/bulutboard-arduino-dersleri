# Arduino C++ & Bulut Board Özet Kopya Kâğıdı (Cheat Sheet)

[🏠 Ana Sayfa](../README.md) | [🧸 Çocuk Sözlüğü](COCUKLAR_ICIN_SOZLUK.md) | [🏅 Rozet Kartı](ROZET_VE_ILERLEME_KARTI.md) | [🧯 Kırmızı Yazı Çevirmeni](EKRAN_VE_HATA_MESAJLARI.md)

Atölye ve ders sırasında ekranın yanında açık tutabileceğiniz **tek sayfalık hızlı başvuru rehberi**.

---

## 1. Bulut Board Pinleri (Tek Bakışta)

| Donanım | Pin | Hızlı Not |
| --- | --- | --- |
| Mavi LED / 2× RGB Göz | `D13` | `pinMode(13, OUTPUT)` / `NeoPixel(2, 13, ...)` |
| Buzzer | `D2` | `tone(2, Hz, ms)` *(Timer2 — D3 PWM kapanır)* |
| Bluetooth (`HC-06`) | `D0 (RX), D1 (TX)` | **Kod yüklerken çıkar!** (`9600 baud`) |
| Nokia 5110 LCD | `8, 9, 10, 12, 11` | `Adafruit_PCD8544(CLK, DIN, DC, CE, RST)` |
| 4× Buton / Makey | `A0, A1, A2, A3` | `A0` Yeşil · `A1` Mavi · `A2` Kırmızı · `A3` Sarı |
| **Port A** (Yeşil) | `D4` *(, D7\*)* | Röle, Dokunmatik |
| **Port B** (Mavi) | `D3~`, `A6` | `A6` **yalnızca `analogRead()`** |
| **Port C** (Kırmızı) | `A4`, `A5` | Joystick (`Y=A4, X=A5`) · Mesafe (`HC-SR04`) |
| **Port D** (Sarı) | `D5~`, `A7` | Sokak Lambası (`D5~`) · `A7` **yalnızca `analogRead()`** |
| **Port E** (Mor) | `D6~` *(, D7\*)* | Rengarenk, Trafik, Motor (`Servo` / `Fan`) |

---

## 2. Temel Arduino Komutları

```cpp
// Kurulum ve Döngü
void setup() { /* 1 kez çalışır */ }
void loop()  { /* Sürekli tekrar eder */ }

// Dijital Giriş / Çıkış
pinMode(pin, OUTPUT);          // Çıkış (LED, Röle, Buzzer)
pinMode(pin, INPUT);           // Giriş (Dokunmatik Bulutcuk)
pinMode(pin, INPUT_PULLUP);    // Buton (basılı = LOW, boşta = HIGH)
digitalWrite(pin, HIGH);       // 5V ver (LOW = 0V)
int x = digitalRead(pin);      // HIGH (1) veya LOW (0)

// Analog & PWM
int adc = analogRead(A6);      // 0..1023 (10-bit)
analogWrite(5, 128);           // 0..255 (~%50 PWM parlaklık)
int y = map(adc, 0, 1023, 0, 255);
int z = constrain(y, 0, 255);  // Sınır dışına taşmayı engelle

// Zamanlama (Bloklamasız!)
unsigned long simdi = millis();
if (simdi - oncekiMs >= 500) { // Taşma güvenli çıkarma!
  oncekiMs = simdi;
  /* her 500 ms'de çalışır */
}

// Ses
tone(2, 440, 200);             // 440 Hz (La4), 200 ms
noTone(2);                     // Sesi kapat

// Seri Haberleşme
Serial.begin(9600);
Serial.println(F("RAM dostu metin")); // F() Flash bellekte tutar!
```

---

## 3. Hazır Kütüphane Şablonları

```cpp
// Nokia 5110 Ekran (84x48)
#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);
ekran.begin();
ekran.setContrast(55);
ekran.clearDisplay();
ekran.setTextColor(BLACK);
ekran.setCursor(0, 0);
ekran.print(F("Merhaba!"));
ekran.display();

// WS2812B (Rengarenk=4 LED, Trafik=3 LED, Gözler=2 LED)
#include <Adafruit_NeoPixel.h>
Adafruit_NeoPixel halka(4, 6, NEO_GRB + NEO_KHZ800);
halka.begin();
halka.setBrightness(40);       // USB için 30-60 arası güvenli!
halka.setPixelColor(0, halka.Color(255, 0, 0));
halka.show();

// SG90 Servo Motor
#include <Servo.h>
Servo s;
s.attach(6);                   // Port E (D6)
s.write(90);                   // 0..180 derece
```

---

## 4. Altın Sensör Formülleri

| Sensör | Formül |
| --- | --- |
| **LM35 Sıcaklık (°C)** | `voltajMv = (adc * 5000.0) / 1024.0; C = voltajMv / 10.0;` |
| **HC-SR04 Mesafe (cm)** | `sureUs = pulseIn(ECHO, HIGH, 30000UL); cm = sureUs * 0.0343 / 2.0;` |
| **Toprak Nem (%)** | `constrain(map(adc, 980, 320, 0, 100), 0, 100)` *(ters ölçek)* |
| **Sıvı Seviye (%)** | `constrain(map(adc, 40, 620, 0, 100), 0, 100)` |
| **ATmega328P Bellek** | Flash: **32 KB** · SRAM: **2 KB** (LCD tamponu = 504 B) · EEPROM: **1 KB** |
