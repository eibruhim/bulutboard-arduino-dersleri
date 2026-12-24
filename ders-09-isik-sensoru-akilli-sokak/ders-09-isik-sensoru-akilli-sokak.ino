/**
 * Ders 09 — Işık Bulutcuk (LDR) ile Otomatik Akıllı Sokak Lambası
 *
 * Ortam aydınlığını LDR (Işık Bulutcuk) ile ölçer:
 *  - Histerezis (Schmitt Trigger) sayesinde alacakaranlıkta lambanın
 *    titreyerek yanıp sönmesini engeller!
 *  - Karanlık çöktükçe Sokak Lambası PWM ile yumuşakça parlar.
 *  - Rengarenk Bulutcuk ortam durumunu renkli gösterir:
 *      Aydınlık -> Turkuaz/Mavi (gündüz)
 *      Alacakaranlık -> Kehribar
 *      Karanlık -> Sıcak beyaz / sarı
 *
 * Bağlantılar:
 *  - Işık Bulutcuk          -> Port B (Mavi, A6)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı, D5~ PWM)
 *  - Rengarenk Bulutcuk     -> Port E (Mor,  D6)
 */

#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_LDR         = A6; // Port B (A6 - analog)
constexpr uint8_t PIN_SOKAK_LAMBA = 5;  // Port D (D5~ PWM)
constexpr uint8_t PIN_RENGARENK   = 6;  // Port E (D6)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

// KALİBRASYON: Seri Monitör'de oda ışığı ve elinizle kapattığınız değerlere bakın!
// Bazı LDR modüllerinde karanlıkta değer DÜŞER, bazılarında YÜKSELİR.
constexpr bool KARANLIKTA_DUSUK = true;
constexpr int ESIK_KARANLIK     = 380; // Bunun altına inince lamba AÇILIR
constexpr int ESIK_AYDINLIK     = 520; // Bunun üstüne çıkınca lamba KAPANIR (histerezis!)

bool geceModu = false;

int isikOkuOrtalama() {
  long toplam = 0;
  for (int i = 0; i < 8; i++) {
    toplam += analogRead(PIN_LDR);
    delay(4);
  }
  return (int)(toplam / 8);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  halka.begin();
  halka.setBrightness(35);

  Serial.println(F("Ders 09: Akilli Sokak Lambasi (LDR + Histerezis)"));
  Serial.println(F("Sensorun uzerini elinizle kapatip test edin."));
}

void loop() {
  int ham = isikOkuOrtalama();
  // Modül yönüne göre normalize: 0 = zifiri karanlık, 1023 = çok aydınlık
  int aydinlik = KARANLIKTA_DUSUK ? ham : (1023 - ham);

  // Histerezisli gece/gündüz kararı
  if (!geceModu && aydinlik < ESIK_KARANLIK) {
    geceModu = true;
  } else if (geceModu && aydinlik > ESIK_AYDINLIK) {
    geceModu = false;
  }

  int lambaPwm = 0;
  uint32_t halkaRenk;

  if (geceModu) {
    // Karanlık arttıkça parlaklık artar (ters orantı)
    lambaPwm = constrain(map(aydinlik, 50, ESIK_AYDINLIK, 255, 60), 60, 255);
    halkaRenk = halka.Color(255, 190, 80); // Sıcak gece ışığı
  } else {
    lambaPwm = 0;
    halkaRenk = halka.Color(0, 140, 220);  // Gündüz göstergesi
  }

  analogWrite(PIN_SOKAK_LAMBA, lambaPwm);
  for (uint8_t i = 0; i < 4; i++) {
    halka.setPixelColor(i, halkaRenk);
  }
  halka.show();

  Serial.print(F("Ham="));
  Serial.print(ham);
  Serial.print(F(" | Aydinlik="));
  Serial.print(aydinlik);
  Serial.print(F(" | Mod="));
  Serial.print(geceModu ? F("GECE ") : F("GUNDUZ"));
  Serial.print(F(" | PWM="));
  Serial.println(lambaPwm);

  delay(200);
}
