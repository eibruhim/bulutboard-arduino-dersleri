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
