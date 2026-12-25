/**
 * Ekstra Proje 01 — Seri Porttan Mors Mesaj Gönderici
 *
 * Bilgisayardan yazdığın mesajı (Türkçe harfler dahil!) Mavi LED,
 * buzzer ve Nokia 5110 ekranda Mors alfabesiyle gönderir!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <avr/pgmspace.h> // Mors tablosunu büyük çantada (Flash / PROGMEM) tutmak için

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_LED     = 13; // Mavi LED pini (13)
constexpr uint8_t PIN_BUZZER  = 2; // Buzzer pini (2)
constexpr uint8_t PIN_SES_BTN = A3; // Sarı buton: sesi aç / kapat

constexpr int BIRIM_MS = 110; // Nokta süresi (küçülünce mesaj daha hızlı gider!)
constexpr uint16_t FREKANS_HZ = 784; // Bip sesi notası: Sol5 (784 Hz)

const char MORS_HARF[26][6] PROGMEM = { // A'dan Z'ye tüm harflerin Mors kodları
  ".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..", // A - I arası harfler
  ".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.", // J - R arası harfler
  "...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.." // S - Z arası harfler
}; // harf tablosu biter

const char MORS_RAKAM[10][6] PROGMEM = { // 0'dan 9'a tüm rakamların Mors kodları
  "-----", ".----", "..---", "...--", "....-", // 0 - 4 arası rakamlar
  ".....", "-....", "--...", "---..", "----." // 5 - 9 arası rakamlar
}; // rakam tablosu biter

bool sesAcik = true; // Başta ses açık olsun
unsigned long sonBtnMs = 0; // Sessiz butonu ark önleme zamanı
char tampon[41]; // Maksimum 40 harflik mesaj kutusu (+1 bitiş işareti)
uint8_t tamponIdx = 0; // Kutuda biriken harf sayısı
bool tamponTasti = false; // 40 harften uzun mesaj koruması

void butonKontrol() { // Sarı butona basılınca sesi açıp kapatan fonksiyon
  if (digitalRead(PIN_SES_BTN) == LOW && (millis() - sonBtnMs >= 280)) { // Basıldıysa...
    sonBtnMs = millis(); // Zamanı güncelle
    sesAcik = !sesAcik; // Açık/kapalı ters çevir
    Serial.println(sesAcik ? F("Ses: ACIK") : F("Ses: KAPALI")); // Bilgisayara bildir
  } // if bloğu biter
} // butonKontrol() biter

void ekraniGuncelle(const char* mesaj, char aktifKarakter, const char* kod) { // Mesajı ve aktif harfi ekrana çizer
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("MORS VERICI ")); // Başlık
  ekran.print(sesAcik ? F("S+") : F("S-")); // Ses açık (S+) veya kapalı (S-)
  ekran.drawFastHLine(0, 9, 84, BLACK); // Üst çizgi

  ekran.setCursor(0, 12); // Mesaj satırı
  ekran.println(mesaj); // Gönderilen tam mesajı yaz

  ekran.drawFastHLine(0, 30, 84, BLACK); // Alt çizgi
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(2, 33); // Sol alt
  ekran.print(aktifKarakter); // Şu an gönderilen harfi büyük göster
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(22, 37); // Sağ alt
  ekran.print(kod); // O harfin nokta-çizgi kodunu yaz
  ekran.display(); // Ekranda göster
} // ekraniGuncelle() biter

void morsKoduGonder(const char* mesaj, char c) { // Tek bir harfi LED ve sesle Mors olarak yollar
  char kod[6] = ""; // Bulunacak nokta-çizgi kodunun kutusu
  if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A'); // Küçük harfi büyüt

  if (c >= 'A' && c <= 'Z') { // Harfse...
    strcpy_P(kod, MORS_HARF[c - 'A']); // ...Flash tablosundan Mors kodunu kopyala
  } else if (c >= '0' && c <= '9') { // Rakamsa...
    strcpy_P(kod, MORS_RAKAM[c - '0']); // ...Flash tablosundan rakam kodunu kopyala
  } else if (c == ' ') { // Boşluksa...
    ekraniGuncelle(mesaj, '_', "BOSLUK"); // Ekranda boşluk göster
    delay(BIRIM_MS * 4); // Kelimeler arası biraz daha uzun bekle
    return; // Çık
  } else { // Noktalama veya bilinmeyen işaretse...
    return; // ...atla
  } // karakter if/else biter

  ekraniGuncelle(mesaj, c, kod); // Aktif harfi ve kodunu ekranda göster
  Serial.print(c); // Bilgisayara harfi yaz
  Serial.print(F(" -> ")); // Ok çiz
  Serial.println(kod); // Mors kodunu yazıp alt satıra geç

  for (uint8_t i = 0; kod[i] != '\0'; i++) { // Her nokta/çizgi için sırayla dön
    butonKontrol(); // Bu sırada sessiz butonuna basılırsa hemen algıla
    int sure = (kod[i] == '.') ? BIRIM_MS : (BIRIM_MS * 3); // Nokta = 1 birim, çizgi = 3 birim
    digitalWrite(PIN_LED, HIGH); // Mavi LED'i yak
    if (sesAcik) tone(PIN_BUZZER, FREKANS_HZ); // Ses açıksa bip çal
    delay(sure); // Hesaplanan süre boyunca tut
    digitalWrite(PIN_LED, LOW); // LED'i kapat
    noTone(PIN_BUZZER); // Sesi kapat
    delay(BIRIM_MS); // İşaret arası 1 birim boşluk
  } // for döngüsü biter
  delay(BIRIM_MS * 2); // Harf arası ek 2 birim boşluk
} // morsKoduGonder() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_LED, OUTPUT); // Mavi LED çıkış
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış
  pinMode(PIN_SES_BTN, INPUT_PULLUP); // Sessiz butonu giriş

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla
  ekraniGuncelle("Mesaj yazin!", '-', "HAZIR"); // Bekleme ekranını göster

  Serial.println(F("Ekstra 01: Mors Mesaj Gonderici hazir!")); // Açılış mesajı
  Serial.println(F("Seri Monitor'e mesaj yazip Enter'a basin (or. SOS, MERHABA).")); // Örnek ver
} // setup() biter

void loop() { // Sürekli tekrar eder
  butonKontrol(); // Sessiz butonunu sürekli dinle

  while (Serial.available() > 0) { // Bilgisayardan gelen harfler varsa...
    uint8_t b = (uint8_t)Serial.read(); // 1 bayt oku
    char c = (char)b; // Harf olarak tut

    if (b == 0xC3 || b == 0xC4 || b == 0xC5) { // UTF-8 Türkçe 2-baytlı harf başlangıcıysa...
      unsigned long t = millis(); // İkinci baytı beklemek için zaman al
      while (Serial.available() == 0 && (millis() - t < 10)) {} // En fazla 10 ms bekle
      if (Serial.available() == 0) continue; // Gelmezse atla
      uint8_t b2 = (uint8_t)Serial.read(); // İkinci baytı oku
      if (b == 0xC3 && (b2 == 0xA7 || b2 == 0x87)) c = 'C'; // ç / Ç -> C
      else if (b == 0xC4 && (b2 == 0x9F || b2 == 0x9E)) c = 'G'; // ğ / Ğ -> G
      else if (b == 0xC4 && (b2 == 0xB1 || b2 == 0xB0)) c = 'I'; // ı / İ -> I
      else if (b == 0xC3 && (b2 == 0xB6 || b2 == 0x96)) c = 'O'; // ö / Ö -> O
      else if (b == 0xC5 && (b2 == 0x9F || b2 == 0x9E)) c = 'S'; // ş / Ş -> S
      else if (b == 0xC3 && (b2 == 0xBC || b2 == 0x9C)) c = 'U'; // ü / Ü -> U
      else continue; // Başka yabancı harfse atla
    } // Türkçe harf dönüştürme bloğu biter

    if (c == '\r') continue; // Satır başı karakterini yok say
    if (c == '\n') { // Enter geldiyse mesajı gönder!
      if (tamponTasti) { // 40 harfi geçtiyse...
        Serial.println(F("HATA: Maksimum 40 karakter!")); // ...uyar
        tamponTasti = false; // Bayrağı temizle
      } else if (tamponIdx > 0) { // Boş değilse...
        tampon[tamponIdx] = '\0'; // ...metin sonunu işaretle
        Serial.print(F("Gonderiliyor: ")); // Bilgi etiketi
        Serial.println(tampon); // Mesajı yaz
        for (uint8_t i = 0; tampon[i] != '\0'; i++) { // Her harfi sırayla Mors gönder
          morsKoduGonder(tampon, tampon[i]); // Tek harfi yayınla
        } // for döngüsü biter
        ekraniGuncelle(tampon, '*', "BITTI"); // Bitti ekranını göster
      } // if/else biter
      tamponIdx = 0; // Yeni mesaj için kutuyu başa sar
    } else if (tamponIdx < sizeof(tampon) - 1) { // Kutuda yer varsa...
      tampon[tamponIdx++] = c; // ...harfi ekle
    } else { // Kutu dolduysa...
      tamponTasti = true; // ...Enter gelene kadar kalanını at
    } // if/else biter
  } // while döngüsü biter
} // loop() biter
