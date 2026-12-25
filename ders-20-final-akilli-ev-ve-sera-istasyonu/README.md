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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-20-final-akilli-ev-ve-sera-istasyonu.ino](ders-20-final-akilli-ev-ve-sera-istasyonu.ino)

```cpp
/**
 * Ders 20 — FİNAL PROJESİ: Akıllı Ev ve Akıllı Sera Kontrol İstasyonu
 *
 * Tek dosyada 2 gerçek 5-port profili içerir (birini seç!):
 *  - PROFIL_AKILLI_EV   : LDR + Mesafe + Sokak Lambası + SG90 Bariyer + Röle
 *  - PROFIL_AKILLI_SERA : Toprak Nem + LM35 + Sıvı Depo Koruması + Fan + Röle
 *
 * Yeşil buton / Makey A0 = ACİL DURDURMA!
 * Sarı buton A3 = OTO <-> MANUEL | Mavi buton A1 = Manuel Röle
 */

#define PROFIL_AKILLI_EV // Akıllı Ev profili açık (bunu kapatıp alttakini açarsan Sera çalışır!)
// #define PROFIL_AKILLI_SERA // Akıllı Sera profili (açmak için baştaki // işaretini sil!)

#if defined(PROFIL_AKILLI_EV) && defined(PROFIL_AKILLI_SERA) // İkisi birden açıksa...
  #error "Ayni anda sadece BIR profil secin: PROFIL_AKILLI_EV veya PROFIL_AKILLI_SERA!" // ...derleyiciyi durdur ve uyar
#endif // birinci kontrol biter
#if !defined(PROFIL_AKILLI_EV) && !defined(PROFIL_AKILLI_SERA) // İkisi de kapalıysa...
  #error "En az BIR profil secin: PROFIL_AKILLI_EV veya PROFIL_AKILLI_SERA!" // ...derleyiciyi durdur ve uyar
#endif // ikinci kontrol biter

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#ifdef PROFIL_AKILLI_EV // Yalnızca Akıllı Ev profilindeysek...
  #include <Servo.h> // ...servo kütüphanesini ekle
#endif // Servo koşulu biter

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_BUZZER  = 2; // Buzzer pini (2)
constexpr uint8_t PIN_LED     = 13; // Mavi LED pini (13)
constexpr uint8_t PIN_BTN_ACIL = A0; // Yeşil buton / Makey A0: Acil Durdurma!
constexpr uint8_t PIN_BTN_MOD  = A3; // Sarı buton: OTO <-> MANUEL
constexpr uint8_t PIN_BTN_ROLE = A1; // Mavi buton: Manuel modda röle aç/kapa

constexpr uint8_t PIN_ROLE = 4; // Röle pini (Port A = D4)
constexpr bool ROLE_AKTIF_HIGH = true; // Rölen ters çalışıyorsa false yap!

bool otomatikMod = true; // Başlangıçta otomatik mod açık
bool roleAcik = false; // Röle başta kapalı
bool acilKilit = false; // Acil durdurma aktif mi?
unsigned long sonBtnMs = 0; // Buton ark önleme zamanı
unsigned long sonEkranMs = 0; // Ekran güncelleme zamanı
unsigned long sonBipMs = 0; // Bip uyarı zamanı

char btTampon[24]; // Bluetooth komut kutusu (sabit boyut = güvenli RAM!)
uint8_t btIdx = 0; // Kutudaki harf sayısı
bool tamponTasti = false; // Aşırı uzun mesaj koruması

#ifdef PROFIL_AKILLI_EV // === PROFIL 1: AKILLI EV TANIMLARI ===
  constexpr uint8_t PIN_LDR   = A6; // Işık sensörü (Port B = A6)
  constexpr uint8_t PIN_TRIG  = A4; // Mesafe sensörü TRIG (Port C = A4)
  constexpr uint8_t PIN_ECHO  = A5; // Mesafe sensörü ECHO (Port C = A5)
  constexpr uint8_t PIN_LAMBA = 5; // Sokak lambası (Port D = D5 PWM)
  constexpr uint8_t PIN_SERVO = 6; // Garaj bariyeri servo (Port E = D6)

  Servo kapiServo; // Bariyer servo nesnesi
  int sonMesafeCm = 999; // Son ölçülen mesafe (cm)
  int sonIsik = 512; // Son ölçülen ışık değeri
  uint8_t sonLambaPwm = 0; // Son lamba parlaklığı
  bool kapiAcik = false; // Bariyer şu an açık mı?

  int mesafeOkuCm() { // Hızlı mesafe ölçümü (donmasız 25 ms zaman aşımı!)
    digitalWrite(PIN_TRIG, LOW); // TRIG pinini temizle
    delayMicroseconds(2); // 2 µs bekle
    digitalWrite(PIN_TRIG, HIGH); // 10 µs darbe başlat
    delayMicroseconds(10); // 10 µs bekle
    digitalWrite(PIN_TRIG, LOW); // Darbeyi kapat
    unsigned long us = pulseIn(PIN_ECHO, HIGH, 25000UL); // Yankı süresini ölç (maks 25 ms)
    if (us == 0) return 999; // Yankı yoksa 999 döndür
    return (int)(us * 0.0343f / 2.0f); // Santimetreye çevir
  } // mesafeOkuCm() biter
#endif // Akıllı Ev tanımları biter

#ifdef PROFIL_AKILLI_SERA // === PROFIL 2: AKILLI SERA TANIMLARI ===
  constexpr uint8_t PIN_TOPRAK = A6; // Toprak nem sensörü (Port B = A6)
  constexpr uint8_t PIN_LM35   = A5; // LM35 sıcaklık sensörü (Port C = A5)
  constexpr uint8_t PIN_DEPO   = A7; // Su deposu seviye sensörü (Port D = A7)
  constexpr uint8_t PIN_FAN    = 6; // 5V soğutma fanı (Port E = D6 PWM)

  int sonNemYuzde = 50; // Son toprak nem yüzdesi
  int sonDepoYuzde = 50; // Son su deposu doluluk yüzdesi
  float sonSicaklikC = 24.0f; // Son sera sıcaklığı (°C)
  uint8_t sonFanPwm = 0; // Son fan hızı (0-255)

  float sicaklikOkuC() { // 12 ölçüm ortalamasıyla LM35 sıcaklığı okur
    long t = 0; // Toplam kutusu
    (void)analogRead(PIN_LM35); // İlk okumayı at (kanal oturması için)
    for (int i = 0; i < 12; i++) { t += analogRead(PIN_LM35); delay(2); } // 12 kez ölç
    return ((t / 12.0f) * 5000.0f / 1024.0f) / 10.0f; // °C değerini döndür
  } // sicaklikOkuC() biter

  int ortalamaAnalog(uint8_t pin) { // Verilen analog pinden 8 ölçümün ortalamasını alır
    long t = 0; // Toplam kutusu
    (void)analogRead(pin); // İlk okumayı at
    for (int i = 0; i < 8; i++) { t += analogRead(pin); delay(2); } // 8 kez ölç
    return (int)(t / 8); // Ortalamayı döndür
  } // ortalamaAnalog() biter
#endif // Akıllı Sera tanımları biter

void roleAyarla(bool acik) { // Röle ve Mavi LED'i birlikte güncelleyen fonksiyon
  roleAcik = acik; // Durumu kaydet
  digitalWrite(PIN_ROLE, (ROLE_AKTIF_HIGH ? acik : !acik) ? HIGH : LOW); // Röleye sinyal ver
  digitalWrite(PIN_LED, acik ? HIGH : LOW); // Mavi LED röleyi takip etsin
} // roleAyarla() biter

void guvenliKapat() { // Acil durdurma: tüm motor, fan ve röleleri anında kapatır!
  acilKilit = true; // Acil kilidi devreye al
  otomatikMod = false; // Otomatik modu durdur
  roleAyarla(false); // Röleyi kapat
#ifdef PROFIL_AKILLI_EV // Ev profili çıkışlarını da kapat
  sonLambaPwm = 0; // Lamba hedefini 0 yap
  analogWrite(PIN_LAMBA, 0); // Sokak lambasını kapat
  kapiServo.write(0); // Bariyeri kapalı konuma (0°) al
  kapiAcik = false; // Kapı kapalı bilgisi
#endif // Ev acil kapatma biter
#ifdef PROFIL_AKILLI_SERA // Sera profili çıkışlarını da kapat
  sonFanPwm = 0; // Fan hızını 0 yap
  analogWrite(PIN_FAN, 0); // Fanı durdur
#endif // Sera acil kapatma biter
  tone(PIN_BUZZER, 300, 300); // Kalın acil uyarı sesi çal
  Serial.println(F("ACIL DURDURMA AKTIF! Mod degistirmek icin SARI (A3).")); // Bilgi yaz
} // guvenliKapat() biter

void durumGonder() { // Anlık tüm sensör ve cihaz durumlarını Bluetooth/Seri Monitör'e yazar
#ifdef PROFIL_AKILLI_EV // Ev telemetrisi
  Serial.print(F("EV | OTO=")); Serial.print(otomatikMod); // Otomatik mod
  Serial.print(F(" ISIK=")); Serial.print(sonIsik); // Işık değeri
  Serial.print(F(" CM=")); Serial.print(sonMesafeCm); // Mesafe
  Serial.print(F(" LAMBA=")); Serial.print(sonLambaPwm); // Lamba parlaklığı
  Serial.print(F(" KAPI=")); Serial.print(kapiAcik); // Kapı durumu
  Serial.print(F(" ROLE=")); Serial.println(roleAcik); // Röle durumu
#endif // Ev telemetrisi biter
#ifdef PROFIL_AKILLI_SERA // Sera telemetrisi
  Serial.print(F("SERA | OTO=")); Serial.print(otomatikMod); // Otomatik mod
  Serial.print(F(" SIC=")); Serial.print(sonSicaklikC, 1); // Sıcaklık
  Serial.print(F(" NEM=%")); Serial.print(sonNemYuzde); // Toprak nemi
  Serial.print(F(" DEPO=%")); Serial.print(sonDepoYuzde); // Su deposu doluluğu
  Serial.print(F(" FAN=")); Serial.print(sonFanPwm); // Fan hızı
  Serial.print(F(" POMPA=")); Serial.println(roleAcik); // Pompa (röle) durumu
#endif // Sera telemetrisi biter
} // durumGonder() biter

void btKomutIsle(char* s) { // Bluetooth komutlarını çözen fonksiyon
  for (char* p = s; *p; p++) { // Küçük harfleri büyüt
    if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A'); // ASCII büyük harfe çevir
  } // for döngüsü biter
  if (strcmp(s, "OTO:1") == 0)      { acilKilit = false; otomatikMod = true; Serial.println(F("OK OTO")); } // Otomatiği aç
  else if (strcmp(s, "OTO:0") == 0) { otomatikMod = false; Serial.println(F("OK MANUEL")); } // Manuele geç
  else if (strcmp(s, "ROLE:1") == 0 && !otomatikMod && !acilKilit) { // Manuelde ve kilit yoksa röle açma isteği
#ifdef PROFIL_AKILLI_SERA // Sera susuz çalışma koruması!
    if (sonDepoYuzde < 10) { // Depo boşsa (%10 altı)...
      Serial.println(F("HATA: DEPO BOS! POMPA KILITLI")); // ...telefondan bile çalıştırmayı engelle!
      return; // Çık
    } // depo güvenlik if biter
#endif // Sera kontrolü biter
    roleAyarla(true); // Güvenliyse röleyi aç
    Serial.println(F("OK ROLE:1")); // Onay yolla
  } // ROLE:1 bloğu biter
  else if (strcmp(s, "ROLE:0") == 0) { roleAyarla(false); Serial.println(F("OK ROLE:0")); } // Röleyi kapat
  else if (strcmp(s, "ACIL") == 0)  { guvenliKapat(); } // Uzaktan acil durdurma!
  else if (strcmp(s, "DURUM") == 0) { durumGonder(); } // Durum raporu gönder
  else if (s[0] != '\0')            { Serial.println(F("KOMUT: OTO:1/0 ROLE:1/0 ACIL DURUM")); } // Bilinmeyen komutta yardım yaz
} // btKomutIsle() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bluetooth ve Seri Monitör hızı: 9600
  pinMode(PIN_ROLE, OUTPUT); // Röle çıkış
  roleAyarla(false); // Röle kapalı başlasın
  pinMode(PIN_LED, OUTPUT); // Mavi LED çıkış
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış
  pinMode(PIN_BTN_ACIL, INPUT_PULLUP); // Acil durdurma butonu giriş
  pinMode(PIN_BTN_MOD, INPUT_PULLUP); // Mod butonu giriş
  pinMode(PIN_BTN_ROLE, INPUT_PULLUP); // Manuel röle butonu giriş

#ifdef PROFIL_AKILLI_EV // Ev profili kurulumu
  pinMode(PIN_TRIG, OUTPUT); // TRIG çıkış
  pinMode(PIN_ECHO, INPUT); // ECHO giriş
  pinMode(PIN_LAMBA, OUTPUT); // Sokak lambası çıkış
  kapiServo.attach(PIN_SERVO); // Servoyu D6'ya bağla
  kapiServo.write(0); // Bariyeri kapalı (0°) başlat
  Serial.println(F("FINAL: AKILLI EV & GUVENLIK PROFILI BASLADI")); // Açılış mesajı
#endif // Ev kurulumu biter

#ifdef PROFIL_AKILLI_SERA // Sera profili kurulumu
  pinMode(PIN_FAN, OUTPUT); // Fan pini çıkış
  analogWrite(PIN_FAN, 0); // Fan kapalı başlasın
  Serial.println(F("FINAL: AKILLI SERA & IKLIM PROFILI BASLADI")); // Açılış mesajı
#endif // Sera kurulumu biter

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla
  tone(PIN_BUZZER, 660, 80); delay(100); // Açılış 1. bip
  tone(PIN_BUZZER, 880, 120); delay(140); // Açılış 2. bip
  noTone(PIN_BUZZER); // Sesi kapat
} // setup() biter

void loop() { // Sürekli tekrar eder
  unsigned long simdi = millis(); // Kartın saatini oku

  while (Serial.available() > 0) { // Bluetooth'tan gelen harfleri oku
    char c = (char)Serial.read(); // 1 harf al
    if (c == '\r') continue; // Satır başı karakterini atla
    if (c == '\n') { // Enter geldiyse...
      if (tamponTasti) { // Mesaj çok uzunsa...
        Serial.println(F("HATA: Komut cok uzun!")); // ...uyar
        tamponTasti = false; // Bayrağı temizle
      } else { // Normal mesajsa...
        btTampon[btIdx] = '\0'; // ...sonunu işaretle
        btKomutIsle(btTampon); // ...komutu çalıştır
      } // if/else biter
      btIdx = 0; // Kutuyu sıfırla
    } else if (btIdx < sizeof(btTampon) - 1) { // Yerde varsa...
      btTampon[btIdx++] = c; // ...harfi ekle
    } else { // Kutu dolduysa...
      tamponTasti = true; // ...kalanını güvenle at
    } // if/else biter
  } // while döngüsü biter

  if (digitalRead(PIN_BTN_ACIL) == LOW && !acilKilit) { // Yeşil butona veya Makey A0'a dokunulduysa...
    guvenliKapat(); // ...her şeyi hemen güvenle durdur!
  } // acil if bloğu biter

  if (digitalRead(PIN_BTN_MOD) == LOW && (simdi - sonBtnMs >= 300)) { // Sarı butona basıldıysa...
    sonBtnMs = simdi; // Zamanı kaydet
    acilKilit = false; // Acil kilidi kaldır
    otomatikMod = !otomatikMod; // OTO <-> MANUEL değiştir
    tone(PIN_BUZZER, 1000, 50); // Kısa onay sesi
  } // mod buton if bloğu biter

  if (!otomatikMod && !acilKilit && digitalRead(PIN_BTN_ROLE) == LOW && (simdi - sonBtnMs >= 300)) { // Manuelde Mavi buton basıldıysa...
    sonBtnMs = simdi; // Zamanı kaydet
#ifdef PROFIL_AKILLI_SERA // Sera susuz çalışma koruması!
    if (!roleAcik && sonDepoYuzde < 10) { // Depo boşsa pompayı açma!
      tone(PIN_BUZZER, 400, 180); // Kalın ret sesi
      Serial.println(F("HATA: DEPO BOS! POMPA KILITLI")); // Bilgi yaz
    } else { // Depo doluysa veya kapatma isteğiyse...
      roleAyarla(!roleAcik); // ...pompayı değiştir
    } // depo if/else biter
#else // Ev profilinde doğrudan röleyi değiştir
    roleAyarla(!roleAcik); // Röleyi aç/kapa
#endif // Sera/Ev ayrımı biter
  } // manuel buton if bloğu biter

  if (simdi - sonEkranMs < 250) return; // Sensör ve ekranı 250 ms'de bir güncelle
  sonEkranMs = simdi; // Zamanı güncelle

#ifdef PROFIL_AKILLI_EV // === AKILLI EV ANA DÖNGÜSÜ ===
  sonIsik = analogRead(PIN_LDR); // Işığı oku
  sonMesafeCm = mesafeOkuCm(); // Mesafeyi ölç

  if (otomatikMod && !acilKilit) { // Otomatik moddaysak...
    if (sonIsik < 380) { // Hava karardıysa...
      roleAyarla(true); // ...oda lambası rölesini aç
    } else if (sonIsik > 520) { // Hava aydınlandıysa...
      sonLambaPwm = 0; // ...dış lambayı sıfırla
      roleAyarla(false); // ...röleyi kapat
    } // histerezis bloğu biter
    if (roleAcik) { // Gece modundaysa dış lambayı karanlığa göre yumuşak ayarla
      sonLambaPwm = constrain(map(sonIsik, 50, 520, 255, 70), 70, 255); // Karardıkça daha parlak!
    } // if bloğu biter
    analogWrite(PIN_LAMBA, sonLambaPwm); // Parlaklığı dış lambaya gönder

    if (sonMesafeCm <= 25) { // 25 cm içine araç/kişi geldiyse...
      kapiServo.write(90); // ...bariyeri aç (90°)
      kapiAcik = true; // Açık bilgisini kaydet
      if (simdi - sonBipMs >= 500) { // Yarım saniyede bir uyarı bip'i
        sonBipMs = simdi; // Zamanı güncelle
        tone(PIN_BUZZER, 1300, 70); // Kısa bip
      } // bip if bloğu biter
    } else if (sonMesafeCm > 35) { // 35 cm dışına çıktıysa...
      kapiServo.write(0); // ...bariyeri kapat (0°)
      kapiAcik = false; // Kapalı bilgisini kaydet
    } // bariyer if/else biter
  } // ev otomatik bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("AKILLI EV ")); // Başlık
  ekran.print(acilKilit ? F("ACIL!") : (otomatikMod ? F("OTO") : F("MAN"))); // Mod durumu
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
  ekran.setCursor(0, 12); ekran.print(F("Isik: ")); ekran.print(sonIsik); // Işık değeri
  ekran.setCursor(0, 21); ekran.print(F("Mesf: ")); // Mesafe etiketi
  if (sonMesafeCm >= 900) ekran.print(F("---")); // Menzil dışıysa çizgi
  else { ekran.print(sonMesafeCm); ekran.print(F("cm")); } // Değilse cm yaz
  ekran.setCursor(0, 30); ekran.print(F("Kapi: ")); ekran.print(kapiAcik ? F("ACIK") : F("KPLI")); // Bariyer durumu
  ekran.setCursor(0, 39); ekran.print(F("Role: ")); ekran.print(roleAcik ? F("ACIK") : F("KPLI")); // Röle durumu
  ekran.display(); // Ekranda göster
#endif // Akıllı Ev döngüsü biter

#ifdef PROFIL_AKILLI_SERA // === AKILLI SERA ANA DÖNGÜSÜ ===
  int hamNem = ortalamaAnalog(PIN_TOPRAK); // Toprak nemini 8 örnek ortalamayla oku
  sonNemYuzde = constrain(map(hamNem, 980, 320, 0, 100), 0, 100); // %0-100 nem
  int hamDepo = ortalamaAnalog(PIN_DEPO); // Su deposunu 8 örnek ortalamayla oku
  sonDepoYuzde = constrain(map(hamDepo, 40, 620, 0, 100), 0, 100); // %0-100 depo doluluğu
  sonSicaklikC = sicaklikOkuC(); // Sera sıcaklığını oku

  if (otomatikMod && !acilKilit) { // Otomatik moddaysak...
    if (sonDepoYuzde < 10) { // GÜVENLİK: depo boşsa pompayı KESİNLİKLE kapat!
      roleAyarla(false); // Pompayı kapat
      if (simdi - sonBipMs >= 2000) { // Her 2 saniyede bir uyarı ver
        sonBipMs = simdi; // Zamanı güncelle
        tone(PIN_BUZZER, 500, 120); // Kalın "depo boş" bip'i
      } // bip if bloğu biter
    } else if (sonNemYuzde < 30) { // Depo dolu ve toprak kuruysa...
      roleAyarla(true); // ...sulama pompasını aç!
    } else if (sonNemYuzde > 55) { // Toprak yeterince ıslandıysa...
      roleAyarla(false); // ...sulama pompasını kapat!
    } // sulama karar bloğu biter

    if (sonSicaklikC >= 28.0f) { // Sera 28°C üstündeyse...
      sonFanPwm = constrain(map((int)(sonSicaklikC * 10), 280, 360, 120, 255), 120, 255); // ...fanı sıcaklığa göre hızlandır
    } else if (sonSicaklikC < 26.0f) { // 26°C altına indiyse...
      sonFanPwm = 0; // ...fanı kapat (histerezis!)
    } // fan karar bloğu biter
    analogWrite(PIN_FAN, sonFanPwm); // Fan hızını uygula
  } // sera otomatik bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("SERA ")); // Başlık
  ekran.print(acilKilit ? F("ACIL!") : (otomatikMod ? F("OTO") : F("MAN"))); // Mod durumu
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
  ekran.setCursor(0, 12); ekran.print(F("Sic: ")); ekran.print(sonSicaklikC, 1); ekran.print('C'); // Sıcaklık
  ekran.setCursor(0, 21); ekran.print(F("Nem: %")); ekran.print(sonNemYuzde); // Toprak nemi
  ekran.setCursor(0, 30); ekran.print(F("Depo:%")); ekran.print(sonDepoYuzde); // Depo doluluğu
  if (sonDepoYuzde < 10) ekran.print(F(" BOS!")); // Depo boşsa ünlemle uyar
  ekran.setCursor(0, 39); // En alt satır
  ekran.print(F("P:")); ekran.print(roleAcik ? F("AC") : F("KP")); // Pompa durumu
  ekran.print(F(" F:%")); ekran.print(map(sonFanPwm, 0, 255, 0, 100)); // Fan yüzdesi
  ekran.display(); // Ekranda göster
#endif // Akıllı Sera döngüsü biter
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `287` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `12` | `#define PROFIL_AKILLI_EV` | Akıllı Ev profili açık (bunu kapatıp alttakini açarsan Sera çalışır!) |
| `15` | `#if defined(PROFIL_AKILLI_EV) && defined(PROFIL_AKILLI_SERA)` | İkisi birden açıksa... |
| `16` | `#error "Ayni anda sadece BIR profil secin: PROFIL_AKILLI_EV veya PROFIL_AKILLI_SERA!"` | ...derleyiciyi durdur ve uyar |
| `17` | `#endif` | birinci kontrol biter |
| `18` | `#if !defined(PROFIL_AKILLI_EV) && !defined(PROFIL_AKILLI_SERA)` | İkisi de kapalıysa... |
| `19` | `#error "En az BIR profil secin: PROFIL_AKILLI_EV veya PROFIL_AKILLI_SERA!"` | ...derleyiciyi durdur ve uyar |
| `20` | `#endif` | ikinci kontrol biter |
| `22` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `23` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `24` | `#ifdef PROFIL_AKILLI_EV` | Yalnızca Akıllı Ev profilindeysek... |
| `25` | `#include <Servo.h>` | ...servo kütüphanesini ekle |
| `26` | `#endif` | Servo koşulu biter |
| `28` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `30` | `constexpr uint8_t PIN_BUZZER  = 2;` | Buzzer pini (2) |
| `31` | `constexpr uint8_t PIN_LED     = 13;` | Mavi LED pini (13) |
| `32` | `constexpr uint8_t PIN_BTN_ACIL = A0;` | Yeşil buton / Makey A0: Acil Durdurma! |
| `33` | `constexpr uint8_t PIN_BTN_MOD  = A3;` | Sarı buton: OTO <-> MANUEL |
| `34` | `constexpr uint8_t PIN_BTN_ROLE = A1;` | Mavi buton: Manuel modda röle aç/kapa |
| `36` | `constexpr uint8_t PIN_ROLE = 4;` | Röle pini (Port A = D4) |
| `37` | `constexpr bool ROLE_AKTIF_HIGH = true;` | Rölen ters çalışıyorsa false yap! |
| `39` | `bool otomatikMod = true;` | Başlangıçta otomatik mod açık |
| `40` | `bool roleAcik = false;` | Röle başta kapalı |
| `41` | `bool acilKilit = false;` | Acil durdurma aktif mi? |
| `42` | `unsigned long sonBtnMs = 0;` | Buton ark önleme zamanı |
| `43` | `unsigned long sonEkranMs = 0;` | Ekran güncelleme zamanı |
| `44` | `unsigned long sonBipMs = 0;` | Bip uyarı zamanı |
| `46` | `char btTampon[24];` | Bluetooth komut kutusu (sabit boyut = güvenli RAM!) |
| `47` | `uint8_t btIdx = 0;` | Kutudaki harf sayısı |
| `48` | `bool tamponTasti = false;` | Aşırı uzun mesaj koruması |
| `50` | `#ifdef PROFIL_AKILLI_EV` | === PROFIL 1: AKILLI EV TANIMLARI === |
| `51` | `constexpr uint8_t PIN_LDR   = A6;` | Işık sensörü (Port B = A6) |
| `52` | `constexpr uint8_t PIN_TRIG  = A4;` | Mesafe sensörü TRIG (Port C = A4) |
| `53` | `constexpr uint8_t PIN_ECHO  = A5;` | Mesafe sensörü ECHO (Port C = A5) |
| `54` | `constexpr uint8_t PIN_LAMBA = 5;` | Sokak lambası (Port D = D5 PWM) |
| `55` | `constexpr uint8_t PIN_SERVO = 6;` | Garaj bariyeri servo (Port E = D6) |
| `57` | `Servo kapiServo;` | Bariyer servo nesnesi |
| `58` | `int sonMesafeCm = 999;` | Son ölçülen mesafe (cm) |
| `59` | `int sonIsik = 512;` | Son ölçülen ışık değeri |
| `60` | `uint8_t sonLambaPwm = 0;` | Son lamba parlaklığı |
| `61` | `bool kapiAcik = false;` | Bariyer şu an açık mı? |
| `63` | `int mesafeOkuCm() {` | Hızlı mesafe ölçümü (donmasız 25 ms zaman aşımı!) |
| `64` | `digitalWrite(PIN_TRIG, LOW);` | TRIG pinini temizle |
| `65` | `delayMicroseconds(2);` | 2 µs bekle |
| `66` | `digitalWrite(PIN_TRIG, HIGH);` | 10 µs darbe başlat |
| `67` | `delayMicroseconds(10);` | 10 µs bekle |
| `68` | `digitalWrite(PIN_TRIG, LOW);` | Darbeyi kapat |
| `69` | `unsigned long us = pulseIn(PIN_ECHO, HIGH, 25000UL);` | Yankı süresini ölç (maks 25 ms) |
| `70` | `if (us == 0) return 999;` | Yankı yoksa 999 döndür |
| `71` | `return (int)(us * 0.0343f / 2.0f);` | Santimetreye çevir |
| `72` | `}` | mesafeOkuCm() biter |
| `73` | `#endif` | Akıllı Ev tanımları biter |
| `75` | `#ifdef PROFIL_AKILLI_SERA` | === PROFIL 2: AKILLI SERA TANIMLARI === |
| `76` | `constexpr uint8_t PIN_TOPRAK = A6;` | Toprak nem sensörü (Port B = A6) |
| `77` | `constexpr uint8_t PIN_LM35   = A5;` | LM35 sıcaklık sensörü (Port C = A5) |
| `78` | `constexpr uint8_t PIN_DEPO   = A7;` | Su deposu seviye sensörü (Port D = A7) |
| `79` | `constexpr uint8_t PIN_FAN    = 6;` | 5V soğutma fanı (Port E = D6 PWM) |
| `81` | `int sonNemYuzde = 50;` | Son toprak nem yüzdesi |
| `82` | `int sonDepoYuzde = 50;` | Son su deposu doluluk yüzdesi |
| `83` | `float sonSicaklikC = 24.0f;` | Son sera sıcaklığı (°C) |
| `84` | `uint8_t sonFanPwm = 0;` | Son fan hızı (0-255) |
| `86` | `float sicaklikOkuC() {` | 12 ölçüm ortalamasıyla LM35 sıcaklığı okur |
| `87` | `long t = 0;` | Toplam kutusu |
| `88` | `(void)analogRead(PIN_LM35);` | İlk okumayı at (kanal oturması için) |
| `89` | `for (int i = 0; i < 12; i++) { t += analogRead(PIN_LM35); delay(2); }` | 12 kez ölç |
| `90` | `return ((t / 12.0f) * 5000.0f / 1024.0f) / 10.0f;` | °C değerini döndür |
| `91` | `}` | sicaklikOkuC() biter |
| `93` | `int ortalamaAnalog(uint8_t pin) {` | Verilen analog pinden 8 ölçümün ortalamasını alır |
| `94` | `long t = 0;` | Toplam kutusu |
| `95` | `(void)analogRead(pin);` | İlk okumayı at |
| `96` | `for (int i = 0; i < 8; i++) { t += analogRead(pin); delay(2); }` | 8 kez ölç |
| `97` | `return (int)(t / 8);` | Ortalamayı döndür |
| `98` | `}` | ortalamaAnalog() biter |
| `99` | `#endif` | Akıllı Sera tanımları biter |
| `101` | `void roleAyarla(bool acik) {` | Röle ve Mavi LED'i birlikte güncelleyen fonksiyon |
| `102` | `roleAcik = acik;` | Durumu kaydet |
| `103` | `digitalWrite(PIN_ROLE, (ROLE_AKTIF_HIGH ? acik : !acik) ? HIGH : LOW);` | Röleye sinyal ver |
| `104` | `digitalWrite(PIN_LED, acik ? HIGH : LOW);` | Mavi LED röleyi takip etsin |
| `105` | `}` | roleAyarla() biter |
| `107` | `void guvenliKapat() {` | Acil durdurma: tüm motor, fan ve röleleri anında kapatır! |
| `108` | `acilKilit = true;` | Acil kilidi devreye al |
| `109` | `otomatikMod = false;` | Otomatik modu durdur |
| `110` | `roleAyarla(false);` | Röleyi kapat |
| `111` | `#ifdef PROFIL_AKILLI_EV` | Ev profili çıkışlarını da kapat |
| `112` | `sonLambaPwm = 0;` | Lamba hedefini 0 yap |
| `113` | `analogWrite(PIN_LAMBA, 0);` | Sokak lambasını kapat |
| `114` | `kapiServo.write(0);` | Bariyeri kapalı konuma (0°) al |
| `115` | `kapiAcik = false;` | Kapı kapalı bilgisi |
| `116` | `#endif` | Ev acil kapatma biter |
| `117` | `#ifdef PROFIL_AKILLI_SERA` | Sera profili çıkışlarını da kapat |
| `118` | `sonFanPwm = 0;` | Fan hızını 0 yap |
| `119` | `analogWrite(PIN_FAN, 0);` | Fanı durdur |
| `120` | `#endif` | Sera acil kapatma biter |
| `121` | `tone(PIN_BUZZER, 300, 300);` | Kalın acil uyarı sesi çal |
| `122` | `Serial.println(F("ACIL DURDURMA AKTIF! Mod degistirmek icin SARI (A3)."));` | Bilgi yaz |
| `123` | `}` | guvenliKapat() biter |
| `125` | `void durumGonder() {` | Anlık tüm sensör ve cihaz durumlarını Bluetooth/Seri Monitör'e yazar |
| `126` | `#ifdef PROFIL_AKILLI_EV` | Ev telemetrisi |
| `127` | `Serial.print(F("EV \| OTO=")); Serial.print(otomatikMod);` | Otomatik mod |
| `128` | `Serial.print(F(" ISIK=")); Serial.print(sonIsik);` | Işık değeri |
| `129` | `Serial.print(F(" CM=")); Serial.print(sonMesafeCm);` | Mesafe |
| `130` | `Serial.print(F(" LAMBA=")); Serial.print(sonLambaPwm);` | Lamba parlaklığı |
| `131` | `Serial.print(F(" KAPI=")); Serial.print(kapiAcik);` | Kapı durumu |
| `132` | `Serial.print(F(" ROLE=")); Serial.println(roleAcik);` | Röle durumu |
| `133` | `#endif` | Ev telemetrisi biter |
| `134` | `#ifdef PROFIL_AKILLI_SERA` | Sera telemetrisi |
| `135` | `Serial.print(F("SERA \| OTO=")); Serial.print(otomatikMod);` | Otomatik mod |
| `136` | `Serial.print(F(" SIC=")); Serial.print(sonSicaklikC, 1);` | Sıcaklık |
| `137` | `Serial.print(F(" NEM=%")); Serial.print(sonNemYuzde);` | Toprak nemi |
| `138` | `Serial.print(F(" DEPO=%")); Serial.print(sonDepoYuzde);` | Su deposu doluluğu |
| `139` | `Serial.print(F(" FAN=")); Serial.print(sonFanPwm);` | Fan hızı |
| `140` | `Serial.print(F(" POMPA=")); Serial.println(roleAcik);` | Pompa (röle) durumu |
| `141` | `#endif` | Sera telemetrisi biter |
| `142` | `}` | durumGonder() biter |
| `144` | `void btKomutIsle(char* s) {` | Bluetooth komutlarını çözen fonksiyon |
| `145` | `for (char* p = s; *p; p++) {` | Küçük harfleri büyüt |
| `146` | `if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');` | ASCII büyük harfe çevir |
| `147` | `}` | for döngüsü biter |
| `148` | `if (strcmp(s, "OTO:1") == 0)      { acilKilit = false; otomatikMod = true; Serial.println(F("OK OTO")); }` | Otomatiği aç |
| `149` | `else if (strcmp(s, "OTO:0") == 0) { otomatikMod = false; Serial.println(F("OK MANUEL")); }` | Manuele geç |
| `150` | `else if (strcmp(s, "ROLE:1") == 0 && !otomatikMod && !acilKilit) {` | Manuelde ve kilit yoksa röle açma isteği |
| `151` | `#ifdef PROFIL_AKILLI_SERA` | Sera susuz çalışma koruması! |
| `152` | `if (sonDepoYuzde < 10) {` | Depo boşsa (%10 altı)... |
| `153` | `Serial.println(F("HATA: DEPO BOS! POMPA KILITLI"));` | ...telefondan bile çalıştırmayı engelle! |
| `154` | `return;` | Çık |
| `155` | `}` | depo güvenlik if biter |
| `156` | `#endif` | Sera kontrolü biter |
| `157` | `roleAyarla(true);` | Güvenliyse röleyi aç |
| `158` | `Serial.println(F("OK ROLE:1"));` | Onay yolla |
| `159` | `}` | ROLE:1 bloğu biter |
| `160` | `else if (strcmp(s, "ROLE:0") == 0) { roleAyarla(false); Serial.println(F("OK ROLE:0")); }` | Röleyi kapat |
| `161` | `else if (strcmp(s, "ACIL") == 0)  { guvenliKapat(); }` | Uzaktan acil durdurma! |
| `162` | `else if (strcmp(s, "DURUM") == 0) { durumGonder(); }` | Durum raporu gönder |
| `163` | `else if (s[0] != '\0')            { Serial.println(F("KOMUT: OTO:1/0 ROLE:1/0 ACIL DURUM")); }` | Bilinmeyen komutta yardım yaz |
| `164` | `}` | btKomutIsle() biter |
| `166` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `167` | `Serial.begin(9600);` | Bluetooth ve Seri Monitör hızı: 9600 |
| `168` | `pinMode(PIN_ROLE, OUTPUT);` | Röle çıkış |
| `169` | `roleAyarla(false);` | Röle kapalı başlasın |
| `170` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED çıkış |
| `171` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer çıkış |
| `172` | `pinMode(PIN_BTN_ACIL, INPUT_PULLUP);` | Acil durdurma butonu giriş |
| `173` | `pinMode(PIN_BTN_MOD, INPUT_PULLUP);` | Mod butonu giriş |
| `174` | `pinMode(PIN_BTN_ROLE, INPUT_PULLUP);` | Manuel röle butonu giriş |
| `176` | `#ifdef PROFIL_AKILLI_EV` | Ev profili kurulumu |
| `177` | `pinMode(PIN_TRIG, OUTPUT);` | TRIG çıkış |
| `178` | `pinMode(PIN_ECHO, INPUT);` | ECHO giriş |
| `179` | `pinMode(PIN_LAMBA, OUTPUT);` | Sokak lambası çıkış |
| `180` | `kapiServo.attach(PIN_SERVO);` | Servoyu D6'ya bağla |
| `181` | `kapiServo.write(0);` | Bariyeri kapalı (0°) başlat |
| `182` | `Serial.println(F("FINAL: AKILLI EV & GUVENLIK PROFILI BASLADI"));` | Açılış mesajı |
| `183` | `#endif` | Ev kurulumu biter |
| `185` | `#ifdef PROFIL_AKILLI_SERA` | Sera profili kurulumu |
| `186` | `pinMode(PIN_FAN, OUTPUT);` | Fan pini çıkış |
| `187` | `analogWrite(PIN_FAN, 0);` | Fan kapalı başlasın |
| `188` | `Serial.println(F("FINAL: AKILLI SERA & IKLIM PROFILI BASLADI"));` | Açılış mesajı |
| `189` | `#endif` | Sera kurulumu biter |
| `191` | `ekran.begin();` | Ekranı başlat |
| `192` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `193` | `tone(PIN_BUZZER, 660, 80); delay(100);` | Açılış 1. bip |
| `194` | `tone(PIN_BUZZER, 880, 120); delay(140);` | Açılış 2. bip |
| `195` | `noTone(PIN_BUZZER);` | Sesi kapat |
| `196` | `}` | setup() biter |
| `198` | `void loop() {` | Sürekli tekrar eder |
| `199` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `201` | `while (Serial.available() > 0) {` | Bluetooth'tan gelen harfleri oku |
| `202` | `char c = (char)Serial.read();` | 1 harf al |
| `203` | `if (c == '\r') continue;` | Satır başı karakterini atla |
| `204` | `if (c == '\n') {` | Enter geldiyse... |
| `205` | `if (tamponTasti) {` | Mesaj çok uzunsa... |
| `206` | `Serial.println(F("HATA: Komut cok uzun!"));` | ...uyar |
| `207` | `tamponTasti = false;` | Bayrağı temizle |
| `208` | `} else {` | Normal mesajsa... |
| `209` | `btTampon[btIdx] = '\0';` | ...sonunu işaretle |
| `210` | `btKomutIsle(btTampon);` | ...komutu çalıştır |
| `211` | `}` | if/else biter |
| `212` | `btIdx = 0;` | Kutuyu sıfırla |
| `213` | `} else if (btIdx < sizeof(btTampon) - 1) {` | Yerde varsa... |
| `214` | `btTampon[btIdx++] = c;` | ...harfi ekle |
| `215` | `} else {` | Kutu dolduysa... |
| `216` | `tamponTasti = true;` | ...kalanını güvenle at |
| `217` | `}` | if/else biter |
| `218` | `}` | while döngüsü biter |
| `220` | `if (digitalRead(PIN_BTN_ACIL) == LOW && !acilKilit) {` | Yeşil butona veya Makey A0'a dokunulduysa... |
| `221` | `guvenliKapat();` | ...her şeyi hemen güvenle durdur! |
| `222` | `}` | acil if bloğu biter |
| `224` | `if (digitalRead(PIN_BTN_MOD) == LOW && (simdi - sonBtnMs >= 300)) {` | Sarı butona basıldıysa... |
| `225` | `sonBtnMs = simdi;` | Zamanı kaydet |
| `226` | `acilKilit = false;` | Acil kilidi kaldır |
| `227` | `otomatikMod = !otomatikMod;` | OTO <-> MANUEL değiştir |
| `228` | `tone(PIN_BUZZER, 1000, 50);` | Kısa onay sesi |
| `229` | `}` | mod buton if bloğu biter |
| `231` | `if (!otomatikMod && !acilKilit && digitalRead(PIN_BTN_ROLE) == LOW && (simdi - sonBtnMs >= 300)) {` | Manuelde Mavi buton basıldıysa... |
| `232` | `sonBtnMs = simdi;` | Zamanı kaydet |
| `233` | `#ifdef PROFIL_AKILLI_SERA` | Sera susuz çalışma koruması! |
| `234` | `if (!roleAcik && sonDepoYuzde < 10) {` | Depo boşsa pompayı açma! |
| `235` | `tone(PIN_BUZZER, 400, 180);` | Kalın ret sesi |
| `236` | `Serial.println(F("HATA: DEPO BOS! POMPA KILITLI"));` | Bilgi yaz |
| `237` | `} else {` | Depo doluysa veya kapatma isteğiyse... |
| `238` | `roleAyarla(!roleAcik);` | ...pompayı değiştir |
| `239` | `}` | depo if/else biter |
| `240` | `#else` | Ev profilinde doğrudan röleyi değiştir |
| `241` | `roleAyarla(!roleAcik);` | Röleyi aç/kapa |
| `242` | `#endif` | Sera/Ev ayrımı biter |
| `243` | `}` | manuel buton if bloğu biter |
| `245` | `if (simdi - sonEkranMs < 250) return;` | Sensör ve ekranı 250 ms'de bir güncelle |
| `246` | `sonEkranMs = simdi;` | Zamanı güncelle |
| `248` | `#ifdef PROFIL_AKILLI_EV` | === AKILLI EV ANA DÖNGÜSÜ === |
| `249` | `sonIsik = analogRead(PIN_LDR);` | Işığı oku |
| `250` | `sonMesafeCm = mesafeOkuCm();` | Mesafeyi ölç |
| `252` | `if (otomatikMod && !acilKilit) {` | Otomatik moddaysak... |
| `253` | `if (sonIsik < 380) {` | Hava karardıysa... |
| `254` | `roleAyarla(true);` | ...oda lambası rölesini aç |
| `255` | `} else if (sonIsik > 520) {` | Hava aydınlandıysa... |
| `256` | `sonLambaPwm = 0;` | ...dış lambayı sıfırla |
| `257` | `roleAyarla(false);` | ...röleyi kapat |
| `258` | `}` | histerezis bloğu biter |
| `259` | `if (roleAcik) {` | Gece modundaysa dış lambayı karanlığa göre yumuşak ayarla |
| `260` | `sonLambaPwm = constrain(map(sonIsik, 50, 520, 255, 70), 70, 255);` | Karardıkça daha parlak! |
| `261` | `}` | if bloğu biter |
| `262` | `analogWrite(PIN_LAMBA, sonLambaPwm);` | Parlaklığı dış lambaya gönder |
| `264` | `if (sonMesafeCm <= 25) {` | 25 cm içine araç/kişi geldiyse... |
| `265` | `kapiServo.write(90);` | ...bariyeri aç (90°) |
| `266` | `kapiAcik = true;` | Açık bilgisini kaydet |
| `267` | `if (simdi - sonBipMs >= 500) {` | Yarım saniyede bir uyarı bip'i |
| `268` | `sonBipMs = simdi;` | Zamanı güncelle |
| `269` | `tone(PIN_BUZZER, 1300, 70);` | Kısa bip |
| `270` | `}` | bip if bloğu biter |
| `271` | `} else if (sonMesafeCm > 35) {` | 35 cm dışına çıktıysa... |
| `272` | `kapiServo.write(0);` | ...bariyeri kapat (0°) |
| `273` | `kapiAcik = false;` | Kapalı bilgisini kaydet |
| `274` | `}` | bariyer if/else biter |
| `275` | `}` | ev otomatik bloğu biter |
| `277` | `ekran.clearDisplay();` | Ekranı temizle |
| `278` | `ekran.setTextSize(1);` | Küçük yazı |
| `279` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `280` | `ekran.print(F("AKILLI EV "));` | Başlık |
| `281` | `ekran.print(acilKilit ? F("ACIL!") : (otomatikMod ? F("OTO") : F("MAN")));` | Mod durumu |
| `282` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `283` | `ekran.setCursor(0, 12); ekran.print(F("Isik: ")); ekran.print(sonIsik);` | Işık değeri |
| `284` | `ekran.setCursor(0, 21); ekran.print(F("Mesf: "));` | Mesafe etiketi |
| `285` | `if (sonMesafeCm >= 900) ekran.print(F("---"));` | Menzil dışıysa çizgi |
| `286` | `else { ekran.print(sonMesafeCm); ekran.print(F("cm")); }` | Değilse cm yaz |
| `287` | `ekran.setCursor(0, 30); ekran.print(F("Kapi: ")); ekran.print(kapiAcik ? F("ACIK") : F("KPLI"));` | Bariyer durumu |
| `288` | `ekran.setCursor(0, 39); ekran.print(F("Role: ")); ekran.print(roleAcik ? F("ACIK") : F("KPLI"));` | Röle durumu |
| `289` | `ekran.display();` | Ekranda göster |
| `290` | `#endif` | Akıllı Ev döngüsü biter |
| `292` | `#ifdef PROFIL_AKILLI_SERA` | === AKILLI SERA ANA DÖNGÜSÜ === |
| `293` | `int hamNem = ortalamaAnalog(PIN_TOPRAK);` | Toprak nemini 8 örnek ortalamayla oku |
| `294` | `sonNemYuzde = constrain(map(hamNem, 980, 320, 0, 100), 0, 100);` | %0-100 nem |
| `295` | `int hamDepo = ortalamaAnalog(PIN_DEPO);` | Su deposunu 8 örnek ortalamayla oku |
| `296` | `sonDepoYuzde = constrain(map(hamDepo, 40, 620, 0, 100), 0, 100);` | %0-100 depo doluluğu |
| `297` | `sonSicaklikC = sicaklikOkuC();` | Sera sıcaklığını oku |
| `299` | `if (otomatikMod && !acilKilit) {` | Otomatik moddaysak... |
| `300` | `if (sonDepoYuzde < 10) {` | GÜVENLİK: depo boşsa pompayı KESİNLİKLE kapat! |
| `301` | `roleAyarla(false);` | Pompayı kapat |
| `302` | `if (simdi - sonBipMs >= 2000) {` | Her 2 saniyede bir uyarı ver |
| `303` | `sonBipMs = simdi;` | Zamanı güncelle |
| `304` | `tone(PIN_BUZZER, 500, 120);` | Kalın "depo boş" bip'i |
| `305` | `}` | bip if bloğu biter |
| `306` | `} else if (sonNemYuzde < 30) {` | Depo dolu ve toprak kuruysa... |
| `307` | `roleAyarla(true);` | ...sulama pompasını aç! |
| `308` | `} else if (sonNemYuzde > 55) {` | Toprak yeterince ıslandıysa... |
| `309` | `roleAyarla(false);` | ...sulama pompasını kapat! |
| `310` | `}` | sulama karar bloğu biter |
| `312` | `if (sonSicaklikC >= 28.0f) {` | Sera 28°C üstündeyse... |
| `313` | `sonFanPwm = constrain(map((int)(sonSicaklikC * 10), 280, 360, 120, 255), 120, 255);` | ...fanı sıcaklığa göre hızlandır |
| `314` | `} else if (sonSicaklikC < 26.0f) {` | 26°C altına indiyse... |
| `315` | `sonFanPwm = 0;` | ...fanı kapat (histerezis!) |
| `316` | `}` | fan karar bloğu biter |
| `317` | `analogWrite(PIN_FAN, sonFanPwm);` | Fan hızını uygula |
| `318` | `}` | sera otomatik bloğu biter |
| `320` | `ekran.clearDisplay();` | Ekranı temizle |
| `321` | `ekran.setTextSize(1);` | Küçük yazı |
| `322` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `323` | `ekran.print(F("SERA "));` | Başlık |
| `324` | `ekran.print(acilKilit ? F("ACIL!") : (otomatikMod ? F("OTO") : F("MAN")));` | Mod durumu |
| `325` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `326` | `ekran.setCursor(0, 12); ekran.print(F("Sic: ")); ekran.print(sonSicaklikC, 1); ekran.print('C');` | Sıcaklık |
| `327` | `ekran.setCursor(0, 21); ekran.print(F("Nem: %")); ekran.print(sonNemYuzde);` | Toprak nemi |
| `328` | `ekran.setCursor(0, 30); ekran.print(F("Depo:%")); ekran.print(sonDepoYuzde);` | Depo doluluğu |
| `329` | `if (sonDepoYuzde < 10) ekran.print(F(" BOS!"));` | Depo boşsa ünlemle uyar |
| `330` | `ekran.setCursor(0, 39);` | En alt satır |
| `331` | `ekran.print(F("P:")); ekran.print(roleAcik ? F("AC") : F("KP"));` | Pompa durumu |
| `332` | `ekran.print(F(" F:%")); ekran.print(map(sonFanPwm, 0, 255, 0, 100));` | Fan yüzdesi |
| `333` | `ekran.display();` | Ekranda göster |
| `334` | `#endif` | Akıllı Sera döngüsü biter |
| `335` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
