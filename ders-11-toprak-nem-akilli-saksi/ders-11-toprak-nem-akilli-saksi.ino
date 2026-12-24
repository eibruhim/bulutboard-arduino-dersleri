/**
 * Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi
 *
 * Saksı toprağındaki nem oranını ölçer (%0 = kuru, %100 = ıslak):
 *  - Nokia 5110 ekranda bitki durumu, nem yüzdesi, bar grafik ve
 *    duygusal yüz ifadesi (mutlu / nötr / susuz!) çizer.
 *  - Rengarenk Bulutcuk:
 *      < %30 (Kuru)  : Kırmızı + Sokak Lambası yanıp söner + kısa bip
 *      %30–%65 (İyi) : Yeşil
 *      > %65 (Islak) : Mavi
 *
 * ÖNEMLİ BAKIM UYARISI:
 * Sürekli toprakta bırakılan metal problar elektroliz nedeniyle oksitlenir.
 * Ölçüm aralıklarını uzun tutun ve deney sonrası probları kurulayın!
 *
 * Bağlantılar:
 *  - Toprak Nem Bulutcuk    -> Port B (Mavi, A6)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı, D5~)
 *  - Rengarenk Bulutcuk     -> Port E (Mor,  D6)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_TOPRAK      = A6; // Port B (A6)
constexpr uint8_t PIN_SOKAK_LAMBA = 5;  // Port D (D5~)
constexpr uint8_t PIN_RENGARENK   = 6;  // Port E (D6)
constexpr uint8_t PIN_BUZZER      = 2;

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

// KALİBRASYON DEĞERLERİ:
// Çoğu dirençsel sensörde HAVADA (tam kuru) değer ~900-1023,
// ISLAK toprakta/suda değer ~250-450 civarındadır.
// Seri Monitör'de kendi ölçümlerinizi görüp gerekirse güncelleyin!
constexpr int KURU_DEGER  = 980;
constexpr int ISLAK_DEGER = 320;

unsigned long sonUyariMs = 0;

int nemOkuYuzde(int* hamOut) {
  long toplam = 0;
  for (int i = 0; i < 10; i++) {
    toplam += analogRead(PIN_TOPRAK);
    delay(4);
  }
  int ham = (int)(toplam / 10);
  *hamOut = ham;
  return constrain(map(ham, KURU_DEGER, ISLAK_DEGER, 0, 100), 0, 100);
}

// Yüz ifadesi çizici (merkez cx, cy)
void yuzCiz(int cx, int cy, int ruhHali) {
  ekran.drawCircle(cx, cy, 11, BLACK);
  ekran.fillCircle(cx - 4, cy - 3, 1, BLACK);
  ekran.fillCircle(cx + 4, cy - 3, 1, BLACK);

  if (ruhHali == 1) {
    // Mutlu (gülücük)
    ekran.drawLine(cx - 4, cy + 3, cx - 2, cy + 5, BLACK);
    ekran.drawLine(cx - 2, cy + 5, cx + 2, cy + 5, BLACK);
    ekran.drawLine(cx + 2, cy + 5, cx + 4, cy + 3, BLACK);
  } else if (ruhHali == 0) {
    // Düz ağız
    ekran.drawFastHLine(cx - 4, cy + 4, 9, BLACK);
  } else {
    // Susamış / üzgün
    ekran.drawLine(cx - 4, cy + 6, cx - 2, cy + 4, BLACK);
    ekran.drawLine(cx - 2, cy + 4, cx + 2, cy + 4, BLACK);
    ekran.drawLine(cx + 2, cy + 4, cx + 4, cy + 6, BLACK);
  }
}

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) {
  uint32_t renk = halka.Color(r, g, b);
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);
  halka.show();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);

  halka.begin();
  halka.setBrightness(35);

  Serial.println(F("Ders 11: Akilli Bitki Takip Sistemi hazir!"));
}

void loop() {
  int hamDeger = 0;
  int nemYuzde = nemOkuYuzde(&hamDeger);

  int ruhHali = 1;
  const char* mesaj = "IYI";

  if (nemYuzde < 30) {
    ruhHali = -1;
    mesaj = "SULA!";
    halkaRenk(255, 0, 0);
    // Dikkat çekici yanıp sönen uyarı ışığı + seyrek bip
    digitalWrite(PIN_SOKAK_LAMBA, ((millis() / 500) % 2 == 0) ? HIGH : LOW);
    if (millis() - sonUyariMs >= 4000) {
      sonUyariMs = millis();
      tone(PIN_BUZZER, 700, 100);
    }
  } else if (nemYuzde <= 65) {
    ruhHali = 1;
    mesaj = "MUTLU";
    halkaRenk(0, 220, 40);
    digitalWrite(PIN_SOKAK_LAMBA, LOW);
  } else {
    ruhHali = 0;
    mesaj = "ISLAK";
    halkaRenk(0, 100, 255);
    digitalWrite(PIN_SOKAK_LAMBA, LOW);
  }

  // LCD ekran çizimi
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("AKILLI SAKSI"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  yuzCiz(15, 25, ruhHali);

  ekran.setTextSize(2);
  ekran.setCursor(32, 14);
  ekran.print(nemYuzde);
  ekran.setTextSize(1);
  ekran.print(F("%"));

  ekran.setCursor(34, 31);
  ekran.print(mesaj);

  // Alt bar grafik
  int barW = map(nemYuzde, 0, 100, 0, 80);
  ekran.drawRect(0, 41, 84, 7, BLACK);
  ekran.fillRect(2, 43, barW, 3, BLACK);
  ekran.display();

  Serial.print(F("Ham="));
  Serial.print(hamDeger);
  Serial.print(F(" | Nem=%"));
  Serial.print(nemYuzde);
  Serial.print(F(" | Durum="));
  Serial.println(mesaj);

  delay(500);
}
