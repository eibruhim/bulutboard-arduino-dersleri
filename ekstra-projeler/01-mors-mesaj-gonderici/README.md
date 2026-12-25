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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Dosya: [01-mors-mesaj-gonderici.ino](01-mors-mesaj-gonderici.ino)

```cpp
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
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `129` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <avr/pgmspace.h>` | Mors tablosunu büyük çantada (Flash / PROGMEM) tutmak için |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_LED     = 13;` | Mavi LED pini (13) |
| `15` | `constexpr uint8_t PIN_BUZZER  = 2;` | Buzzer pini (2) |
| `16` | `constexpr uint8_t PIN_SES_BTN = A3;` | Sarı buton: sesi aç / kapat |
| `18` | `constexpr int BIRIM_MS = 110;` | Nokta süresi (küçülünce mesaj daha hızlı gider!) |
| `19` | `constexpr uint16_t FREKANS_HZ = 784;` | Bip sesi notası: Sol5 (784 Hz) |
| `21` | `const char MORS_HARF[26][6] PROGMEM = {` | A'dan Z'ye tüm harflerin Mors kodları |
| `22` | `".-",   "-...", "-.-.", "-..",  ".",    "..-.", "--.",  "....", "..",` | A - I arası harfler |
| `23` | `".---", "-.-",  ".-..", "--",   "-.",   "---",  ".--.", "--.-", ".-.",` | J - R arası harfler |
| `24` | `"...",  "-",    "..-",  "...-", ".--",  "-..-", "-.--", "--.."` | S - Z arası harfler |
| `25` | `};` | harf tablosu biter |
| `27` | `const char MORS_RAKAM[10][6] PROGMEM = {` | 0'dan 9'a tüm rakamların Mors kodları |
| `28` | `"-----", ".----", "..---", "...--", "....-",` | 0 - 4 arası rakamlar |
| `29` | `".....", "-....", "--...", "---..", "----."` | 5 - 9 arası rakamlar |
| `30` | `};` | rakam tablosu biter |
| `32` | `bool sesAcik = true;` | Başta ses açık olsun |
| `33` | `unsigned long sonBtnMs = 0;` | Sessiz butonu ark önleme zamanı |
| `34` | `char tampon[41];` | Maksimum 40 harflik mesaj kutusu (+1 bitiş işareti) |
| `35` | `uint8_t tamponIdx = 0;` | Kutuda biriken harf sayısı |
| `36` | `bool tamponTasti = false;` | 40 harften uzun mesaj koruması |
| `38` | `void butonKontrol() {` | Sarı butona basılınca sesi açıp kapatan fonksiyon |
| `39` | `if (digitalRead(PIN_SES_BTN) == LOW && (millis() - sonBtnMs >= 280)) {` | Basıldıysa... |
| `40` | `sonBtnMs = millis();` | Zamanı güncelle |
| `41` | `sesAcik = !sesAcik;` | Açık/kapalı ters çevir |
| `42` | `Serial.println(sesAcik ? F("Ses: ACIK") : F("Ses: KAPALI"));` | Bilgisayara bildir |
| `43` | `}` | if bloğu biter |
| `44` | `}` | butonKontrol() biter |
| `46` | `void ekraniGuncelle(const char* mesaj, char aktifKarakter, const char* kod) {` | Mesajı ve aktif harfi ekrana çizer |
| `47` | `ekran.clearDisplay();` | Ekranı temizle |
| `48` | `ekran.setTextSize(1);` | Küçük yazı |
| `49` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `50` | `ekran.print(F("MORS VERICI "));` | Başlık |
| `51` | `ekran.print(sesAcik ? F("S+") : F("S-"));` | Ses açık (S+) veya kapalı (S-) |
| `52` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Üst çizgi |
| `54` | `ekran.setCursor(0, 12);` | Mesaj satırı |
| `55` | `ekran.println(mesaj);` | Gönderilen tam mesajı yaz |
| `57` | `ekran.drawFastHLine(0, 30, 84, BLACK);` | Alt çizgi |
| `58` | `ekran.setTextSize(2);` | Büyük yazı |
| `59` | `ekran.setCursor(2, 33);` | Sol alt |
| `60` | `ekran.print(aktifKarakter);` | Şu an gönderilen harfi büyük göster |
| `61` | `ekran.setTextSize(1);` | Küçük yazı |
| `62` | `ekran.setCursor(22, 37);` | Sağ alt |
| `63` | `ekran.print(kod);` | O harfin nokta-çizgi kodunu yaz |
| `64` | `ekran.display();` | Ekranda göster |
| `65` | `}` | ekraniGuncelle() biter |
| `67` | `void morsKoduGonder(const char* mesaj, char c) {` | Tek bir harfi LED ve sesle Mors olarak yollar |
| `68` | `char kod[6] = "";` | Bulunacak nokta-çizgi kodunun kutusu |
| `69` | `if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');` | Küçük harfi büyüt |
| `71` | `if (c >= 'A' && c <= 'Z') {` | Harfse... |
| `72` | `strcpy_P(kod, MORS_HARF[c - 'A']);` | ...Flash tablosundan Mors kodunu kopyala |
| `73` | `} else if (c >= '0' && c <= '9') {` | Rakamsa... |
| `74` | `strcpy_P(kod, MORS_RAKAM[c - '0']);` | ...Flash tablosundan rakam kodunu kopyala |
| `75` | `} else if (c == ' ') {` | Boşluksa... |
| `76` | `ekraniGuncelle(mesaj, '_', "BOSLUK");` | Ekranda boşluk göster |
| `77` | `delay(BIRIM_MS * 4);` | Kelimeler arası biraz daha uzun bekle |
| `78` | `return;` | Çık |
| `79` | `} else {` | Noktalama veya bilinmeyen işaretse... |
| `80` | `return;` | ...atla |
| `81` | `}` | karakter if/else biter |
| `83` | `ekraniGuncelle(mesaj, c, kod);` | Aktif harfi ve kodunu ekranda göster |
| `84` | `Serial.print(c);` | Bilgisayara harfi yaz |
| `85` | `Serial.print(F(" -> "));` | Ok çiz |
| `86` | `Serial.println(kod);` | Mors kodunu yazıp alt satıra geç |
| `88` | `for (uint8_t i = 0; kod[i] != '\0'; i++) {` | Her nokta/çizgi için sırayla dön |
| `89` | `butonKontrol();` | Bu sırada sessiz butonuna basılırsa hemen algıla |
| `90` | `int sure = (kod[i] == '.') ? BIRIM_MS : (BIRIM_MS * 3);` | Nokta = 1 birim, çizgi = 3 birim |
| `91` | `digitalWrite(PIN_LED, HIGH);` | Mavi LED'i yak |
| `92` | `if (sesAcik) tone(PIN_BUZZER, FREKANS_HZ);` | Ses açıksa bip çal |
| `93` | `delay(sure);` | Hesaplanan süre boyunca tut |
| `94` | `digitalWrite(PIN_LED, LOW);` | LED'i kapat |
| `95` | `noTone(PIN_BUZZER);` | Sesi kapat |
| `96` | `delay(BIRIM_MS);` | İşaret arası 1 birim boşluk |
| `97` | `}` | for döngüsü biter |
| `98` | `delay(BIRIM_MS * 2);` | Harf arası ek 2 birim boşluk |
| `99` | `}` | morsKoduGonder() biter |
| `101` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `102` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `103` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED çıkış |
| `104` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer çıkış |
| `105` | `pinMode(PIN_SES_BTN, INPUT_PULLUP);` | Sessiz butonu giriş |
| `107` | `ekran.begin();` | Ekranı başlat |
| `108` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `109` | `ekraniGuncelle("Mesaj yazin!", '-', "HAZIR");` | Bekleme ekranını göster |
| `111` | `Serial.println(F("Ekstra 01: Mors Mesaj Gonderici hazir!"));` | Açılış mesajı |
| `112` | `Serial.println(F("Seri Monitor'e mesaj yazip Enter'a basin (or. SOS, MERHABA)."));` | Örnek ver |
| `113` | `}` | setup() biter |
| `115` | `void loop() {` | Sürekli tekrar eder |
| `116` | `butonKontrol();` | Sessiz butonunu sürekli dinle |
| `118` | `while (Serial.available() > 0) {` | Bilgisayardan gelen harfler varsa... |
| `119` | `uint8_t b = (uint8_t)Serial.read();` | 1 bayt oku |
| `120` | `char c = (char)b;` | Harf olarak tut |
| `122` | `if (b == 0xC3 \|\| b == 0xC4 \|\| b == 0xC5) {` | UTF-8 Türkçe 2-baytlı harf başlangıcıysa... |
| `123` | `unsigned long t = millis();` | İkinci baytı beklemek için zaman al |
| `124` | `while (Serial.available() == 0 && (millis() - t < 10)) {}` | En fazla 10 ms bekle |
| `125` | `if (Serial.available() == 0) continue;` | Gelmezse atla |
| `126` | `uint8_t b2 = (uint8_t)Serial.read();` | İkinci baytı oku |
| `127` | `if (b == 0xC3 && (b2 == 0xA7 \|\| b2 == 0x87)) c = 'C';` | ç / Ç -> C |
| `128` | `else if (b == 0xC4 && (b2 == 0x9F \|\| b2 == 0x9E)) c = 'G';` | ğ / Ğ -> G |
| `129` | `else if (b == 0xC4 && (b2 == 0xB1 \|\| b2 == 0xB0)) c = 'I';` | ı / İ -> I |
| `130` | `else if (b == 0xC3 && (b2 == 0xB6 \|\| b2 == 0x96)) c = 'O';` | ö / Ö -> O |
| `131` | `else if (b == 0xC5 && (b2 == 0x9F \|\| b2 == 0x9E)) c = 'S';` | ş / Ş -> S |
| `132` | `else if (b == 0xC3 && (b2 == 0xBC \|\| b2 == 0x9C)) c = 'U';` | ü / Ü -> U |
| `133` | `else continue;` | Başka yabancı harfse atla |
| `134` | `}` | Türkçe harf dönüştürme bloğu biter |
| `136` | `if (c == '\r') continue;` | Satır başı karakterini yok say |
| `137` | `if (c == '\n') {` | Enter geldiyse mesajı gönder! |
| `138` | `if (tamponTasti) {` | 40 harfi geçtiyse... |
| `139` | `Serial.println(F("HATA: Maksimum 40 karakter!"));` | ...uyar |
| `140` | `tamponTasti = false;` | Bayrağı temizle |
| `141` | `} else if (tamponIdx > 0) {` | Boş değilse... |
| `142` | `tampon[tamponIdx] = '\0';` | ...metin sonunu işaretle |
| `143` | `Serial.print(F("Gonderiliyor: "));` | Bilgi etiketi |
| `144` | `Serial.println(tampon);` | Mesajı yaz |
| `145` | `for (uint8_t i = 0; tampon[i] != '\0'; i++) {` | Her harfi sırayla Mors gönder |
| `146` | `morsKoduGonder(tampon, tampon[i]);` | Tek harfi yayınla |
| `147` | `}` | for döngüsü biter |
| `148` | `ekraniGuncelle(tampon, '*', "BITTI");` | Bitti ekranını göster |
| `149` | `}` | if/else biter |
| `150` | `tamponIdx = 0;` | Yeni mesaj için kutuyu başa sar |
| `151` | `} else if (tamponIdx < sizeof(tampon) - 1) {` | Kutuda yer varsa... |
| `152` | `tampon[tamponIdx++] = c;` | ...harfi ekle |
| `153` | `} else {` | Kutu dolduysa... |
| `154` | `tamponTasti = true;` | ...Enter gelene kadar kalanını at |
| `155` | `}` | if/else biter |
| `156` | `}` | while döngüsü biter |
| `157` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## ⚠️ Sık Yapılan Hatalar
- **Hiçbir şey göndermiyor:** Seri Monitör alt kısmındaki satır sonu ayarının **`Newline` (`LF`)** veya **`Both NL & CR`** olduğundan emin olun (`No line ending` seçiliyse mesaj gönderilmez!).

[🏠 Ana Sayfa](../../README.md) | [➡️ Ekstra 02: Reaksiyon Oyunu](../02-reaksiyon-oyunu/README.md)
