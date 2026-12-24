/**
 * Ders 12 — Sıvı Algılayıcı Bulutcuk ile Su Seviyesi ve Taşma Alarmı
 *
 * Sıvı Algılayıcı Bulutcuk sensörünü Port D (A7 — yalnızca analog!)
 * üzerinde okuyarak su deposundaki seviyeyi 5 kademede takip eder:
 *   0: BOŞ    (Trafik: kapalı)
 *   1: DÜŞÜK  (Trafik: yeşil)
 *   2: ORTA   (Trafik: yeşil + sarı)
 *   3: YÜKSEK (Trafik: sarı)
 *   4: TAŞMA! (Trafik: kırmızı yanıp söner + buzzer alarm)
 *
 * Nokia 5110 ekranda içi gerçek zamanlı dolan animasyonlu su deposu çizer.
 *
 * Bağlantılar:
 *  - Sıvı Algılayıcı Bulutcuk -> Port D (Sarı, A7 — sadece analogRead!)
 *  - Trafik Lambası Bulutcuk  -> Port E (Mor,  D6)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_SIVI   = A7; // Port D analog pini (A7)
constexpr uint8_t PIN_TRAFIK = 6;  // Port E (D6)
constexpr uint8_t PIN_BUZZER = 2;

Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800);

// Sensörün ıslak maksimum okuması (kuru=0, tam daldırılı=yaklaşık 500-700)
constexpr int SIVI_MAKS_ADC = 620;

unsigned long sonAlarmMs = 0;

int siviOku() {
  long toplam = 0;
  for (int i = 0; i < 10; i++) {
    toplam += analogRead(PIN_SIVI);
    delay(3);
  }
  return (int)(toplam / 10);
}

void trafikGoster(bool krm, bool sri, bool ysl) {
  trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0);
  trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0);
  trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0);
  trafik.show();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);

  trafik.begin();
  trafik.setBrightness(50);
  trafikGoster(false, false, false);

  Serial.println(F("Ders 12: Su Seviyesi ve Tasma Alarmi hazir!"));
}

void loop() {
  int ham = siviOku();
  int yuzde = constrain(map(ham, 40, SIVI_MAKS_ADC, 0, 100), 0, 100);

  const char* durum = "BOS";
  bool flas = ((millis() / 250) % 2 == 0);

  if (yuzde < 5) {
    durum = "BOS";
    trafikGoster(false, false, false);
    noTone(PIN_BUZZER);
  } else if (yuzde < 35) {
    durum = "DUSUK";
    trafikGoster(false, false, true);
    noTone(PIN_BUZZER);
  } else if (yuzde < 65) {
    durum = "ORTA";
    trafikGoster(false, true, true);
    noTone(PIN_BUZZER);
  } else if (yuzde < 85) {
    durum = "YUKSEK";
    trafikGoster(false, true, false);
    noTone(PIN_BUZZER);
  } else {
    durum = "TASMA!";
    trafikGoster(flas, false, false);
    if (millis() - sonAlarmMs >= 500) {
      sonAlarmMs = millis();
      tone(PIN_BUZZER, flas ? 1600 : 1100, 180);
    }
  }

  // Nokia 5110 — animasyonlu su deposu
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("SU DEPOSU"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  // Sol tarafta depo çerçevesi (26x34 piksel)
  ekran.drawRect(4, 12, 26, 34, BLACK);
  int dolulukH = map(yuzde, 0, 100, 0, 30);
  if (dolulukH > 0) {
    ekran.fillRect(6, 44 - dolulukH, 22, dolulukH, BLACK);
  }

  // Sağ tarafta metinsel veriler
  ekran.setTextSize(2);
  ekran.setCursor(36, 13);
  ekran.print(yuzde);
  ekran.setTextSize(1);
  ekran.print(F("%"));

  ekran.setCursor(36, 31);
  ekran.print(durum);

  ekran.setCursor(36, 40);
  ekran.print(F("ADC:"));
  ekran.print(ham);
  ekran.display();

  Serial.print(F("ADC="));
  Serial.print(ham);
  Serial.print(F(" | Seviye=%"));
  Serial.print(yuzde);
  Serial.print(F(" | Durum="));
  Serial.println(durum);

  delay(200);
}
