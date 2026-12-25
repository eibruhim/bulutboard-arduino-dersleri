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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Dosya: [02-reaksiyon-oyunu.ino](02-reaksiyon-oyunu.ino)

```cpp
/**
 * Ekstra Proje 02 — Refleks ve Reaksiyon Süresi Oyunu (1 veya 2 Oyuncu)
 *
 * "BAS!!" yazdığı anda kim daha hızlı basarsa kazanır!
 * Erken basan FAUL olur; en hızlı süre EEPROM'a kalıcı kaydedilir.
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Opsiyonel Rengarenk halka sürücüsü
#include <EEPROM.h> // Kalıcı rekor defteri kütüphanesi

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_HALKA   = 6; // Rengarenk halka pini (Port E = D6, opsiyonel!)
constexpr uint8_t PIN_BUZZER  = 2; // Buzzer pini (2)
constexpr uint8_t PIN_LED     = 13; // Mavi LED pini (13)
constexpr uint8_t PIN_OYUNCU1 = A0; // 1. oyuncu butonu: Yeşil (A0)
constexpr uint8_t PIN_OYUNCU2 = A1; // 2. oyuncu butonu: Mavi (A1)
constexpr uint8_t PIN_BASLA   = A3; // Yeni tur başlatma butonu: Sarı (A3)

Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800); // 4 LED'li halkayı tanıt

constexpr int EEPROM_IMZA_ADR = 10; // Ders 15 ile çakışmasın diye 10. kutuyu kullan
constexpr int EEPROM_REKOR_ADR = 11; // 2 baytlık en iyi süre (11. ve 12. kutu)
constexpr uint8_t EEPROM_IMZA  = 0xC4; // Kayıt geçerlilik işareti

uint16_t enIyiMs = 9999; // Henüz rekor yoksa çok büyük sayı (9999 ms)

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) { // Halkanın 4 LED'ini aynı renge boyar
  uint32_t renk = halka.Color(r, g, b); // RGB rengini oluştur
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk); // 4 LED'e ata
  halka.show(); // Renkleri gönder
} // halkaRenk() biter

uint16_t rekorOku() { // Kayıtlı en hızlı süreyi EEPROM'dan okur
  if (EEPROM.read(EEPROM_IMZA_ADR) != EEPROM_IMZA) return 9999; // İmza yoksa henüz rekor yok
  uint16_t v = 0; // Okunan süreyi tutacak kutu
  EEPROM.get(EEPROM_REKOR_ADR, v); // 2 baytlık sayıyı oku
  return (v == 0 || v > 9999) ? 9999 : v; // Geçersizse 9999, geçerliyse süreyi döndür
} // rekorOku() biter

void rekorKaydet(uint16_t yeniMs) { // Yeni en hızlı süreyi EEPROM'a kaydeder
  EEPROM.update(EEPROM_IMZA_ADR, EEPROM_IMZA); // İmza farklıysa yaz
  EEPROM.put(EEPROM_REKOR_ADR, yeniMs); // Yeni 2 baytlık süreyi kaydet
} // rekorKaydet() biter

void beklemeEkrani() { // Başlangıç/bekleme ekranını çizen fonksiyon
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(15, 0); // Ortalanmış başlık
  ekran.print(F("REAKSIYON")); // Oyun adı
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
  ekran.setCursor(0, 14); // Oyuncu tuşları satırı
  ekran.print(F("O1:YSL  O2:MVI")); // Hangi oyuncu hangi renk?
  ekran.setCursor(2, 26); // Rekor satırı
  ekran.print(F("Rekor: ")); // Etiket
  if (enIyiMs >= 9999) ekran.print(F("---")); // Rekor yoksa çizgi göster
  else { ekran.print(enIyiMs); ekran.print(F("ms")); } // Varsa ms olarak göster
  ekran.setCursor(2, 39); // Alt satır
  ekran.print(F("SARI: BASLAT")); // Başlatma ipucu
  ekran.display(); // Ekranda göster
} // beklemeEkrani() biter

void sonucGoster(const __FlashStringHelper* kazanan, unsigned long sureMs, bool yeniRekor) { // Tur sonucunu çizer
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(kazanan); // Kazanan oyuncuyu yaz
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(4, 14); // Orta konum
  ekran.print(sureMs); // Tepki süresini büyük yaz
  ekran.setTextSize(1); // Küçük yazı
  ekran.print(F("ms")); // Milisaniye birimi
  ekran.setCursor(0, 32); // Rekor bilgisi satırı
  if (yeniRekor) ekran.print(F("YENI REKOR!")); // Rekor kırıldıysa kutla!
  else { ekran.print(F("Rekor: ")); ekran.print(enIyiMs); ekran.print(F("ms")); } // Yoksa eski rekoru yaz
  ekran.setCursor(0, 40); // Alt satır
  ekran.print(F("SARI: TEKRAR")); // Yeniden oynama ipucu
  ekran.display(); // Ekranda göster
} // sonucGoster() biter

void turOyna() { // Tek bir refleks yarışması turunu çalıştırır
  halkaRenk(255, 160, 0); // Sarı ışık: hazırlan!
  digitalWrite(PIN_LED, LOW); // Mavi LED kapalı
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(6, 10); // Orta üst
  ekran.print(F("HAZIR")); // "HAZIR" yaz
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(6, 32); // Alt satır
  ekran.print(F("Erken basma!")); // Uyarı yaz
  ekran.display(); // Ekranda göster

  unsigned long beklemeMs = (unsigned long)random(1500, 4500); // 1.5 - 4.5 sn arası sürpriz bekleme
  unsigned long baslangic = millis(); // Bekleme başlangıç anı
  while (millis() - baslangic < beklemeMs) { // Sürpriz süre boyunca bekle
    if (digitalRead(PIN_OYUNCU1) == LOW || digitalRead(PIN_OYUNCU2) == LOW) { // Biri erken bastıysa FAUL!
      bool o1 = (digitalRead(PIN_OYUNCU1) == LOW); // 1. oyuncu mu erken bastı?
      halkaRenk(255, 0, 0); // Kırmızı faul ışığı
      tone(PIN_BUZZER, 200, 350); // Kalın faul sesi
      ekran.clearDisplay(); // Ekranı temizle
      ekran.setTextSize(2); // Büyük yazı
      ekran.setCursor(10, 8); // Orta konum
      ekran.print(F("FAUL!")); // "FAUL!" yaz
      ekran.setTextSize(1); // Küçük yazı
      ekran.setCursor(2, 30); // Alt satır
      ekran.print(o1 ? F("O1 erken basti!") : F("O2 erken basti!")); // Kimin erken bastığını yaz
      ekran.display(); // Ekranda göster
      Serial.println(F("FAUL: Erken basildi!")); // Bilgisayara da yaz
      delay(1500); // 1.5 sn ekranda tut
      halkaRenk(0, 0, 0); // Halkayı kapat
      beklemeEkrani(); // Ana ekrana dön
      return; // Turu bitir
    } // faul if bloğu biter
  } // bekleme while döngüsü biter

  halkaRenk(0, 255, 0); // Yeşil ışık: ŞİMDİ BAS!
  digitalWrite(PIN_LED, HIGH); // Mavi LED'i yak
  tone(PIN_BUZZER, 1400, 90); // Tiz başla bip'i
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(8, 16); // Ortala
  ekran.print(F("BAS!!")); // "BAS!!" yaz
  ekran.display(); // Ekranda göster

  unsigned long tetikMs = millis(); // Kronometreyi başlat!
  int kazanan = 0; // 0 = henüz kimse basmadı
  while (kazanan == 0 && (millis() - tetikMs < 5000)) { // Maks 5 sn boyunca ilk basanı bekle
    if (digitalRead(PIN_OYUNCU1) == LOW) kazanan = 1; // 1. oyuncu bastı!
    else if (digitalRead(PIN_OYUNCU2) == LOW) kazanan = 2; // 2. oyuncu bastı!
  } // yarış while döngüsü biter
  unsigned long tepkiMs = millis() - tetikMs; // Geçen milisaniye = reaksiyon süresi!
  digitalWrite(PIN_LED, LOW); // Mavi LED'i söndür

  if (kazanan == 0) { // Kimse 5 sn'de basmadıysa...
    halkaRenk(0, 0, 180); // Mavi bekleme ışığı
    sonucGoster(F("ZAMAN ASIMI"), 5000, false); // Zaman aşımı göster
  } else { // Bir kazanan varsa...
    halkaRenk(kazanan == 1 ? 0 : 0, kazanan == 1 ? 255 : 100, kazanan == 1 ? 60 : 255); // O1=yeşil, O2=mavi
    tone(PIN_BUZZER, 880, 100); delay(110); // Kutlama 1. nota
    tone(PIN_BUZZER, 1175, 140); // Kutlama 2. nota
    bool rekor = (tepkiMs < enIyiMs); // Eski rekordan daha hızlı mı?
    if (rekor) { // Yeni rekorsa...
      enIyiMs = (uint16_t)tepkiMs; // ...rekoru güncelle
      rekorKaydet(enIyiMs); // ...EEPROM'a kalıcı yaz!
    } // rekor if bloğu biter
    Serial.print(F("Kazanan: O")); Serial.print(kazanan); // Kazananı yaz
    Serial.print(F(" | Sure: ")); Serial.print(tepkiMs); Serial.println(F(" ms")); // Süreyi yaz
    sonucGoster(kazanan == 1 ? F("O1 (YSL) KAZ!") : F("O2 (MVI) KAZ!"), tepkiMs, rekor); // Sonuç ekranı çiz
  } // kazanan if/else biter
  delay(800); // Sonucu okumak için kısa bekleme
} // turOyna() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_OYUNCU1, INPUT_PULLUP); // 1. oyuncu butonu giriş
  pinMode(PIN_OYUNCU2, INPUT_PULLUP); // 2. oyuncu butonu giriş
  pinMode(PIN_BASLA, INPUT_PULLUP); // Başlat butonu giriş
  pinMode(PIN_LED, OUTPUT); // Mavi LED çıkış
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış
  randomSeed(analogRead(A6)); // Sürpriz bekleme süreleri için rastgele tohum

  enIyiMs = rekorOku(); // Eski rekoru yükle
  halka.begin(); // Halkayı başlat
  halka.setBrightness(40); // Parlaklık 40/255
  halkaRenk(0, 0, 0); // Başta kapalı

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğu
  beklemeEkrani(); // İlk ekranı çiz

  Serial.println(F("Ekstra 02: Reaksiyon Oyunu hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (digitalRead(PIN_BASLA) == LOW) { // Sarı butona basıldıysa...
    delay(200); // Kısa bekleme
    turOyna(); // Yeni tur başlat!
  } // if bloğu biter
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `155` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <Adafruit_NeoPixel.h>` | Opsiyonel Rengarenk halka sürücüsü |
| `11` | `#include <EEPROM.h>` | Kalıcı rekor defteri kütüphanesi |
| `13` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `15` | `constexpr uint8_t PIN_HALKA   = 6;` | Rengarenk halka pini (Port E = D6, opsiyonel!) |
| `16` | `constexpr uint8_t PIN_BUZZER  = 2;` | Buzzer pini (2) |
| `17` | `constexpr uint8_t PIN_LED     = 13;` | Mavi LED pini (13) |
| `18` | `constexpr uint8_t PIN_OYUNCU1 = A0;` | 1. oyuncu butonu: Yeşil (A0) |
| `19` | `constexpr uint8_t PIN_OYUNCU2 = A1;` | 2. oyuncu butonu: Mavi (A1) |
| `20` | `constexpr uint8_t PIN_BASLA   = A3;` | Yeni tur başlatma butonu: Sarı (A3) |
| `22` | `Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800);` | 4 LED'li halkayı tanıt |
| `24` | `constexpr int EEPROM_IMZA_ADR = 10;` | Ders 15 ile çakışmasın diye 10. kutuyu kullan |
| `25` | `constexpr int EEPROM_REKOR_ADR = 11;` | 2 baytlık en iyi süre (11. ve 12. kutu) |
| `26` | `constexpr uint8_t EEPROM_IMZA  = 0xC4;` | Kayıt geçerlilik işareti |
| `28` | `uint16_t enIyiMs = 9999;` | Henüz rekor yoksa çok büyük sayı (9999 ms) |
| `30` | `void halkaRenk(uint8_t r, uint8_t g, uint8_t b) {` | Halkanın 4 LED'ini aynı renge boyar |
| `31` | `uint32_t renk = halka.Color(r, g, b);` | RGB rengini oluştur |
| `32` | `for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);` | 4 LED'e ata |
| `33` | `halka.show();` | Renkleri gönder |
| `34` | `}` | halkaRenk() biter |
| `36` | `uint16_t rekorOku() {` | Kayıtlı en hızlı süreyi EEPROM'dan okur |
| `37` | `if (EEPROM.read(EEPROM_IMZA_ADR) != EEPROM_IMZA) return 9999;` | İmza yoksa henüz rekor yok |
| `38` | `uint16_t v = 0;` | Okunan süreyi tutacak kutu |
| `39` | `EEPROM.get(EEPROM_REKOR_ADR, v);` | 2 baytlık sayıyı oku |
| `40` | `return (v == 0 \|\| v > 9999) ? 9999 : v;` | Geçersizse 9999, geçerliyse süreyi döndür |
| `41` | `}` | rekorOku() biter |
| `43` | `void rekorKaydet(uint16_t yeniMs) {` | Yeni en hızlı süreyi EEPROM'a kaydeder |
| `44` | `EEPROM.update(EEPROM_IMZA_ADR, EEPROM_IMZA);` | İmza farklıysa yaz |
| `45` | `EEPROM.put(EEPROM_REKOR_ADR, yeniMs);` | Yeni 2 baytlık süreyi kaydet |
| `46` | `}` | rekorKaydet() biter |
| `48` | `void beklemeEkrani() {` | Başlangıç/bekleme ekranını çizen fonksiyon |
| `49` | `ekran.clearDisplay();` | Ekranı temizle |
| `50` | `ekran.setTextSize(1);` | Küçük yazı |
| `51` | `ekran.setCursor(15, 0);` | Ortalanmış başlık |
| `52` | `ekran.print(F("REAKSIYON"));` | Oyun adı |
| `53` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `54` | `ekran.setCursor(0, 14);` | Oyuncu tuşları satırı |
| `55` | `ekran.print(F("O1:YSL  O2:MVI"));` | Hangi oyuncu hangi renk? |
| `56` | `ekran.setCursor(2, 26);` | Rekor satırı |
| `57` | `ekran.print(F("Rekor: "));` | Etiket |
| `58` | `if (enIyiMs >= 9999) ekran.print(F("---"));` | Rekor yoksa çizgi göster |
| `59` | `else { ekran.print(enIyiMs); ekran.print(F("ms")); }` | Varsa ms olarak göster |
| `60` | `ekran.setCursor(2, 39);` | Alt satır |
| `61` | `ekran.print(F("SARI: BASLAT"));` | Başlatma ipucu |
| `62` | `ekran.display();` | Ekranda göster |
| `63` | `}` | beklemeEkrani() biter |
| `65` | `void sonucGoster(const __FlashStringHelper* kazanan, unsigned long sureMs, bool yeniRekor) {` | Tur sonucunu çizer |
| `66` | `ekran.clearDisplay();` | Ekranı temizle |
| `67` | `ekran.setTextSize(1);` | Küçük yazı |
| `68` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `69` | `ekran.print(kazanan);` | Kazanan oyuncuyu yaz |
| `70` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `71` | `ekran.setTextSize(2);` | Büyük yazı |
| `72` | `ekran.setCursor(4, 14);` | Orta konum |
| `73` | `ekran.print(sureMs);` | Tepki süresini büyük yaz |
| `74` | `ekran.setTextSize(1);` | Küçük yazı |
| `75` | `ekran.print(F("ms"));` | Milisaniye birimi |
| `76` | `ekran.setCursor(0, 32);` | Rekor bilgisi satırı |
| `77` | `if (yeniRekor) ekran.print(F("YENI REKOR!"));` | Rekor kırıldıysa kutla! |
| `78` | `else { ekran.print(F("Rekor: ")); ekran.print(enIyiMs); ekran.print(F("ms")); }` | Yoksa eski rekoru yaz |
| `79` | `ekran.setCursor(0, 40);` | Alt satır |
| `80` | `ekran.print(F("SARI: TEKRAR"));` | Yeniden oynama ipucu |
| `81` | `ekran.display();` | Ekranda göster |
| `82` | `}` | sonucGoster() biter |
| `84` | `void turOyna() {` | Tek bir refleks yarışması turunu çalıştırır |
| `85` | `halkaRenk(255, 160, 0);` | Sarı ışık: hazırlan! |
| `86` | `digitalWrite(PIN_LED, LOW);` | Mavi LED kapalı |
| `87` | `ekran.clearDisplay();` | Ekranı temizle |
| `88` | `ekran.setTextSize(2);` | Büyük yazı |
| `89` | `ekran.setCursor(6, 10);` | Orta üst |
| `90` | `ekran.print(F("HAZIR"));` | "HAZIR" yaz |
| `91` | `ekran.setTextSize(1);` | Küçük yazı |
| `92` | `ekran.setCursor(6, 32);` | Alt satır |
| `93` | `ekran.print(F("Erken basma!"));` | Uyarı yaz |
| `94` | `ekran.display();` | Ekranda göster |
| `96` | `unsigned long beklemeMs = (unsigned long)random(1500, 4500);` | 1.5 - 4.5 sn arası sürpriz bekleme |
| `97` | `unsigned long baslangic = millis();` | Bekleme başlangıç anı |
| `98` | `while (millis() - baslangic < beklemeMs) {` | Sürpriz süre boyunca bekle |
| `99` | `if (digitalRead(PIN_OYUNCU1) == LOW \|\| digitalRead(PIN_OYUNCU2) == LOW) {` | Biri erken bastıysa FAUL! |
| `100` | `bool o1 = (digitalRead(PIN_OYUNCU1) == LOW);` | 1. oyuncu mu erken bastı? |
| `101` | `halkaRenk(255, 0, 0);` | Kırmızı faul ışığı |
| `102` | `tone(PIN_BUZZER, 200, 350);` | Kalın faul sesi |
| `103` | `ekran.clearDisplay();` | Ekranı temizle |
| `104` | `ekran.setTextSize(2);` | Büyük yazı |
| `105` | `ekran.setCursor(10, 8);` | Orta konum |
| `106` | `ekran.print(F("FAUL!"));` | "FAUL!" yaz |
| `107` | `ekran.setTextSize(1);` | Küçük yazı |
| `108` | `ekran.setCursor(2, 30);` | Alt satır |
| `109` | `ekran.print(o1 ? F("O1 erken basti!") : F("O2 erken basti!"));` | Kimin erken bastığını yaz |
| `110` | `ekran.display();` | Ekranda göster |
| `111` | `Serial.println(F("FAUL: Erken basildi!"));` | Bilgisayara da yaz |
| `112` | `delay(1500);` | 1.5 sn ekranda tut |
| `113` | `halkaRenk(0, 0, 0);` | Halkayı kapat |
| `114` | `beklemeEkrani();` | Ana ekrana dön |
| `115` | `return;` | Turu bitir |
| `116` | `}` | faul if bloğu biter |
| `117` | `}` | bekleme while döngüsü biter |
| `119` | `halkaRenk(0, 255, 0);` | Yeşil ışık: ŞİMDİ BAS! |
| `120` | `digitalWrite(PIN_LED, HIGH);` | Mavi LED'i yak |
| `121` | `tone(PIN_BUZZER, 1400, 90);` | Tiz başla bip'i |
| `122` | `ekran.clearDisplay();` | Ekranı temizle |
| `123` | `ekran.setTextSize(2);` | Büyük yazı |
| `124` | `ekran.setCursor(8, 16);` | Ortala |
| `125` | `ekran.print(F("BAS!!"));` | "BAS!!" yaz |
| `126` | `ekran.display();` | Ekranda göster |
| `128` | `unsigned long tetikMs = millis();` | Kronometreyi başlat! |
| `129` | `int kazanan = 0;` | 0 = henüz kimse basmadı |
| `130` | `while (kazanan == 0 && (millis() - tetikMs < 5000)) {` | Maks 5 sn boyunca ilk basanı bekle |
| `131` | `if (digitalRead(PIN_OYUNCU1) == LOW) kazanan = 1;` | 1. oyuncu bastı! |
| `132` | `else if (digitalRead(PIN_OYUNCU2) == LOW) kazanan = 2;` | 2. oyuncu bastı! |
| `133` | `}` | yarış while döngüsü biter |
| `134` | `unsigned long tepkiMs = millis() - tetikMs;` | Geçen milisaniye = reaksiyon süresi! |
| `135` | `digitalWrite(PIN_LED, LOW);` | Mavi LED'i söndür |
| `137` | `if (kazanan == 0) {` | Kimse 5 sn'de basmadıysa... |
| `138` | `halkaRenk(0, 0, 180);` | Mavi bekleme ışığı |
| `139` | `sonucGoster(F("ZAMAN ASIMI"), 5000, false);` | Zaman aşımı göster |
| `140` | `} else {` | Bir kazanan varsa... |
| `141` | `halkaRenk(kazanan == 1 ? 0 : 0, kazanan == 1 ? 255 : 100, kazanan == 1 ? 60 : 255);` | O1=yeşil, O2=mavi |
| `142` | `tone(PIN_BUZZER, 880, 100); delay(110);` | Kutlama 1. nota |
| `143` | `tone(PIN_BUZZER, 1175, 140);` | Kutlama 2. nota |
| `144` | `bool rekor = (tepkiMs < enIyiMs);` | Eski rekordan daha hızlı mı? |
| `145` | `if (rekor) {` | Yeni rekorsa... |
| `146` | `enIyiMs = (uint16_t)tepkiMs;` | ...rekoru güncelle |
| `147` | `rekorKaydet(enIyiMs);` | ...EEPROM'a kalıcı yaz! |
| `148` | `}` | rekor if bloğu biter |
| `149` | `Serial.print(F("Kazanan: O")); Serial.print(kazanan);` | Kazananı yaz |
| `150` | `Serial.print(F(" \| Sure: ")); Serial.print(tepkiMs); Serial.println(F(" ms"));` | Süreyi yaz |
| `151` | `sonucGoster(kazanan == 1 ? F("O1 (YSL) KAZ!") : F("O2 (MVI) KAZ!"), tepkiMs, rekor);` | Sonuç ekranı çiz |
| `152` | `}` | kazanan if/else biter |
| `153` | `delay(800);` | Sonucu okumak için kısa bekleme |
| `154` | `}` | turOyna() biter |
| `156` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `157` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `158` | `pinMode(PIN_OYUNCU1, INPUT_PULLUP);` | 1. oyuncu butonu giriş |
| `159` | `pinMode(PIN_OYUNCU2, INPUT_PULLUP);` | 2. oyuncu butonu giriş |
| `160` | `pinMode(PIN_BASLA, INPUT_PULLUP);` | Başlat butonu giriş |
| `161` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED çıkış |
| `162` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer çıkış |
| `163` | `randomSeed(analogRead(A6));` | Sürpriz bekleme süreleri için rastgele tohum |
| `165` | `enIyiMs = rekorOku();` | Eski rekoru yükle |
| `166` | `halka.begin();` | Halkayı başlat |
| `167` | `halka.setBrightness(40);` | Parlaklık 40/255 |
| `168` | `halkaRenk(0, 0, 0);` | Başta kapalı |
| `170` | `ekran.begin();` | Ekranı başlat |
| `171` | `ekran.setContrast(55);` | Ekran koyuluğu |
| `172` | `beklemeEkrani();` | İlk ekranı çiz |
| `174` | `Serial.println(F("Ekstra 02: Reaksiyon Oyunu hazir!"));` | Açılış mesajı |
| `175` | `}` | setup() biter |
| `177` | `void loop() {` | Sürekli tekrar eder |
| `178` | `if (digitalRead(PIN_BASLA) == LOW) {` | Sarı butona basıldıysa... |
| `179` | `delay(200);` | Kısa bekleme |
| `180` | `turOyna();` | Yeni tur başlat! |
| `181` | `}` | if bloğu biter |
| `182` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🚀 Kendin Dene
1. 3 tur üzerinden puan sayan "Turnuva Modu" ekleyin.
2. `Ders 04` Makey pad'lerini timsah kabloyla bağlayıp ellerinizle değil 2 farklı metal kaşığa vurarak oynayın!

[⬅️ Ekstra 01: Mors Verici](../01-mors-mesaj-gonderici/README.md) | [🏠 Ana Sayfa](../../README.md) | [➡️ Ekstra 03: Kalibrasyon Aracı](../03-sensor-kalibrasyon-araci/README.md)
