/**
 * Ders 17 — Motor Bulutcuk: SG90 Mini Servo Motor ve 5V Mini Fan Kontrolü
 *
 * Motor Bulutcuk üzerinde iki çıkış bulunur:
 *  - 3-pin Servo çıkışı -> SG90 Mini Servo (KAHVE=GND, KIRMIZI=5V, SARI=SİNYAL)
 *  - 2-pin JST Fan çıkışı -> 5V Mini Fan (+ / -)
 *
 * Bu ders iki ayrı kontrol modunu tek bir programda sunar.
 * Sarı Buton (A3) ile modlar arasında geçiş yapabilirsiniz:
 *   MOD 0 (SERVO BARİYER): Potansiyometre (Port B -> A6) açıyı 0°-180° ayarlar.
 *   MOD 1 (AKILLI FAN)   : Sıcaklık (LM35, Port D -> A7) 27°C üstünde fanı hızlandırır!
 *
 * Bağlantılar:
 *  - Motor Bulutcuk (Servo veya Fan takılı) -> Port E (Mor, D6)
 *  - Potansiyometre Bulutcuk (POT)          -> Port B (Mavi, A6)
 *  - Sıcaklık Bulutcuk (LM35)               -> Port D (Sarı, A7)
 *
 * NOT: Aynı anda hem Servo hem Fan sürecekseniz Motor Bulutcuk'un fiziksel
 *      tasarımında iki çıkış ayrı ayrı test edilir; mod geçişinde ilgili
 *      aktüatörü güvenli şekilde devre dışı bırakırız.
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Servo.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);
Servo bariyerServo;

constexpr uint8_t PIN_MOTOR   = 6;  // Port E (Mor, D6~ PWM & Servo)
constexpr uint8_t PIN_POT     = A6; // Port B (A6)
constexpr uint8_t PIN_LM35    = A7; // Port D (A7)
constexpr uint8_t PIN_MOD_BTN = A3; // Sarı buton: Servo <-> Fan modu

constexpr float FAN_DURMA_C     = 25.0f; // Histerezis alt eşiği (fanın titremesini önler)
constexpr float FAN_BASLANGIC_C = 27.0f;
constexpr float FAN_TAM_HIZ_C   = 35.0f;

bool fanModu = false;
bool fanCalisiyor = false;
unsigned long sonBtnMs = 0;

float sicaklikOkuC() {
  long toplam = 0;
  (void)analogRead(PIN_LM35);
  for (int i = 0; i < 16; i++) {
    toplam += analogRead(PIN_LM35);
    delay(2);
  }
  return ((toplam / 16.0f) * 5000.0f / 1024.0f) / 10.0f;
}

void moduUygula(bool yeniFanModu) {
  fanModu = yeniFanModu;
  if (fanModu) {
    // Servo Timer1 kontrolünü bırak, D6'yı PWM fan çıkışı yap
    if (bariyerServo.attached()) {
      bariyerServo.detach();
    }
    pinMode(PIN_MOTOR, OUTPUT);
    analogWrite(PIN_MOTOR, 0);
    Serial.println(F(">> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)"));
  } else {
    analogWrite(PIN_MOTOR, 0);
    bariyerServo.attach(PIN_MOTOR);
    bariyerServo.write(90);
    Serial.println(F(">> MOD: SG90 SERVO (POT -> Aci)"));
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_MOD_BTN, INPUT_PULLUP);

  ekran.begin();
  ekran.setContrast(55);

  moduUygula(false);
  Serial.println(F("Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!"));
  Serial.println(F("SARI buton (A3) ile SERVO <-> FAN gecisi yapin."));
}

void loop() {
  if (digitalRead(PIN_MOD_BTN) == LOW && (millis() - sonBtnMs >= 300)) {
    sonBtnMs = millis();
    moduUygula(!fanModu);
  }

  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);

  if (!fanModu) {
    // --- MOD 0: SG90 SERVO KONTROLÜ ---
    int pot = analogRead(PIN_POT);
    int aci = map(pot, 0, 1023, 0, 180);
    bariyerServo.write(aci);

    ekran.print(F("SERVO MODU"));
    ekran.drawFastHLine(0, 9, 84, BLACK);
    ekran.setTextSize(2);
    ekran.setCursor(16, 14);
    ekran.print(aci);
    ekran.setTextSize(1);
    ekran.print(F(" der"));

    int barW = map(aci, 0, 180, 0, 80);
    ekran.drawRect(0, 32, 84, 6, BLACK);
    ekran.fillRect(2, 34, barW, 2, BLACK);
    ekran.setCursor(0, 40);
    ekran.print(F("SARI: FAN MOD"));

    Serial.print(F("POT=")); Serial.print(pot);
    Serial.print(F(" | Aci=")); Serial.println(aci);
  } else {
    // --- MOD 1: SICAKLIĞA BAĞLI 5V MİNİ FAN ---
    float c = sicaklikOkuC();
    int fanPwm = 0;

    // Histerezis: 27°C üstünde açılır, 25°C altına inince durur (titremeyi önler!)
    if (!fanCalisiyor && c >= FAN_BASLANGIC_C) {
      fanCalisiyor = true;
    } else if (fanCalisiyor && c <= FAN_DURMA_C) {
      fanCalisiyor = false;
    }

    if (fanCalisiyor) {
      // Fanın kalkış torku için en az PWM 110 uygula
      fanPwm = constrain(
        map((int)(c * 10), (int)(FAN_DURMA_C * 10), (int)(FAN_TAM_HIZ_C * 10), 110, 255),
        110, 255
      );
    }
    analogWrite(PIN_MOTOR, fanPwm);
    int hizYuzde = (fanPwm == 0) ? 0 : map(fanPwm, 0, 255, 0, 100);

    ekran.print(F("AKILLI FAN"));
    ekran.drawFastHLine(0, 9, 84, BLACK);
    ekran.setTextSize(2);
    ekran.setCursor(6, 13);
    ekran.print(c, 1);
    ekran.setTextSize(1);
    ekran.print(F("C"));

    ekran.setCursor(0, 31);
    ekran.print(F("Fan: %"));
    ekran.print(hizYuzde);
    ekran.print(fanPwm > 0 ? F(" ACIK") : F(" DURDU"));

    ekran.setCursor(0, 40);
    ekran.print(F("SARI: SERVO"));

    Serial.print(F("Sicaklik=")); Serial.print(c, 1);
    Serial.print(F("C | Fan PWM=")); Serial.println(fanPwm);
  }

  ekran.display();
  delay(80);
}
