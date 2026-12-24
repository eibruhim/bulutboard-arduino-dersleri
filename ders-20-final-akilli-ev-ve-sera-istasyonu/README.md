# Ders 20 — FİNAL PROJESİ: Akıllı Ev ve Akıllı Sera Kontrol İstasyonu

[⬅️ Ders 19](../ders-19-bluetooth-uzaktan-kontrol/README.md) | [🏠 Ana Sayfa](../README.md)

## 🎯 Dersin Amacı
İlk 19 derste öğrendiğiniz **tüm bilgi ve modülleri**, Bulut Board'un gerçek **5 Bulutcuk portu (`A, B, C, D, E`)**, **Bluetooth**, **Nokia 5110 LCD**, **butonlar** ve **Makey acil durdurma** girişiyle gerçek bir mühendislik sistemi halinde birleştirmek!

## 🏗️ İki Gerçek 5-Port Profili

Bulut Board üzerinde fiziksel olarak 5 adet Bulutcuk portu olduğu için bu final projesi tek dosyada **`#define`** ile seçilen **2 eksiksiz profil** içerir:

### Profil 1 — `PROFIL_AKILLI_EV` *(Varsayılan)*
| Port | Modül | Görev |
| --- | --- | --- |
| **Port A (Yeşil, `D4`)** | **Röle Bulutcuk** | Oda lambası / harici düşük voltajlı DC yük |
| **Port B (Mavi, `A6`)** | **Işık Bulutcuk (`LDR`)** | Otomatik gece/gündüz algılama (histerezisli) |
| **Port C (Kırmızı, `A4/A5`)** | **Mesafe Bulutcuk (`HC-SR04`)** | Kapı/garaj yaklaşım algılama |
| **Port D (Sarı, `D5~`)** | **Sokak Lambası Bulutcuk** | PWM dış aydınlatma |
| **Port E (Mor, `D6`)** | **Motor Bulutcuk + SG90 Servo** | Otomatik garaj bariyeri |
| Dahili / Özel Yuva | **Bluetooth (`HC-06`) + LCD + Buzzer + Buton/Makey** | Uzaktan kontrol ve acil durdurma |

### Profil 2 — `PROFIL_AKILLI_SERA`
Koddaki `#define PROFIL_AKILLI_EV` satırını yorum yapıp `#define PROFIL_AKILLI_SERA` satırını aktif edin:

| Port | Modül | Görev |
| --- | --- | --- |
| **Port A (Yeşil, `D4`)** | **Röle Bulutcuk** | Düşük voltajlı sulama pompası |
| **Port B (Mavi, `A6`)** | **Toprak Nem Bulutcuk** | Toprak kuruduğunda otomatik sulama |
| **Port C (Kırmızı, `A5`)** | **Sıcaklık Bulutcuk (`LM35`)** | Sera sıcaklığı ölçümü |
| **Port D (Sarı, `A7`)** | **Sıvı Algılayıcı Bulutcuk** | **Susuz çalışma koruması!** Depo `< %10` ise pompa kilitlenir |
| **Port E (Mor, `D6~`)** | **Motor Bulutcuk + 5V Mini Fan** | `>= 28 °C`'de otomatik havalandırma |
| Dahili / Özel Yuva | **Bluetooth (`HC-06`) + LCD + Buzzer + Buton/Makey** | Telemetri ve acil durdurma |

## 🎮 Kontroller
- **Yeşil Buton / Makey `A0`:** 🚨 Acil durdurma (tüm çıkışları anında keser!)
- **Sarı Buton `A3`:** `OTOMATİK ↔ MANUEL` mod geçişi (acil kilidi de açar)
- **Mavi Buton `A1`:** Manuel modda röleyi aç/kapat
- **Bluetooth (`9600 baud`):** `OTO:1`, `OTO:0`, `ROLE:1`, `ROLE:0`, `ACIL`, `DURUM`

## ⚠️ Güç ve Güvenlik Uyarısı
- 5 modül + servo/fan + Bluetooth birlikte çalıştığında USB portunun akım sınırı (500 mA) aşılabilir. Stabil çalışma için **harici 9 V adaptör veya pil başlığı** kullanın.
- Kodu yüklerken **Bluetooth modülünü çıkarmayı** unutmayın.
- Röleye **yalnızca düşük voltajlı DC (5 V – 12 V)** yük bağlayın!

## 🏆 Tebrikler!
Bu 20 dersi tamamladığınızda **Bulut Board Robotik Kodlama Seti**'ndeki **tüm 9 dahili bileşeni ve 15 Bulutcuk modülünün tamamını** gerçek mühendislik teknikleriyle (debounce, `millis()`, state machine, PWM, histerezis, oversampling, medyan filtresi, `PROGMEM`, `EEPROM`, UART protokolü) kullanmış oldunuz!

## 🔍 Kodun Adım Adım Açıklaması

- `#define PROFIL_AKILLI_EV` / `#define PROFIL_AKILLI_SERA`: Derleme zamanında tek satırla tüm portları ve mantığı seçer; yanlışlıkla ikisini birden açarsanız `#error` ile uyarır!
- **Taşma korumalı Bluetooth tamponu (`tamponTasti`):** Her iki profilde de aktif.
- **Çift katmanlı güvenlik:** `A0` (Yeşil / Makey) acil durdurma kilidi + Sera profilinde **depo `< %10` ise hem otomatik hem manuel modda pompa kilidi**!

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-20-final-akilli-ev-ve-sera-istasyonu.ino](ders-20-final-akilli-ev-ve-sera-istasyonu.ino)

```cpp
/**
 * Ders 20 — FİNAL PROJESİ: Akıllı Ev ve Akıllı Sera Kontrol İstasyonu
 *
 * Bulut Board'un fiziksel 5 Bulutcuk portunu (A, B, C, D, E) %100 verimle
 * kullanan, Bluetooth (HC-06) + Nokia 5110 LCD + Butonlar + Makey Acil Durdurma
 * özellikli İKİ GERÇEK PROFİL:
 *
 *  Aşağıdaki satırdan yalnızca BİRİNİ aktif bırakın:
 *    #define PROFIL_AKILLI_EV    -> Aydınlatma + Park/Kapı Alarmı + Servo Bariyer + Röle
 *    #define PROFIL_AKILLI_SERA  -> Otomatik Sulama + Depo Koruması + LM35 + Soğutma Fanı
 *
 * Bluetooth Komutları (9600 baud, '\n' ile):
 *   OTO:1 / OTO:0   -> Otomasyon modunu aç / manuel moda geç
 *   ROLE:1 / ROLE:0 -> (Manuel modda) Röleyi aç / kapat
 *   DURUM           -> Anlık sensör telemetrisini telefona gönder
 *
 * Acil Durdurma (Makey / Yeşil Buton A0):
 *   Yeşil butona (A0) veya Makey A0 pad'ine dokunmak röleyi/fanı anında kapatır!
 *
 * !! Kod yüklerken Bluetooth modülünü çıkarmayı unutmayın !!
 */

// ====== PROFİL SEÇİMİ (BİRİNİ SEÇİN) ======
#define PROFIL_AKILLI_EV
// #define PROFIL_AKILLI_SERA
// ==========================================

#if defined(PROFIL_AKILLI_EV) && defined(PROFIL_AKILLI_SERA)
  #error "Ayni anda sadece BIR profil secin: PROFIL_AKILLI_EV veya PROFIL_AKILLI_SERA!"
#endif
#if !defined(PROFIL_AKILLI_EV) && !defined(PROFIL_AKILLI_SERA)
  #error "En az BIR profil secin: PROFIL_AKILLI_EV veya PROFIL_AKILLI_SERA!"
#endif

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#ifdef PROFIL_AKILLI_EV
  #include <Servo.h>
#endif

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

// Ortak dahili pinler
constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_LED     = 13;
constexpr uint8_t PIN_BTN_ACIL = A0; // Yeşil buton / Makey acil durdurma
constexpr uint8_t PIN_BTN_MOD  = A3; // Sarı buton: OTO <-> MANUEL
constexpr uint8_t PIN_BTN_ROLE = A1; // Mavi buton: Manuel röle aç/kapa

// Ortak Port A (Yeşil) -> Röle Bulutcuk
constexpr uint8_t PIN_ROLE = 4;
constexpr bool ROLE_AKTIF_HIGH = true;

// Ortak durum değişkenleri
bool otomatikMod = true;
bool roleAcik = false;
bool acilKilit = false;
unsigned long sonBtnMs = 0;
unsigned long sonEkranMs = 0;
unsigned long sonBipMs = 0;

char btTampon[24];
uint8_t btIdx = 0;
bool tamponTasti = false; // Aşırı uzun/gürültülü satır koruması

#ifdef PROFIL_AKILLI_EV
  // --- PROFIL 1: AKILLI EV VE GÜVENLİK (5/5 PORT) ---
  // Port A (D4)     : Röle Bulutcuk (oda lambası / harici yük)
  // Port B (A6)     : Işık Bulutcuk (LDR)
  // Port C (A4, A5) : Mesafe Bulutcuk (HC-SR04)
  // Port D (D5~)    : Sokak Lambası Bulutcuk (PWM dış aydınlatma)
  // Port E (D6)     : Motor Bulutcuk + SG90 Servo (garaj bariyeri)
  constexpr uint8_t PIN_LDR   = A6;
  constexpr uint8_t PIN_TRIG  = A4;
  constexpr uint8_t PIN_ECHO  = A5;
  constexpr uint8_t PIN_LAMBA = 5;
  constexpr uint8_t PIN_SERVO = 6;

  Servo kapiServo;
  int sonMesafeCm = 999;
  int sonIsik = 512;
  uint8_t sonLambaPwm = 0;
  bool kapiAcik = false;

  int mesafeOkuCm() {
    digitalWrite(PIN_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_TRIG, LOW);
    unsigned long us = pulseIn(PIN_ECHO, HIGH, 25000UL);
    if (us == 0) return 999;
    return (int)(us * 0.0343f / 2.0f);
  }
#endif

#ifdef PROFIL_AKILLI_SERA
  // --- PROFIL 2: AKILLI SERA VE İKLİM İSTASYONU (5/5 PORT) ---
  // Port A (D4)  : Röle Bulutcuk (düşük voltajlı sulama pompası)
  // Port B (A6)  : Toprak Nem Bulutcuk
  // Port C (A5)  : Sıcaklık Bulutcuk (LM35)
  // Port D (A7)  : Sıvı Algılayıcı Bulutcuk (depo boşsa pompa KİLİTLENİR!)
  // Port E (D6~) : Motor Bulutcuk + 5V Mini Fan (havalandırma)
  constexpr uint8_t PIN_TOPRAK = A6;
  constexpr uint8_t PIN_LM35   = A5;
  constexpr uint8_t PIN_DEPO   = A7;
  constexpr uint8_t PIN_FAN    = 6;

  int sonNemYuzde = 50;
  int sonDepoYuzde = 50;
  float sonSicaklikC = 24.0f;
  uint8_t sonFanPwm = 0;

  float sicaklikOkuC() {
    long t = 0;
    (void)analogRead(PIN_LM35);
    for (int i = 0; i < 12; i++) { t += analogRead(PIN_LM35); delay(2); }
    return ((t / 12.0f) * 5000.0f / 1024.0f) / 10.0f;
  }

  int ortalamaAnalog(uint8_t pin) {
    long t = 0;
    (void)analogRead(pin);
    for (int i = 0; i < 8; i++) { t += analogRead(pin); delay(2); }
    return (int)(t / 8);
  }
#endif

void roleAyarla(bool acik) {
  roleAcik = acik;
  digitalWrite(PIN_ROLE, (ROLE_AKTIF_HIGH ? acik : !acik) ? HIGH : LOW);
  digitalWrite(PIN_LED, acik ? HIGH : LOW);
}

void guvenliKapat() {
  acilKilit = true;
  otomatikMod = false;
  roleAyarla(false);
#ifdef PROFIL_AKILLI_EV
  sonLambaPwm = 0;
  analogWrite(PIN_LAMBA, 0);
  kapiServo.write(0);
  kapiAcik = false;
#endif
#ifdef PROFIL_AKILLI_SERA
  sonFanPwm = 0;
  analogWrite(PIN_FAN, 0);
#endif
  tone(PIN_BUZZER, 300, 300);
  Serial.println(F("ACIL DURDURMA AKTIF! Mod degistirmek icin SARI (A3)."));
}

void durumGonder() {
#ifdef PROFIL_AKILLI_EV
  Serial.print(F("EV | OTO=")); Serial.print(otomatikMod);
  Serial.print(F(" ISIK=")); Serial.print(sonIsik);
  Serial.print(F(" CM=")); Serial.print(sonMesafeCm);
  Serial.print(F(" LAMBA=")); Serial.print(sonLambaPwm);
  Serial.print(F(" KAPI=")); Serial.print(kapiAcik);
  Serial.print(F(" ROLE=")); Serial.println(roleAcik);
#endif
#ifdef PROFIL_AKILLI_SERA
  Serial.print(F("SERA | OTO=")); Serial.print(otomatikMod);
  Serial.print(F(" SIC=")); Serial.print(sonSicaklikC, 1);
  Serial.print(F(" NEM=%")); Serial.print(sonNemYuzde);
  Serial.print(F(" DEPO=%")); Serial.print(sonDepoYuzde);
  Serial.print(F(" FAN=")); Serial.print(sonFanPwm);
  Serial.print(F(" POMPA=")); Serial.println(roleAcik);
#endif
}

void btKomutIsle(char* s) {
  for (char* p = s; *p; p++) {
    if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');
  }
  if (strcmp(s, "OTO:1") == 0)      { acilKilit = false; otomatikMod = true; Serial.println(F("OK OTO")); }
  else if (strcmp(s, "OTO:0") == 0) { otomatikMod = false; Serial.println(F("OK MANUEL")); }
  else if (strcmp(s, "ROLE:1") == 0 && !otomatikMod && !acilKilit) {
#ifdef PROFIL_AKILLI_SERA
    if (sonDepoYuzde < 10) {
      Serial.println(F("HATA: DEPO BOS! POMPA KILITLI"));
      return;
    }
#endif
    roleAyarla(true);
    Serial.println(F("OK ROLE:1"));
  }
  else if (strcmp(s, "ROLE:0") == 0) { roleAyarla(false); Serial.println(F("OK ROLE:0")); }
  else if (strcmp(s, "ACIL") == 0)  { guvenliKapat(); }
  else if (strcmp(s, "DURUM") == 0) { durumGonder(); }
  else if (s[0] != '\0')            { Serial.println(F("KOMUT: OTO:1/0 ROLE:1/0 ACIL DURUM")); }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_ROLE, OUTPUT);
  roleAyarla(false);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BTN_ACIL, INPUT_PULLUP);
  pinMode(PIN_BTN_MOD, INPUT_PULLUP);
  pinMode(PIN_BTN_ROLE, INPUT_PULLUP);

#ifdef PROFIL_AKILLI_EV
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_LAMBA, OUTPUT);
  kapiServo.attach(PIN_SERVO);
  kapiServo.write(0);
  Serial.println(F("FINAL: AKILLI EV & GUVENLIK PROFILI BASLADI"));
#endif

#ifdef PROFIL_AKILLI_SERA
  pinMode(PIN_FAN, OUTPUT);
  analogWrite(PIN_FAN, 0);
  Serial.println(F("FINAL: AKILLI SERA & IKLIM PROFILI BASLADI"));
#endif

  ekran.begin();
  ekran.setContrast(55);
  tone(PIN_BUZZER, 660, 80); delay(100);
  tone(PIN_BUZZER, 880, 120); delay(140);
  noTone(PIN_BUZZER);
}

void loop() {
  unsigned long simdi = millis();

  // Bluetooth komut okuma (taşma korumalı)
  while (Serial.available() > 0) {
    char c = (char)Serial.read();
    if (c == '\r') continue;
    if (c == '\n') {
      if (tamponTasti) {
        Serial.println(F("HATA: Komut cok uzun!"));
        tamponTasti = false;
      } else {
        btTampon[btIdx] = '\0';
        btKomutIsle(btTampon);
      }
      btIdx = 0;
    } else if (btIdx < sizeof(btTampon) - 1) {
      btTampon[btIdx++] = c;
    } else {
      tamponTasti = true;
    }
  }

  // Acil durdurma (Yeşil buton / Makey A0)
  if (digitalRead(PIN_BTN_ACIL) == LOW && !acilKilit) {
    guvenliKapat();
  }

  // Mod geçişi (Sarı buton A3)
  if (digitalRead(PIN_BTN_MOD) == LOW && (simdi - sonBtnMs >= 300)) {
    sonBtnMs = simdi;
    acilKilit = false;
    otomatikMod = !otomatikMod;
    tone(PIN_BUZZER, 1000, 50);
  }

  // Manuel röle kontrolü (Mavi buton A1)
  if (!otomatikMod && !acilKilit && digitalRead(PIN_BTN_ROLE) == LOW && (simdi - sonBtnMs >= 300)) {
    sonBtnMs = simdi;
#ifdef PROFIL_AKILLI_SERA
    if (!roleAcik && sonDepoYuzde < 10) {
      tone(PIN_BUZZER, 400, 180);
      Serial.println(F("HATA: DEPO BOS! POMPA KILITLI"));
    } else {
      roleAyarla(!roleAcik);
    }
#else
    roleAyarla(!roleAcik);
#endif
  }

  // 250 ms'de bir sensör ve ekran güncelle
  if (simdi - sonEkranMs < 250) return;
  sonEkranMs = simdi;

#ifdef PROFIL_AKILLI_EV
  sonIsik = analogRead(PIN_LDR);
  sonMesafeCm = mesafeOkuCm();

  if (otomatikMod && !acilKilit) {
    // Karanlık çöktüğünde dış lamba + röleyi aç (histerezisli)
    if (sonIsik < 380) {
      roleAyarla(true);
    } else if (sonIsik > 520) {
      sonLambaPwm = 0;
      roleAyarla(false);
    }
    if (roleAcik) {
      sonLambaPwm = constrain(map(sonIsik, 50, 520, 255, 70), 70, 255);
    }
    analogWrite(PIN_LAMBA, sonLambaPwm);

    // 25 cm içine araç/kişi gelirse bariyer aç + uyarı bip
    if (sonMesafeCm <= 25) {
      kapiServo.write(90);
      kapiAcik = true;
      if (simdi - sonBipMs >= 500) {
        sonBipMs = simdi;
        tone(PIN_BUZZER, 1300, 70);
      }
    } else if (sonMesafeCm > 35) {
      kapiServo.write(0);
      kapiAcik = false;
    }
  }

  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("AKILLI EV "));
  ekran.print(acilKilit ? F("ACIL!") : (otomatikMod ? F("OTO") : F("MAN")));
  ekran.drawFastHLine(0, 9, 84, BLACK);
  ekran.setCursor(0, 12); ekran.print(F("Isik: ")); ekran.print(sonIsik);
  ekran.setCursor(0, 21); ekran.print(F("Mesf: "));
  if (sonMesafeCm >= 900) ekran.print(F("---"));
  else { ekran.print(sonMesafeCm); ekran.print(F("cm")); }
  ekran.setCursor(0, 30); ekran.print(F("Kapi: ")); ekran.print(kapiAcik ? F("ACIK") : F("KPLI"));
  ekran.setCursor(0, 39); ekran.print(F("Role: ")); ekran.print(roleAcik ? F("ACIK") : F("KPLI"));
  ekran.display();
#endif

#ifdef PROFIL_AKILLI_SERA
  int hamNem = ortalamaAnalog(PIN_TOPRAK);
  sonNemYuzde = constrain(map(hamNem, 980, 320, 0, 100), 0, 100);
  int hamDepo = ortalamaAnalog(PIN_DEPO);
  sonDepoYuzde = constrain(map(hamDepo, 40, 620, 0, 100), 0, 100);
  sonSicaklikC = sicaklikOkuC();

  if (otomatikMod && !acilKilit) {
    // GÜVENLİK KİLİDİ: Depo boşsa (%10 altı) pompayı KESİNLİKLE çalıştırma!
    if (sonDepoYuzde < 10) {
      roleAyarla(false);
      if (simdi - sonBipMs >= 2000) {
        sonBipMs = simdi;
        tone(PIN_BUZZER, 500, 120);
      }
    } else if (sonNemYuzde < 30) {
      roleAyarla(true);
    } else if (sonNemYuzde > 55) {
      roleAyarla(false);
    }

    // Sıcaklık 28°C üstündeyse soğutma fanını çalıştır
    if (sonSicaklikC >= 28.0f) {
      sonFanPwm = constrain(map((int)(sonSicaklikC * 10), 280, 360, 120, 255), 120, 255);
    } else if (sonSicaklikC < 26.0f) {
      sonFanPwm = 0;
    }
    analogWrite(PIN_FAN, sonFanPwm);
  }

  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("SERA "));
  ekran.print(acilKilit ? F("ACIL!") : (otomatikMod ? F("OTO") : F("MAN")));
  ekran.drawFastHLine(0, 9, 84, BLACK);
  ekran.setCursor(0, 12); ekran.print(F("Sic: ")); ekran.print(sonSicaklikC, 1); ekran.print('C');
  ekran.setCursor(0, 21); ekran.print(F("Nem: %")); ekran.print(sonNemYuzde);
  ekran.setCursor(0, 30); ekran.print(F("Depo:%")); ekran.print(sonDepoYuzde);
  if (sonDepoYuzde < 10) ekran.print(F(" BOS!"));
  ekran.setCursor(0, 39);
  ekran.print(F("P:")); ekran.print(roleAcik ? F("AC") : F("KP"));
  ekran.print(F(" F:%")); ekran.print(map(sonFanPwm, 0, 255, 0, 100));
  ekran.display();
#endif
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
FINAL: AKILLI EV & GUVENLIK PROFILI BASLADI
EV | OTO=1 ISIK=320 CM=18 LAMBA=165 KAPI=1 ROLE=1
ACIL DURDURMA AKTIF! Mod degistirmek icin SARI (A3).
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- 5 modül + servo/fan + Bluetooth birlikte çalışırken **harici 9 V besleme** önerilir.
- `PROFIL_AKILLI_SERA` test ederken `Sıvı Algılayıcı` kuruysa depo `%0` görünür ve güvenlik kilidi pompayı bilinçli olarak **engeller**!

---

[⬅️ Ders 19](../ders-19-bluetooth-uzaktan-kontrol/README.md) | [🏠 Ana Sayfa](../README.md)
