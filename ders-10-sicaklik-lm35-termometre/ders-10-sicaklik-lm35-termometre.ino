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
  ekran.setCursor(6, 16);
  ekran.println(F("LM35 TERMOMETRE"));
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
  ekran.print(F("TERMOMETRE "));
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
