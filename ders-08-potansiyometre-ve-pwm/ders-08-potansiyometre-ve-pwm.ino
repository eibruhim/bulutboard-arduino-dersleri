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
