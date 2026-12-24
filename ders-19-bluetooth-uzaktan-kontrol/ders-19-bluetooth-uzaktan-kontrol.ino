/**
 * Ders 19 — Bluetooth Bulutcuk (HC-06) ile Telefonla Kablosuz Kontrol
 *
 * Android telefonunuzdaki "Serial Bluetooth Terminal" uygulamasıyla
 * Bulut Board'u kablosuz kontrol etmenizi sağlayan tam bir komut protokolü!
 *
 * !! ÖNEMLİ YÜKLEME UYARISI !!
 * Bluetooth Bulutcuk D0 (RX) ve D1 (TX) pinlerini USB ile paylaşır.
 * 1) ÖNCE Bluetooth modülünü ÇIKARIN
 * 2) Kodu Arduino IDE'den YÜKLEYİN
 * 3) Yükleme bitince Bluetooth modülünü üst sol 4'lü yuvaya GERİ TAKIN!
 *
 * Desteklenen komutlar (satır sonu '\n' ile):
 *   LED:1 / LED:0          -> Mavi LED (D13) aç/kapa
 *   ROLE:1 / ROLE:0        -> Röle Bulutcuk (Port A, D4) aç/kapa
 *   LAMBA:0..255           -> Sokak Lambası (Port D, D5~) PWM parlaklık
 *   RENK:R,G,B             -> Rengarenk Bulutcuk (Port E, D6) örn. RENK:255,0,120
 *   SES                    -> Buzzer kısa melodi çalar
 *   DURUM                  -> Tüm durum bilgisini telefona geri gönderir
 *   YARDIM                 -> Komut listesini telefona gönderir
 *
 * Bağlantılar:
 *  - Bluetooth Bulutcuk (HC-06) -> Üst sol özel 4'lü yuva (D0/D1, 5V, GND)
 *  - Röle Bulutcuk              -> Port A (Yeşil, D4)
 *  - Sokak Lambası Bulutcuk     -> Port D (Sarı,  D5~ PWM)
 *  - Rengarenk Bulutcuk         -> Port E (Mor,   D6)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_ROLE   = 4;  // Port A (D4)
constexpr uint8_t PIN_LAMBA  = 5;  // Port D (D5~ PWM)
constexpr uint8_t PIN_HALKA  = 6;  // Port E (D6)
constexpr uint8_t PIN_LED    = 13;
constexpr uint8_t PIN_BUZZER = 2;

constexpr bool ROLE_AKTIF_HIGH = true;

Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800);

char tampon[36];
uint8_t tamponIdx = 0;
bool tamponTasti = false; // Aşırı uzun/gürültülü satır koruması

bool ledDurum = false;
bool roleDurum = false;
uint8_t lambaPwm = 0;
uint8_t sonR = 0, sonG = 0, sonB = 0;
char sonKomut[16] = "HAZIR";

void ekraniGuncelle() {
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("BLUETOOTH HC06"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  ekran.setCursor(0, 12);
  ekran.print(F("Son: "));
  ekran.println(sonKomut);

  ekran.setCursor(0, 22);
  ekran.print(F("LED:"));
  ekran.print(ledDurum ? F("AC") : F("KP"));
  ekran.print(F(" ROL:"));
  ekran.print(roleDurum ? F("AC") : F("KP"));

  ekran.setCursor(0, 32);
  ekran.print(F("Lamba PWM: "));
  ekran.println(lambaPwm);

  ekran.setCursor(0, 41);
  ekran.print(F("RGB:"));
  ekran.print(sonR); ekran.print(',');
  ekran.print(sonG); ekran.print(',');
  ekran.print(sonB);
  ekran.display();
}

void halkaAyarla(uint8_t r, uint8_t g, uint8_t b) {
  sonR = r; sonG = g; sonB = b;
  uint32_t renk = halka.Color(r, g, b);
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);
  halka.show();
}

void komutIsle(char* satir) {
  // Büyük harfe çevir (küçük harf yazsa bile çalışsın!)
  for (char* p = satir; *p; p++) {
    if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');
  }
  strncpy(sonKomut, satir, 15);
  sonKomut[15] = '\0';

  if (strcmp(satir, "LED:1") == 0) {
    ledDurum = true;
    digitalWrite(PIN_LED, HIGH);
    Serial.println(F("OK LED ACIK"));
  } else if (strcmp(satir, "LED:0") == 0) {
    ledDurum = false;
    digitalWrite(PIN_LED, LOW);
    Serial.println(F("OK LED KAPALI"));
  } else if (strcmp(satir, "ROLE:1") == 0) {
    roleDurum = true;
    digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? HIGH : LOW);
    Serial.println(F("OK ROLE ACIK"));
  } else if (strcmp(satir, "ROLE:0") == 0) {
    roleDurum = false;
    digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH);
    Serial.println(F("OK ROLE KAPALI"));
  } else if (strncmp(satir, "LAMBA:", 6) == 0) {
    char* sonPtr = nullptr;
    long val = strtol(satir + 6, &sonPtr, 10);
    if (sonPtr == satir + 6 || *sonPtr != '\0') {
      Serial.println(F("HATA: LAMBA:0..255 kullanin"));
    } else {
      lambaPwm = (uint8_t)constrain(val, 0L, 255L);
      analogWrite(PIN_LAMBA, lambaPwm);
      Serial.print(F("OK LAMBA PWM="));
      Serial.println(lambaPwm);
    }
  } else if (strncmp(satir, "RENK:", 5) == 0) {
    int r = 0, g = 0, b = 0;
    if (sscanf(satir + 5, "%d,%d,%d", &r, &g, &b) == 3) {
      r = constrain(r, 0, 255);
      g = constrain(g, 0, 255);
      b = constrain(b, 0, 255);
      halkaAyarla((uint8_t)r, (uint8_t)g, (uint8_t)b);
      Serial.println(F("OK RENK AYARLANDI"));
    } else {
      Serial.println(F("HATA: RENK:R,G,B kullanin"));
    }
  } else if (strcmp(satir, "SES") == 0) {
    tone(PIN_BUZZER, 523, 80); delay(100);
    tone(PIN_BUZZER, 659, 80); delay(100);
    tone(PIN_BUZZER, 784, 120); delay(140);
    noTone(PIN_BUZZER);
    Serial.println(F("OK SES CALDI"));
  } else if (strcmp(satir, "DURUM") == 0) {
    Serial.print(F("DURUM | LED=")); Serial.print(ledDurum);
    Serial.print(F(" ROLE=")); Serial.print(roleDurum);
    Serial.print(F(" LAMBA=")); Serial.print(lambaPwm);
    Serial.print(F(" RGB="));
    Serial.print(sonR); Serial.print(',');
    Serial.print(sonG); Serial.print(',');
    Serial.println(sonB);
  } else if (strcmp(satir, "YARDIM") == 0) {
    Serial.println(F("LED:1/0 ROLE:1/0 LAMBA:0..255 RENK:R,G,B SES DURUM"));
  } else if (satir[0] != '\0') {
    Serial.print(F("BILINMEYEN: "));
    Serial.println(satir);
  }

  ekraniGuncelle();
}

void setup() {
  // HC-06 varsayılan haberleşme hızı: 9600 baud
  Serial.begin(9600);

  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_ROLE, OUTPUT);
  digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH);
  pinMode(PIN_LAMBA, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  halka.begin();
  halka.setBrightness(40);
  halkaAyarla(0, 80, 180);

  ekran.begin();
  ekran.setContrast(55);
  ekraniGuncelle();

  Serial.println(F("Bulut Board Bluetooth Hazir! YARDIM yazin."));
}

void loop() {
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      if (tamponTasti) {
        Serial.println(F("HATA: Komut cok uzun!"));
        tamponTasti = false;
      } else {
        tampon[tamponIdx] = '\0';
        komutIsle(tampon);
      }
      tamponIdx = 0;
    } else if (tamponIdx < sizeof(tampon) - 1) {
      tampon[tamponIdx++] = c;
    } else {
      tamponTasti = true; // Satır sonu gelene kadar geri kalanı güvenle at
    }
  }
}
