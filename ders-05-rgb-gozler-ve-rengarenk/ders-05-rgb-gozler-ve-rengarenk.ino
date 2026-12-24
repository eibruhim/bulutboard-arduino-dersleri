/**
 * Ders 05 — Adreslenebilir RGB LED'ler: Robot Gözleri ve Rengarenk Halka
 *
 * Bu ders hem ana kart üzerindeki 2x WS2812B Robot Gözü LED'lerini (D13)
 * hem de Port E (D6) üzerine bağlanan Rengarenk Bulutcuk (4x WS2812B halka)
 * modülünü Adafruit_NeoPixel kütüphanesiyle sürer.
 *
 * Buton kontrolleri:
 *  - Yeşil  (A0): Gökkuşağı animasyonu
 *  - Sarı   (A3): Kırmızı/Mavi polis çakarı
 *  - Kırmızı(A2): Sıcak ateş / nefes alma efekti
 *  - Mavi   (A1): Tüm LED'leri kapat
 *
 * Bağlantı:
 *  - Rengarenk Bulutcuk -> Port E (Mor, D6)
 */

#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_GOZLER    = 13; // Robot gözleri (2 LED)
constexpr uint8_t ADET_GOZLER   = 2;

constexpr uint8_t PIN_RENGARENK = 6;  // Port E (Mor, D6) -> Rengarenk Bulutcuk (4 LED)
constexpr uint8_t ADET_HALKA    = 4;

// Buton pinleri
constexpr uint8_t PIN_BTN_YSL = A0;
constexpr uint8_t PIN_BTN_MVI = A1;
constexpr uint8_t PIN_BTN_KRM = A2;
constexpr uint8_t PIN_BTN_SRI = A3;

Adafruit_NeoPixel gozler(ADET_GOZLER, PIN_GOZLER, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel halka(ADET_HALKA, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

enum AnimasyonModu { MOD_GOKKUSAGI, MOD_POLIS, MOD_NEFES, MOD_KAPALI };
AnimasyonModu aktifMod = MOD_GOKKUSAGI;

uint16_t renkAci = 0;
unsigned long sonKareMs = 0;

void hepsiniGoster() {
  gozler.show();
  halka.show();
}

void hepsiniTemizle() {
  gozler.clear();
  halka.clear();
  hepsiniGoster();
}

// 0-65535 arası HSV tonunu RGB renge çevirip her iki şeride uygular
void gokkusagiKare() {
  for (uint8_t i = 0; i < ADET_GOZLER; i++) {
    uint16_t ton = renkAci + (i * 32768UL / ADET_GOZLER);
    gozler.setPixelColor(i, gozler.gamma32(gozler.ColorHSV(ton)));
  }
  for (uint8_t i = 0; i < ADET_HALKA; i++) {
    uint16_t ton = renkAci + (i * 65536UL / ADET_HALKA);
    halka.setPixelColor(i, halka.gamma32(halka.ColorHSV(ton)));
  }
  hepsiniGoster();
  renkAci += 512;
}

void polisKare(bool faz) {
  uint32_t solRenk = faz ? halka.Color(255, 0, 0) : halka.Color(0, 0, 255);
  uint32_t sagRenk = faz ? halka.Color(0, 0, 255) : halka.Color(255, 0, 0);

  gozler.setPixelColor(0, solRenk);
  gozler.setPixelColor(1, sagRenk);

  halka.setPixelColor(0, solRenk);
  halka.setPixelColor(1, solRenk);
  halka.setPixelColor(2, sagRenk);
  halka.setPixelColor(3, sagRenk);
  hepsiniGoster();
}

void nefesKare(uint8_t adim) {
  // 0..255..0 üçgen dalga
  uint8_t seviye = (adim < 128) ? (adim * 2) : ((255 - adim) * 2);
  uint32_t renk = halka.Color(seviye, seviye / 4, 0); // Sıcak kehribar/ateş
  for (uint8_t i = 0; i < ADET_GOZLER; i++) gozler.setPixelColor(i, renk);
  for (uint8_t i = 0; i < ADET_HALKA; i++)  halka.setPixelColor(i, renk);
  hepsiniGoster();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_BTN_YSL, INPUT_PULLUP);
  pinMode(PIN_BTN_MVI, INPUT_PULLUP);
  pinMode(PIN_BTN_KRM, INPUT_PULLUP);
  pinMode(PIN_BTN_SRI, INPUT_PULLUP);

  gozler.begin();
  halka.begin();

  // USB akım güvenliği için parlaklık 40/255 tutulur
  gozler.setBrightness(40);
  halka.setBrightness(40);
  hepsiniTemizle();

  Serial.println(F("Ders 05: Robot Gozleri + Rengarenk Bulutcuk hazir!"));
  Serial.println(F("Yesil=Gokkusagi, Sari=Polis, Kirmizi=Nefes, Mavi=Kapat"));
}

void loop() {
  // Butonlardan anında mod değiştir (delay() olmadığı için gecikme yok!)
  if (digitalRead(PIN_BTN_YSL) == LOW) { aktifMod = MOD_GOKKUSAGI; }
  if (digitalRead(PIN_BTN_SRI) == LOW) { aktifMod = MOD_POLIS; }
  if (digitalRead(PIN_BTN_KRM) == LOW) { aktifMod = MOD_NEFES; }
  if (digitalRead(PIN_BTN_MVI) == LOW) { aktifMod = MOD_KAPALI; hepsiniTemizle(); }

  unsigned long simdi = millis();
  static bool polisFaz = false;
  static uint8_t nefesAdim = 0;

  switch (aktifMod) {
    case MOD_GOKKUSAGI:
      if (simdi - sonKareMs >= 25) {
        sonKareMs = simdi;
        gokkusagiKare();
      }
      break;
    case MOD_POLIS:
      if (simdi - sonKareMs >= 160) {
        sonKareMs = simdi;
        polisFaz = !polisFaz;
        polisKare(polisFaz);
      }
      break;
    case MOD_NEFES:
      if (simdi - sonKareMs >= 20) {
        sonKareMs = simdi;
        nefesKare(nefesAdim++);
      }
      break;
    case MOD_KAPALI:
      break;
  }
}
