# Ekstra Proje 01 — Seri Porttan Mors Mesaj Gönderici

[🏠 Ana Sayfa](../../README.md) | [➡️ Ekstra 02: Reaksiyon Oyunu](../02-reaksiyon-oyunu/README.md)

## 🎯 Projenin Amacı
Arduino **Seri Monitör**'e (`9600 baud`) yazdığınız herhangi bir metni (Türkçe harfler dahil!) **Mavi LED (`D13`)**, **Buzzer (`D2`)** ve **Nokia 5110 LCD** üzerinden canlı Mors alfabesine çevirip gönderen tam donanımlı bir iletişim aracı yapmak.

## 🧩 Kullanılan Modüller
- **Bulut Board Ana Kart:** Mavi LED (`D13`), Buzzer (`D2`), Nokia 5110 LCD (`D8–D12`), Sarı Buton (`A3` — sessiz mod)

## 🖥️ Beklenen Seri Monitör Çıktısı
```text
Ekstra 01: Mors Mesaj Gonderici hazir!
Seri Monitor'e mesaj yazip Enter'a basin (or. SOS, MERHABA).
Gonderiliyor: SOS
S -> ...
O -> ---
S -> ...
```

## 🔍 Öne Çıkan Mühendislik Detayları
- **`PROGMEM` Tablosu:** Tüm `A–Z` ve `0–9` Mors kodları Flash bellekte tutulur (SRAM harcamaz!).
- **UTF-8 Türkçe Dönüşümü:** `ç, ğ, ı, ö, ş, ü` karakterleri (2-baytlı UTF-8) otomatik olarak `C, G, I, O, S, U` karşılığına çevrilir.
- **Taşma Koruması:** 40 karakterden uzun satırlar güvenli şekilde reddedilir.

## 💻 Tam Arduino Kodu

📄 Dosya: [01-mors-mesaj-gonderici.ino](01-mors-mesaj-gonderici.ino)

```cpp
/**
 * Ekstra Proje 01 — Seri Porttan Mors Mesaj Gönderici
 *
 * Seri Monitör'e (9600 baud, Satır Sonu: LF veya CR+LF) istediğiniz mesajı yazın;
 * Bulut Board mesajı hem Mavi LED (D13) hem Buzzer (D2) hem de Nokia 5110
 * ekranında canlı olarak Mors alfabesine çevirip gönderir!
 *
 * Özellikler:
 *  - A-Z ve 0-9 tam Uluslararası Mors tablosu (PROGMEM içinde -> SRAM dostu!)
 *  - Türkçe büyük/küçük harf desteği (ç->c, ğ->g, ı->i, ö->o, ş->s, ü->u)
 *  - Sarı buton (A3): Ses açık/sessiz geçişi
 *  - Tampon taşma koruması (maks 40 karakter)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <avr/pgmspace.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_LED     = 13;
constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_SES_BTN = A3; // Sarı buton: sessiz mod

constexpr int BIRIM_MS = 110; // Mors nokta süresi (küçülünce hızlanır)
constexpr uint16_t FREKANS_HZ = 784; // Sol5

// Harfler A-Z (Flash bellekte)
const char MORS_HARF[26][6] PROGMEM = {
  ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",   // A-I
  ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",  // J-R
  "...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.."          // S-Z
};

// Rakamlar 0-9 (Flash bellekte)
const char MORS_RAKAM[10][6] PROGMEM = {
  "-----", ".----", "..---", "...--", "....-",
  ".....", "-....", "--...", "---..", "----."
};

bool sesAcik = true;
unsigned long sonBtnMs = 0;
char tampon[41];
uint8_t tamponIdx = 0;
bool tamponTasti = false;

void butonKontrol() {
  if (digitalRead(PIN_SES_BTN) == LOW && (millis() - sonBtnMs >= 280)) {
    sonBtnMs = millis();
    sesAcik = !sesAcik;
    Serial.println(sesAcik ? F("Ses: ACIK") : F("Ses: KAPALI"));
  }
}

void ekraniGuncelle(const char* mesaj, char aktifKarakter, const char* kod) {
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("MORS VERICI "));
  ekran.print(sesAcik ? F("S+") : F("S-"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  ekran.setCursor(0, 12);
  ekran.println(mesaj);

  ekran.drawFastHLine(0, 30, 84, BLACK);
  ekran.setTextSize(2);
  ekran.setCursor(2, 33);
  ekran.print(aktifKarakter);
  ekran.setTextSize(1);
  ekran.setCursor(22, 37);
  ekran.print(kod);
  ekran.display();
}

void morsKoduGonder(const char* mesaj, char c) {
  char kod[6] = "";
  if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');

  if (c >= 'A' && c <= 'Z') {
    strcpy_P(kod, MORS_HARF[c - 'A']);
  } else if (c >= '0' && c <= '9') {
    strcpy_P(kod, MORS_RAKAM[c - '0']);
  } else if (c == ' ') {
    ekraniGuncelle(mesaj, '_', "BOSLUK");
    delay(BIRIM_MS * 4);
    return;
  } else {
    return; // Desteklenmeyen noktalama işaretini atla
  }

  ekraniGuncelle(mesaj, c, kod);
  Serial.print(c);
  Serial.print(F(" -> "));
  Serial.println(kod);

  for (uint8_t i = 0; kod[i] != '\0'; i++) {
    butonKontrol();
    int sure = (kod[i] == '.') ? BIRIM_MS : (BIRIM_MS * 3);
    digitalWrite(PIN_LED, HIGH);
    if (sesAcik) tone(PIN_BUZZER, FREKANS_HZ);
    delay(sure);
    digitalWrite(PIN_LED, LOW);
    noTone(PIN_BUZZER);
    delay(BIRIM_MS); // İşaret arası boşluk
  }
  delay(BIRIM_MS * 2); // Harf arası ek boşluk (toplam 3 birim)
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_SES_BTN, INPUT_PULLUP);

  ekran.begin();
  ekran.setContrast(55);
  ekraniGuncelle("Mesaj yazin!", '-', "HAZIR");

  Serial.println(F("Ekstra 01: Mors Mesaj Gonderici hazir!"));
  Serial.println(F("Seri Monitor'e mesaj yazip Enter'a basin (or. SOS, MERHABA)."));
}

void loop() {
  butonKontrol();

  while (Serial.available() > 0) {
    uint8_t b = (uint8_t)Serial.read();
    char c = (char)b;

    // UTF-8 Türkçe 2-baytlı harfleri ASCII karşılığına çevir
    if (b == 0xC3 || b == 0xC4 || b == 0xC5) {
      unsigned long t = millis();
      while (Serial.available() == 0 && (millis() - t < 10)) {}
      if (Serial.available() == 0) continue;
      uint8_t b2 = (uint8_t)Serial.read();
      if (b == 0xC3 && (b2 == 0xA7 || b2 == 0x87)) c = 'C';      // ç / Ç
      else if (b == 0xC4 && (b2 == 0x9F || b2 == 0x9E)) c = 'G'; // ğ / Ğ
      else if (b == 0xC4 && (b2 == 0xB1 || b2 == 0xB0)) c = 'I'; // ı / İ
      else if (b == 0xC3 && (b2 == 0xB6 || b2 == 0x96)) c = 'O'; // ö / Ö
      else if (b == 0xC5 && (b2 == 0x9F || b2 == 0x9E)) c = 'S'; // ş / Ş
      else if (b == 0xC3 && (b2 == 0xBC || b2 == 0x9C)) c = 'U'; // ü / Ü
      else continue;
    }

    if (c == '\r') continue;
    if (c == '\n') {
      if (tamponTasti) {
        Serial.println(F("HATA: Maksimum 40 karakter!"));
        tamponTasti = false;
      } else if (tamponIdx > 0) {
        tampon[tamponIdx] = '\0';
        Serial.print(F("Gonderiliyor: "));
        Serial.println(tampon);
        for (uint8_t i = 0; tampon[i] != '\0'; i++) {
          morsKoduGonder(tampon, tampon[i]);
        }
        ekraniGuncelle(tampon, '*', "BITTI");
      }
      tamponIdx = 0;
    } else if (tamponIdx < sizeof(tampon) - 1) {
      tampon[tamponIdx++] = c;
    } else {
      tamponTasti = true;
    }
  }
}
```

## ⚠️ Sık Yapılan Hatalar
- **Hiçbir şey göndermiyor:** Seri Monitör alt kısmındaki satır sonu ayarının **`Newline` (`LF`)** veya **`Both NL & CR`** olduğundan emin olun (`No line ending` seçiliyse mesaj gönderilmez!).

[🏠 Ana Sayfa](../../README.md) | [➡️ Ekstra 02: Reaksiyon Oyunu](../02-reaksiyon-oyunu/README.md)
