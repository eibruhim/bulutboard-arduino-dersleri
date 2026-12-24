/**
 * Ders 01 — Merhaba Dünya: Mavi LED ve Zamanlama (Mors SOS)
 *
 * Dahili Mavi LED'i (D13) önce klasik Blink (yan-sön) gibi yakıp söndürür,
 * ardından uluslararası yardım çağrısı olan SOS (. . .  - - -  . . .)
 * Mors kodunu ışıkla gönderir.
 *
 * Donanım: Yalnızca Bulut Board ana kart (harici modül gerekmez).
 * Pin:     D13 (PCB baskısı: "LED 13")
 */

constexpr uint8_t PIN_MAVI_LED = 13;

// Mors zamanlama birimi (milisaniye)
constexpr int NOKTA_MS       = 200; // Kısa sinyal (.)
constexpr int CIZGI_MS       = 600; // Uzun sinyal (-)  -> 3 x NOKTA
constexpr int HARF_ARASI_MS  = 600; // Harfler arası bekleme
constexpr int KELIME_ARASI_MS = 1800; // SOS tekrarı öncesi bekleme

// Yardımcı fonksiyon: Belirtilen süre boyunca LED'i yakıp söndürür
void sinyalVer(int sureMs) {
  digitalWrite(PIN_MAVI_LED, HIGH);
  delay(sureMs);
  digitalWrite(PIN_MAVI_LED, LOW);
  delay(NOKTA_MS); // Aynı harfteki işaretler arası boşluk
}

void harfS() {
  for (int i = 0; i < 3; i++) {
    sinyalVer(NOKTA_MS);
  }
}

void harfO() {
  for (int i = 0; i < 3; i++) {
    sinyalVer(CIZGI_MS);
  }
}

void setup() {
  // D13 pinini çıkış olarak ayarla
  pinMode(PIN_MAVI_LED, OUTPUT);

  // Seri monitörden hangi harfin gönderildiğini izleyelim
  Serial.begin(9600);
  Serial.println(F("Ders 01: Mavi LED (D13) - Mors SOS basladi!"));
}

void loop() {
  Serial.println(F("S (. . .)"));
  harfS();
  delay(HARF_ARASI_MS);

  Serial.println(F("O (- - -)"));
  harfO();
  delay(HARF_ARASI_MS);

  Serial.println(F("S (. . .)"));
  harfS();

  Serial.println(F("--- Bekleniyor ---"));
  delay(KELIME_ARASI_MS);
}
