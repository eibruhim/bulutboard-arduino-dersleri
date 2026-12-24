/**
 * 00 — Bulut Board İlk Bağlantı, Pin Doğrulama ve Donanım Testi
 *
 * Bu program:
 *  1) Nokia 5110 LCD ekranı başlatır (8=CLK, 9=DIN, 10=DC, 12=CE, 11=RST)
 *  2) Mavi LED'i (D13) ve Robot Gözleri RGB LED'lerini (D13) test eder
 *  3) Buzzer'dan (D2) kısa açılış sesi çalar
 *  4) 4 butonun (A0-A3) ve tüm analog portların (A4-A7) canlı değerlerini
 *     hem LCD ekrana hem Seri Monitör'e (9600 baud) yazdırır.
 *  5) Port A (D4) ve Port E (D6) ile olası ikinci pin D7'nin durumunu gösterir.
 *
 * Gerekli kütüphaneler:
 *  - Adafruit GFX Library
 *  - Adafruit PCD8544 Nokia 5110 LCD library
 *  - Adafruit NeoPixel
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

// Nokia 5110 LCD kurucu sırası: (CLK, DIN, DC, CE/CS, RST)
Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

// Robot gözleri (2 adet WS2812B RGB LED — PCB baskısı: "13")
constexpr uint8_t PIN_RGB_GOZ = 13;
constexpr uint8_t RGB_GOZ_ADET = 2;
Adafruit_NeoPixel gozler(RGB_GOZ_ADET, PIN_RGB_GOZ, NEO_GRB + NEO_KHZ800);

// Dahili bileşen pinleri
constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_BTN_YSL = A0; // Yeşil
constexpr uint8_t PIN_BTN_MVI = A1; // Mavi
constexpr uint8_t PIN_BTN_KRM = A2; // Kırmızı
constexpr uint8_t PIN_BTN_SRI = A3; // Sarı

// Bulutcuk port pinleri (test için giriş olarak okunur)
constexpr uint8_t PIN_PORT_A1 = 4;
constexpr uint8_t PIN_PORT_B1 = 3;
constexpr uint8_t PIN_PORT_D1 = 5;
constexpr uint8_t PIN_PORT_E1 = 6;
constexpr uint8_t PIN_ADAY_D7 = 7;

unsigned long sonGuncelleme = 0;
constexpr unsigned long ARALIK_MS = 400;

void setup() {
  Serial.begin(9600);
  delay(200);

  Serial.println(F("========================================="));
  Serial.println(F("  BULUT BOARD DONANIM TESTI BASLADI"));
  Serial.println(F("========================================="));
  Serial.println(F("Butonlara basin; degerlerin 1->0 veya 0->1"));
  Serial.println(F("degisip degismedigini kontrol edin."));

  // Buton ve test pinleri
  pinMode(PIN_BTN_YSL, INPUT_PULLUP);
  pinMode(PIN_BTN_MVI, INPUT_PULLUP);
  pinMode(PIN_BTN_KRM, INPUT_PULLUP);
  pinMode(PIN_BTN_SRI, INPUT_PULLUP);

  pinMode(PIN_PORT_A1, INPUT_PULLUP);
  pinMode(PIN_PORT_B1, INPUT_PULLUP);
  pinMode(PIN_PORT_D1, INPUT_PULLUP);
  pinMode(PIN_PORT_E1, INPUT_PULLUP);
  pinMode(PIN_ADAY_D7, INPUT_PULLUP);

  // Buzzer testi
  pinMode(PIN_BUZZER, OUTPUT);
  tone(PIN_BUZZER, 523, 100);
  delay(120);
  tone(PIN_BUZZER, 659, 100);
  delay(120);
  tone(PIN_BUZZER, 784, 160);
  delay(180);
  noTone(PIN_BUZZER);

  // Nokia 5110 ekran testi
  ekran.begin();
  ekran.setContrast(55); // Yazı soluk/koyuysa 45-65 arası değiştirin
  ekran.clearDisplay();
  ekran.setTextColor(BLACK);
  ekran.setTextSize(1);
  ekran.setCursor(4, 4);
  ekran.println(F("BULUT BOARD"));
  ekran.setCursor(4, 16);
  ekran.println(F("Donanim Testi"));
  ekran.drawFastHLine(0, 28, 84, BLACK);
  ekran.setCursor(4, 34);
  ekran.println(F("Hazir! (9600)"));
  ekran.display();

  // Robot gözleri renk testi (düşük parlaklık: USB dostu)
  gozler.begin();
  gozler.setBrightness(35);
  gozler.setPixelColor(0, gozler.Color(255, 0, 0));
  gozler.setPixelColor(1, gozler.Color(0, 255, 0));
  gozler.show();
  delay(500);

  gozler.setPixelColor(0, gozler.Color(0, 0, 255));
  gozler.setPixelColor(1, gozler.Color(255, 180, 0));
  gozler.show();
  delay(500);

  gozler.clear();
  gozler.show();
}

void loop() {
  if (millis() - sonGuncelleme < ARALIK_MS) {
    return;
  }
  sonGuncelleme = millis();

  // Dijital buton okumaları (INPUT_PULLUP: basılıyken genellikle LOW = 0)
  int bYsl = digitalRead(PIN_BTN_YSL);
  int bMvi = digitalRead(PIN_BTN_MVI);
  int bKrm = digitalRead(PIN_BTN_KRM);
  int bSri = digitalRead(PIN_BTN_SRI);

  // Analog pin okumaları (0 - 1023)
  int valA4 = analogRead(A4);
  int valA5 = analogRead(A5);
  int valA6 = analogRead(A6);
  int valA7 = analogRead(A7);

  // Dijital portların boşta / köprülü durumları
  int d3 = digitalRead(PIN_PORT_B1);
  int d4 = digitalRead(PIN_PORT_A1);
  int d5 = digitalRead(PIN_PORT_D1);
  int d6 = digitalRead(PIN_PORT_E1);
  int d7 = digitalRead(PIN_ADAY_D7);

  // Seri monitör raporu
  Serial.print(F("BTN[A0-A3]: "));
  Serial.print(bYsl); Serial.print(' ');
  Serial.print(bMvi); Serial.print(' ');
  Serial.print(bKrm); Serial.print(' ');
  Serial.print(bSri);
  Serial.print(F(" | ANA[A4..A7]: "));
  Serial.print(valA4); Serial.print(',');
  Serial.print(valA5); Serial.print(',');
  Serial.print(valA6); Serial.print(',');
  Serial.print(valA7);
  Serial.print(F(" | D[3,4,5,6,7]: "));
  Serial.print(d3); Serial.print(d4);
  Serial.print(d5); Serial.print(d6);
  Serial.println(d7);

  // Herhangi bir butona basılıysa kısa geri bildirim ver
  if (bYsl == LOW || bMvi == LOW || bKrm == LOW || bSri == LOW) {
    gozler.setPixelColor(0, gozler.Color(0, 200, 120));
    gozler.setPixelColor(1, gozler.Color(0, 200, 120));
    gozler.show();
  } else {
    gozler.clear();
    gozler.show();
  }

  // Nokia 5110 canlı durum ekranı
  ekran.clearDisplay();
  ekran.setCursor(0, 0);
  ekran.print(F("BTN:"));
  ekran.print(bYsl); ekran.print(bMvi);
  ekran.print(bKrm); ekran.print(bSri);

  ekran.setCursor(0, 10);
  ekran.print(F("A4:")); ekran.print(valA4);
  ekran.setCursor(44, 10);
  ekran.print(F("A5:")); ekran.print(valA5);

  ekran.setCursor(0, 20);
  ekran.print(F("A6:")); ekran.print(valA6);
  ekran.setCursor(44, 20);
  ekran.print(F("A7:")); ekran.print(valA7);

  ekran.drawFastHLine(0, 30, 84, BLACK);
  ekran.setCursor(0, 34);
  ekran.print(F("D34567: "));
  ekran.print(d3); ekran.print(d4);
  ekran.print(d5); ekran.print(d6);
  ekran.print(d7);
  ekran.display();
}
