# Ekstra Proje 02 — Refleks ve Reaksiyon Süresi Oyunu (1 veya 2 Oyuncu)

[⬅️ Ekstra 01: Mors Verici](../01-mors-mesaj-gonderici/README.md) | [🏠 Ana Sayfa](../../README.md) | [➡️ Ekstra 03: Kalibrasyon Aracı](../03-sensor-kalibrasyon-araci/README.md)

## 🎯 Projenin Amacı
Milisaniye hassasiyetinde refleks ölçen, **erken basma (FAUL)** algılayan ve rekor süreyi **EEPROM** bellekte kalıcı saklayan tek veya iki oyunculu bir yarışma oyunu geliştirmek.

## 🧩 Kullanılan Modüller
- **Bulut Board Ana Kart:** Nokia 5110 LCD (`D8–D12`), Buzzer (`D2`), Mavi LED (`D13`), Yeşil (`A0`), Mavi (`A1`), Sarı (`A3`) butonlar
- *(Opsiyonel)* **Rengarenk Bulutcuk** → **Port E (Mor, `D6`)**

## 🖥️ Beklenen Seri Monitör Çıktısı
```text
Ekstra 02: Reaksiyon Oyunu hazir!
Kazanan: O1 | Sure: 243 ms
FAUL: Erken basildi!
```

## 🔍 Öne Çıkan Mühendislik Detayları
- `random(1500, 4500)` ile her turda tahmin edilemeyen bekleme süresi (başlangıç tohumu boşta duran `A6` analog gürültüsünden alınır!).
- `EEPROM.update()` ve `EEPROM.put()` ile 2 baytlık `uint16_t` rekor elektrik kesilse bile kaybolmaz.
- `Ders 15` (`0–1` adresleri) ile çakışmasın diye bu proje `10–12` EEPROM adreslerini kullanır!

## 💻 Tam Arduino Kodu

📄 Dosya: [02-reaksiyon-oyunu.ino](02-reaksiyon-oyunu.ino)

```cpp
/**
 * Ekstra Proje 02 — Refleks ve Reaksiyon Süresi Oyunu (1 veya 2 Oyuncu)
 *
 * Ekran "HAZIR..." derken rastgele 1.5 - 4.5 saniye bekler.
 * Rengarenk Halka (ve/veya Buzzer + Mavi LED) "SIMDI!" uyarısı verdiği anda:
 *  - Oyuncu 1: Yeşil butona (A0) basar
 *  - Oyuncu 2: Mavi butona (A1) basar (tek başına oynarken sadece Yeşil!)
 *
 * İlk basanın reaksiyon süresi milisaniye (ms) cinsinden Nokia 5110 LCD'de
 * gösterilir; erken basana "FAUL!" uyarısı verilir!
 * En iyi süre ATmega328P EEPROM belleğinde kalıcı olarak saklanır.
 *
 * Bağlantı (opsiyonel):
 *  - Rengarenk Bulutcuk -> Port E (Mor, D6) (takılı değilse de LCD+Buzzer+LED ile çalışır!)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>
#include <EEPROM.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_HALKA   = 6;  // Port E (D6) — opsiyonel
constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_LED     = 13;
constexpr uint8_t PIN_OYUNCU1 = A0; // Yeşil buton
constexpr uint8_t PIN_OYUNCU2 = A1; // Mavi buton
constexpr uint8_t PIN_BASLA   = A3; // Sarı buton: yeni tur

Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800);

constexpr int EEPROM_IMZA_ADR = 10;
constexpr int EEPROM_REKOR_ADR = 11; // 2 bayt (uint16_t)
constexpr uint8_t EEPROM_IMZA  = 0xC4;

uint16_t enIyiMs = 9999;

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) {
  uint32_t renk = halka.Color(r, g, b);
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);
  halka.show();
}

uint16_t rekorOku() {
  if (EEPROM.read(EEPROM_IMZA_ADR) != EEPROM_IMZA) return 9999;
  uint16_t v = 0;
  EEPROM.get(EEPROM_REKOR_ADR, v);
  return (v == 0 || v > 9999) ? 9999 : v;
}

void rekorKaydet(uint16_t yeniMs) {
  EEPROM.update(EEPROM_IMZA_ADR, EEPROM_IMZA);
  EEPROM.put(EEPROM_REKOR_ADR, yeniMs);
}

void beklemeEkrani() {
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(15, 0);
  ekran.print(F("REAKSIYON"));
  ekran.drawFastHLine(0, 9, 84, BLACK);
  ekran.setCursor(0, 14);
  ekran.print(F("O1:YSL  O2:MVI"));
  ekran.setCursor(2, 26);
  ekran.print(F("Rekor: "));
  if (enIyiMs >= 9999) ekran.print(F("---"));
  else { ekran.print(enIyiMs); ekran.print(F("ms")); }
  ekran.setCursor(2, 39);
  ekran.print(F("SARI: BASLAT"));
  ekran.display();
}

void sonucGoster(const __FlashStringHelper* kazanan, unsigned long sureMs, bool yeniRekor) {
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(kazanan);
  ekran.drawFastHLine(0, 9, 84, BLACK);
  ekran.setTextSize(2);
  ekran.setCursor(4, 14);
  ekran.print(sureMs);
  ekran.setTextSize(1);
  ekran.print(F("ms"));
  ekran.setCursor(0, 32);
  if (yeniRekor) ekran.print(F("YENI REKOR!"));
  else { ekran.print(F("Rekor: ")); ekran.print(enIyiMs); ekran.print(F("ms")); }
  ekran.setCursor(0, 40);
  ekran.print(F("SARI: TEKRAR"));
  ekran.display();
}

void turOyna() {
  // 1) Hazırlık fazı (rastgele bekleme)
  halkaRenk(255, 160, 0); // Sarı = hazırlan
  digitalWrite(PIN_LED, LOW);
  ekran.clearDisplay();
  ekran.setTextSize(2);
  ekran.setCursor(6, 10);
  ekran.print(F("HAZIR"));
  ekran.setTextSize(1);
  ekran.setCursor(6, 32);
  ekran.print(F("Erken basma!"));
  ekran.display();

  unsigned long beklemeMs = (unsigned long)random(1500, 4500);
  unsigned long baslangic = millis();
  while (millis() - baslangic < beklemeMs) {
    if (digitalRead(PIN_OYUNCU1) == LOW || digitalRead(PIN_OYUNCU2) == LOW) {
      bool o1 = (digitalRead(PIN_OYUNCU1) == LOW);
      halkaRenk(255, 0, 0);
      tone(PIN_BUZZER, 200, 350);
      ekran.clearDisplay();
      ekran.setTextSize(2);
      ekran.setCursor(10, 8);
      ekran.print(F("FAUL!"));
      ekran.setTextSize(1);
      ekran.setCursor(2, 30);
      ekran.print(o1 ? F("O1 erken basti!") : F("O2 erken basti!"));
      ekran.display();
      Serial.println(F("FAUL: Erken basildi!"));
      delay(1500);
      halkaRenk(0, 0, 0);
      beklemeEkrani();
      return;
    }
  }

  // 2) BAŞLA!
  halkaRenk(0, 255, 0);
  digitalWrite(PIN_LED, HIGH);
  tone(PIN_BUZZER, 1400, 90);
  ekran.clearDisplay();
  ekran.setTextSize(2);
  ekran.setCursor(8, 16);
  ekran.print(F("BAS!!"));
  ekran.display();

  unsigned long tetikMs = millis();
  int kazanan = 0;
  while (kazanan == 0 && (millis() - tetikMs < 5000)) {
    if (digitalRead(PIN_OYUNCU1) == LOW) kazanan = 1;
    else if (digitalRead(PIN_OYUNCU2) == LOW) kazanan = 2;
  }
  unsigned long tepkiMs = millis() - tetikMs;
  digitalWrite(PIN_LED, LOW);

  if (kazanan == 0) {
    halkaRenk(0, 0, 180);
    sonucGoster(F("ZAMAN ASIMI"), 5000, false);
  } else {
    halkaRenk(kazanan == 1 ? 0 : 0, kazanan == 1 ? 255 : 100, kazanan == 1 ? 60 : 255);
    tone(PIN_BUZZER, 880, 100); delay(110);
    tone(PIN_BUZZER, 1175, 140);
    bool rekor = (tepkiMs < enIyiMs);
    if (rekor) {
      enIyiMs = (uint16_t)tepkiMs;
      rekorKaydet(enIyiMs);
    }
    Serial.print(F("Kazanan: O")); Serial.print(kazanan);
    Serial.print(F(" | Sure: ")); Serial.print(tepkiMs); Serial.println(F(" ms"));
    sonucGoster(kazanan == 1 ? F("O1 (YSL) KAZ!") : F("O2 (MVI) KAZ!"), tepkiMs, rekor);
  }
  delay(800);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_OYUNCU1, INPUT_PULLUP);
  pinMode(PIN_OYUNCU2, INPUT_PULLUP);
  pinMode(PIN_BASLA, INPUT_PULLUP);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  randomSeed(analogRead(A6));

  enIyiMs = rekorOku();
  halka.begin();
  halka.setBrightness(40);
  halkaRenk(0, 0, 0);

  ekran.begin();
  ekran.setContrast(55);
  beklemeEkrani();

  Serial.println(F("Ekstra 02: Reaksiyon Oyunu hazir!"));
}

void loop() {
  if (digitalRead(PIN_BASLA) == LOW) {
    delay(200);
    turOyna();
  }
}
```

## 🚀 Kendin Dene
1. 3 tur üzerinden puan sayan "Turnuva Modu" ekleyin.
2. `Ders 04` Makey pad'lerini timsah kabloyla bağlayıp ellerinizle değil 2 farklı metal kaşığa vurarak oynayın!

[⬅️ Ekstra 01: Mors Verici](../01-mors-mesaj-gonderici/README.md) | [🏠 Ana Sayfa](../../README.md) | [➡️ Ekstra 03: Kalibrasyon Aracı](../03-sensor-kalibrasyon-araci/README.md)
