/**
 * Ders 08 — Potansiyometre (POT) ile Parlaklık, Renk ve Ses Kontrolü
 *
 * Çevirmeli potansiyometre düğmesini çevirdikçe sokak lambası parlaklığı,
 * Rengarenk halkanın rengi ve (yeşil butona basınca) buzzer sesi değişir!
 */

#include <Adafruit_NeoPixel.h> // Rengarenk halkayı süren kütüphaneyi ekle

constexpr uint8_t PIN_POT         = A6; // Potansiyometre pini (Port B = A6, sadece analog!)
constexpr uint8_t PIN_SOKAK_LAMBA = 5; // Sokak lambası pini (Port D = D5, PWM destekli)
constexpr uint8_t PIN_RENGARENK   = 6; // Rengarenk Bulutcuk pini (Port E = D6)
constexpr uint8_t PIN_BUZZER      = 2; // Buzzer pini (2)
constexpr uint8_t PIN_SES_BTN     = A0; // Yeşil buton: basılı tutunca ses çıkar (teremin!)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li Rengarenk halkayı tanıt

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambası pinini çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer pinini çıkış yap
  pinMode(PIN_SES_BTN, INPUT_PULLUP); // Yeşil butonu iç yay dirençli giriş yap

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(40); // USB dostu parlaklık: 40/255

  Serial.println(F("ADC\tPWM\tVoltaj_mV")); // Serial Plotter için 3 sütun başlığı yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  int hamDeger = analogRead(PIN_POT); // Potansiyometreyi 0 (sol uç) ile 1023 (sağ uç) arasında oku

  long voltajMv = (long)hamDeger * 5000L / 1023L; // Okunan sayıyı milivolt cinsine (0-5000 mV) çevir
  int pwmDeger  = constrain(map(hamDeger, 0, 1023, 0, 255), 0, 255); // 0-1023'ü 0-255 parlaklığa oranla ve sınırda tut

  analogWrite(PIN_SOKAK_LAMBA, pwmDeger); // Sokak lambasını bu parlaklıkta yak

  uint16_t hsvTon = map(hamDeger, 0, 1023, 43690, 0); // POT'u mavi (43690) -> kırmızı (0) renk tonuna çevir
  uint32_t renk = halka.gamma32(halka.ColorHSV(hsvTon)); // Yumuşak ve canlı RGB rengi üret
  for (uint8_t i = 0; i < 4; i++) { // Halkadaki 4 LED'in hepsi için dön
    halka.setPixelColor(i, renk); // LED'e seçilen rengi ver
  } // for döngüsü biter
  halka.show(); // Renkleri halkaya gönder

  if (digitalRead(PIN_SES_BTN) == LOW) { // Yeşil buton basılı tutuluyorsa...
    int frekans = map(hamDeger, 0, 1023, 200, 1400); // ...POT konumunu 200-1400 Hz ses notasına çevir
    tone(PIN_BUZZER, frekans); // ...buzzer'dan o notayı çal!
  } else { // Yeşil buton bırakıldıysa...
    noTone(PIN_BUZZER); // ...sesi sustur
  } // if/else bloğu biter

  Serial.print(hamDeger); // Grafik 1. çizgi: ham ADC değeri
  Serial.print('\t'); // Sütun ayırıcı sekme (TAB)
  Serial.print(pwmDeger); // Grafik 2. çizgi: PWM parlaklık değeri
  Serial.print('\t'); // Sütun ayırıcı sekme (TAB)
  Serial.println(voltajMv / 5); // Grafik 3. çizgi: ölçeğe sığsın diye voltaj/5 ve alt satır

  delay(40); // Grafiğin rahat okunması için 40 ms bekle
} // loop() biter
