# Ders 14 — Nokia 5110 Grafik LCD: Çizim, Bitmap ve Menü Sistemi

[⬅️ Ders 13](../ders-13-mikrofon-alkis-anahtari/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 15 ➡️](../ders-15-joystick-ve-mini-oyun/README.md)

## 🎯 Dersin Amacı
**Nokia 5110 (84×48)** ekranın piksel koordinat sistemini, **`PROGMEM`** kullanarak ATmega328P'nin 2 KB'lık RAM'ini korumayı, geometrik çizim komutlarını ve **çok sayfalı kullanıcı arayüzü / menü** oluşturmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Nokia 5110 Grafik LCD** (dahili, `D8–D12`)
- **4× Dahili Buton** (`A0–A3`)
- **Dahili Buzzer (`D2`)**

## 🔌 Koordinat Sistemi
```text
(0,0) ─────────────────────────► X (83,0)
  │   ████████████████████████   <- Başlık çubuğu (y = 0..9)
  │   Çizim alanı (y = 10..47)
  ▼
Y (0,47)                       (83,47)
```

## 💡 Önemli Teknik Kavramlar
- **Neden `F("metin")` ve `PROGMEM`?** ATmega328P'nin **SRAM belleği yalnızca 2048 bayttır** (Nokia 5110 görüntü tamponu tek başına **504 bayt** yer kaplar!). Sabit metin ve ikonları `F()` ve `PROGMEM` ile 32 KB'lık Flash bellekte tutarak çökmeleri önleriz.
- **Arka Işık:** Ekranın sol altındaki kaydırmalı anahtardan (`EKRAN IŞIĞI`) kontrol edilir.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `sayfa1Sekiller()` içinde kendi isminizi ters renk (`WHITE` yazı, `BLACK` arka plan) bir kutu içine yazdırın.
2. **Orta:** Sayfa sayısını 5'e çıkarıp 5. sayfada zıplayan bir top animasyonu yapın!
3. **Zor:** 16×16 boyutunda kendi özel piksel ikonunuzu (kalp, robot yüzü vb.) ikili bitmap olarak tasarlayıp `drawBitmap()` ile ekranda gösterin.

## 🔍 Kodun Adım Adım Açıklaması

- `BULUT_IKON_32x16[] PROGMEM`: 32×16 bitmap ikon SRAM yerine Flash bellekte tutulur.
- `bosRam()`: ATmega328P üzerindeki anlık boş SRAM baytını heap/stack farkından hesaplar.
- Sayfa 2'de Sarı (`A3`) ve Kırmızı (`A2`) butonlarla canlı kontrast ayarı yapılır (`constrain` ile güvenli aralık!).

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-14-nokia-5110-grafik-ekran.ino](ders-14-nokia-5110-grafik-ekran.ino)

```cpp
/**
 * Ders 14 — Nokia 5110 Grafik LCD: Çizim, PROGMEM Bitmap ve Çok Sayfalı Menü
 *
 * 4 butonla 4 sayfa arasında gezerek bulut resmi çizmeyi, geometrik
 * şekilleri, canlı kontrast ayarını ve boş hafızayı görmeyi öğretir!
 */

#include <Adafruit_GFX.h> // Şekil ve yazı çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <avr/pgmspace.h> // Büyük verileri büyük çantada (Flash / PROGMEM) tutmak için

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_BUZZER  = 2; // Menü "tık" sesi için buzzer (2)
constexpr uint8_t PIN_BTN_YSL = A0; // Yeşil buton: önceki sayfa
constexpr uint8_t PIN_BTN_MVI = A1; // Mavi buton: sonraki sayfa
constexpr uint8_t PIN_BTN_KRM = A2; // Kırmızı buton: kontrastı azalt
constexpr uint8_t PIN_BTN_SRI = A3; // Sarı buton: kontrastı artır

const unsigned char BULUT_IKON_32x16[] PROGMEM = { // 32x16 piksel bulut resmi (1=siyah nokta, 0=beyaz)
  0x00, 0x03, 0xC0, 0x00, // Resmin 1. satır noktaları
  0x00, 0x0F, 0xF0, 0x00, // Resmin 2. satır noktaları
  0x00, 0x1C, 0x38, 0x00, // Resmin 3. satır noktaları
  0x03, 0xF8, 0x1F, 0x80, // Resmin 4. satır noktaları
  0x07, 0xE0, 0x07, 0xC0, // Resmin 5. satır noktaları
  0x0C, 0x00, 0x00, 0x60, // Resmin 6. satır noktaları
  0x18, 0x00, 0x00, 0x30, // Resmin 7. satır noktaları
  0x70, 0x00, 0x00, 0x1C, // Resmin 8. satır noktaları
  0xE0, 0x00, 0x00, 0x0E, // Resmin 9. satır noktaları
  0xC0, 0x00, 0x00, 0x06, // Resmin 10. satır noktaları
  0xC0, 0x00, 0x00, 0x06, // Resmin 11. satır noktaları
  0xE0, 0x00, 0x00, 0x0E, // Resmin 12. satır noktaları
  0x7F, 0xFF, 0xFF, 0xFC, // Resmin 13. satır noktaları (bulutun düz tabanı)
  0x3F, 0xFF, 0xFF, 0xF8, // Resmin 14. satır noktaları
  0x00, 0x00, 0x00, 0x00, // Resmin 15. satırı (boş)
  0x00, 0x00, 0x00, 0x00 // Resmin 16. satırı (boş)
}; // bitmap dizisi biter

uint8_t aktifSayfa = 0; // Şu an hangi sayfadayız? (0, 1, 2 veya 3)
constexpr uint8_t TOPLAM_SAYFA = 4; // Toplam sayfa sayısı
uint8_t kontrast = 55; // Ekran koyuluğu (başta 55)
unsigned long sonTikMs = 0; // Son buton tıklama zamanı

int bosRam() { // Kartın küçük defterinde (2048 bayt SRAM) kaç bayt boş kaldığını ölçer
  extern int __heap_start, *__brkval; // Hafızanın dolu bölümünün başlangıç/bitiş işaretleri
  int v; // Şu anki geçici kutunun hafıza adresini görmek için
  return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval); // İki adres arasındaki boşluk = boş RAM!
} // bosRam() biter

bool butonTik(uint8_t pin) { // Butona basılınca kısa bip çalıp true döndüren yardımcı fonksiyon
  if (digitalRead(pin) == LOW && (millis() - sonTikMs >= 200)) { // Basıldıysa ve 200 ms geçtiyse...
    sonTikMs = millis(); // ...saati güncelle
    tone(PIN_BUZZER, 1100, 35); // ...küçük tık sesi çal
    return true; // ...evet basıldı!
  } // if bloğu biter
  return false; // Basılmadı
} // butonTik() biter

void baslikCiz(const __FlashStringHelper* baslik) { // Ekran üstüne siyah şerit ve sayfa no çizen fonksiyon
  ekran.fillRect(0, 0, 84, 10, BLACK); // Üst şeridi siyah doldur
  ekran.setTextColor(WHITE); // Yazıyı beyaz yap (siyahın üstünde okunsun!)
  ekran.setCursor(2, 1); // Sol üstten hafif içeri başla
  ekran.print(baslik); // Sayfa başlığını yaz
  ekran.setCursor(66, 1); // Sağ üst köşeye git
  ekran.print(aktifSayfa + 1); // Sayfa numarasını 1'den başlatarak yaz
  ekran.print('/'); // Araya eğik çizgi koy
  ekran.print(TOPLAM_SAYFA); // Toplam sayfa sayısını yaz
  ekran.setTextColor(BLACK); // Sonraki yazılar için rengi tekrar siyah yap
} // baslikCiz() biter

void sayfa0Bulut() { // 1. sayfa: bulut logosu ve zıplayan noktalar
  baslikCiz(F("BULUT BOARD")); // Başlık çubuğunu çiz
  ekran.drawBitmap(26, 14, BULUT_IKON_32x16, 32, 16, BLACK); // Flash'taki bulut resmini ekrana çiz
  int y = 32 + ((millis() / 300) % 2); // Noktaları yukarı-aşağı 1 piksel oynat
  ekran.fillCircle(12, y, 2, BLACK); // Sol süs noktasını çiz
  ekran.fillCircle(72, y + 1, 2, BLACK); // Sağ süs noktasını çiz
  ekran.setCursor(9, 36); // Alt ipucu satırı
  ekran.print(F("< YSL | MVI >")); // Hangi butonun sayfa değiştirdiğini göster
} // sayfa0Bulut() biter

void sayfa1Sekiller() { // 2. sayfa: kare, daire, üçgen
  baslikCiz(F("GEOMETRI")); // Başlık çubuğunu çiz
  ekran.drawRect(3, 14, 22, 22, BLACK); // Boş kare çiz
  ekran.fillRect(8, 19, 12, 12, BLACK); // İçine dolu küçük kare çiz
  ekran.drawCircle(42, 25, 11, BLACK); // Ortaya boş daire çiz
  ekran.fillCircle(42, 25, 4, BLACK); // İçine dolu küçük daire çiz
  ekran.drawTriangle(60, 36, 70, 14, 80, 36, BLACK); // Sağa üçgen çiz
  ekran.setCursor(6, 40); // En alt satır
  ekran.print(F("84 x 48 piksel")); // Ekranın nokta boyutunu yaz
} // sayfa1Sekiller() biter

void sayfa2Kontrast() { // 3. sayfa: canlı ekran koyuluğu ayarı
  baslikCiz(F("KONTRAST")); // Başlık çubuğunu çiz
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(28, 14); // Ortala
  ekran.print(kontrast); // Şu anki kontrast sayısını yaz
  ekran.setTextSize(1); // Küçük yazı
  int barW = constrain(map(kontrast, 35, 80, 0, 76), 0, 76); // Kontrastı çubuk genişliğine çevir ve sınırla
  ekran.drawRect(3, 32, 78, 6, BLACK); // Boş çubuk çerçevesi
  ekran.fillRect(4, 33, barW, 4, BLACK); // Kontrast kadar içini doldur
  ekran.setCursor(4, 40); // Alt ipucu satırı
  ekran.print(F("SRI:+   KRM:-")); // Sarı artırır, kırmızı azaltır
} // sayfa2Kontrast() biter

void sayfa3Sistem() { // 4. sayfa: kart bilgileri
  baslikCiz(F("SISTEM")); // Başlık çubuğunu çiz
  unsigned long sn = millis() / 1000; // Milisaniyeyi saniyeye çevir
  ekran.setCursor(2, 14); // 1. bilgi satırı
  ekran.print(F("Sure: ")); // Etiket
  ekran.print(sn); // Kart kaç saniyedir açık?
  ekran.print(F(" sn")); // Birim

  ekran.setCursor(2, 25); // 2. bilgi satırı
  ekran.print(F("Bos RAM:")); // Etiket
  ekran.print(bosRam()); // Boş kalan RAM bayt sayısı
  ekran.print(F("B")); // Bayt simgesi

  ekran.setCursor(2, 36); // 3. bilgi satırı
  ekran.print(F("ATmega328P 5V")); // İşlemci adı ve voltajı
} // sayfa3Sistem() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap
  pinMode(PIN_BTN_YSL, INPUT_PULLUP); // Yeşil butonu giriş yap
  pinMode(PIN_BTN_MVI, INPUT_PULLUP); // Mavi butonu giriş yap
  pinMode(PIN_BTN_KRM, INPUT_PULLUP); // Kırmızı butonu giriş yap
  pinMode(PIN_BTN_SRI, INPUT_PULLUP); // Sarı butonu giriş yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(kontrast); // Başlangıç kontrastını uygula
  Serial.println(F("Ders 14: Nokia 5110 Grafik ve Menu Sistemi hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (butonTik(PIN_BTN_YSL)) { // Yeşile basıldıysa bir önceki sayfaya git
    aktifSayfa = (aktifSayfa == 0) ? (TOPLAM_SAYFA - 1) : (aktifSayfa - 1); // 0'daysa son sayfaya sar
  } // if bloğu biter
  if (butonTik(PIN_BTN_MVI)) { // Maviye basıldıysa bir sonraki sayfaya git
    aktifSayfa = (aktifSayfa + 1) % TOPLAM_SAYFA; // Son sayfadan 0'a sar
  } // if bloğu biter

  if (aktifSayfa == 2) { // Yalnızca kontrast sayfasındaysak...
    if (butonTik(PIN_BTN_SRI) && kontrast < 80) { // ...Sarı basılıysa ve 80'den küçükse...
      kontrast += 2; // ...kontrastı 2 artır
      ekran.setContrast(kontrast); // ...ekrana hemen uygula
    } // artır if bloğu biter
    if (butonTik(PIN_BTN_KRM) && kontrast > 35) { // ...Kırmızı basılıysa ve 35'ten büyükse...
      kontrast -= 2; // ...kontrastı 2 azalt
      ekran.setContrast(kontrast); // ...ekrana hemen uygula
    } // azalt if bloğu biter
  } // sayfa 2 if bloğu biter

  ekran.clearDisplay(); // Yeni sayfa çizmek için ekranı temizle
  switch (aktifSayfa) { // Hangi sayfa seçiliyse onu çiz
    case 0: sayfa0Bulut(); break; // 1. sayfa
    case 1: sayfa1Sekiller(); break; // 2. sayfa
    case 2: sayfa2Kontrast(); break; // 3. sayfa
    case 3: sayfa3Sistem(); break; // 4. sayfa
  } // switch bloğu biter
  ekran.display(); // Çizilen sayfayı ekranda göster
  delay(50); // Ekran titremesin diye 50 ms bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `138` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Şekil ve yazı çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <avr/pgmspace.h>` | Büyük verileri büyük çantada (Flash / PROGMEM) tutmak için |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_BUZZER  = 2;` | Menü "tık" sesi için buzzer (2) |
| `15` | `constexpr uint8_t PIN_BTN_YSL = A0;` | Yeşil buton: önceki sayfa |
| `16` | `constexpr uint8_t PIN_BTN_MVI = A1;` | Mavi buton: sonraki sayfa |
| `17` | `constexpr uint8_t PIN_BTN_KRM = A2;` | Kırmızı buton: kontrastı azalt |
| `18` | `constexpr uint8_t PIN_BTN_SRI = A3;` | Sarı buton: kontrastı artır |
| `20` | `const unsigned char BULUT_IKON_32x16[] PROGMEM = {` | 32x16 piksel bulut resmi (1=siyah nokta, 0=beyaz) |
| `21` | `0x00, 0x03, 0xC0, 0x00,` | Resmin 1. satır noktaları |
| `22` | `0x00, 0x0F, 0xF0, 0x00,` | Resmin 2. satır noktaları |
| `23` | `0x00, 0x1C, 0x38, 0x00,` | Resmin 3. satır noktaları |
| `24` | `0x03, 0xF8, 0x1F, 0x80,` | Resmin 4. satır noktaları |
| `25` | `0x07, 0xE0, 0x07, 0xC0,` | Resmin 5. satır noktaları |
| `26` | `0x0C, 0x00, 0x00, 0x60,` | Resmin 6. satır noktaları |
| `27` | `0x18, 0x00, 0x00, 0x30,` | Resmin 7. satır noktaları |
| `28` | `0x70, 0x00, 0x00, 0x1C,` | Resmin 8. satır noktaları |
| `29` | `0xE0, 0x00, 0x00, 0x0E,` | Resmin 9. satır noktaları |
| `30` | `0xC0, 0x00, 0x00, 0x06,` | Resmin 10. satır noktaları |
| `31` | `0xC0, 0x00, 0x00, 0x06,` | Resmin 11. satır noktaları |
| `32` | `0xE0, 0x00, 0x00, 0x0E,` | Resmin 12. satır noktaları |
| `33` | `0x7F, 0xFF, 0xFF, 0xFC,` | Resmin 13. satır noktaları (bulutun düz tabanı) |
| `34` | `0x3F, 0xFF, 0xFF, 0xF8,` | Resmin 14. satır noktaları |
| `35` | `0x00, 0x00, 0x00, 0x00,` | Resmin 15. satırı (boş) |
| `36` | `0x00, 0x00, 0x00, 0x00` | Resmin 16. satırı (boş) |
| `37` | `};` | bitmap dizisi biter |
| `39` | `uint8_t aktifSayfa = 0;` | Şu an hangi sayfadayız? (0, 1, 2 veya 3) |
| `40` | `constexpr uint8_t TOPLAM_SAYFA = 4;` | Toplam sayfa sayısı |
| `41` | `uint8_t kontrast = 55;` | Ekran koyuluğu (başta 55) |
| `42` | `unsigned long sonTikMs = 0;` | Son buton tıklama zamanı |
| `44` | `int bosRam() {` | Kartın küçük defterinde (2048 bayt SRAM) kaç bayt boş kaldığını ölçer |
| `45` | `extern int __heap_start, *__brkval;` | Hafızanın dolu bölümünün başlangıç/bitiş işaretleri |
| `46` | `int v;` | Şu anki geçici kutunun hafıza adresini görmek için |
| `47` | `return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);` | İki adres arasındaki boşluk = boş RAM! |
| `48` | `}` | bosRam() biter |
| `50` | `bool butonTik(uint8_t pin) {` | Butona basılınca kısa bip çalıp true döndüren yardımcı fonksiyon |
| `51` | `if (digitalRead(pin) == LOW && (millis() - sonTikMs >= 200)) {` | Basıldıysa ve 200 ms geçtiyse... |
| `52` | `sonTikMs = millis();` | ...saati güncelle |
| `53` | `tone(PIN_BUZZER, 1100, 35);` | ...küçük tık sesi çal |
| `54` | `return true;` | ...evet basıldı! |
| `55` | `}` | if bloğu biter |
| `56` | `return false;` | Basılmadı |
| `57` | `}` | butonTik() biter |
| `59` | `void baslikCiz(const __FlashStringHelper* baslik) {` | Ekran üstüne siyah şerit ve sayfa no çizen fonksiyon |
| `60` | `ekran.fillRect(0, 0, 84, 10, BLACK);` | Üst şeridi siyah doldur |
| `61` | `ekran.setTextColor(WHITE);` | Yazıyı beyaz yap (siyahın üstünde okunsun!) |
| `62` | `ekran.setCursor(2, 1);` | Sol üstten hafif içeri başla |
| `63` | `ekran.print(baslik);` | Sayfa başlığını yaz |
| `64` | `ekran.setCursor(66, 1);` | Sağ üst köşeye git |
| `65` | `ekran.print(aktifSayfa + 1);` | Sayfa numarasını 1'den başlatarak yaz |
| `66` | `ekran.print('/');` | Araya eğik çizgi koy |
| `67` | `ekran.print(TOPLAM_SAYFA);` | Toplam sayfa sayısını yaz |
| `68` | `ekran.setTextColor(BLACK);` | Sonraki yazılar için rengi tekrar siyah yap |
| `69` | `}` | baslikCiz() biter |
| `71` | `void sayfa0Bulut() {` | 1. sayfa: bulut logosu ve zıplayan noktalar |
| `72` | `baslikCiz(F("BULUT BOARD"));` | Başlık çubuğunu çiz |
| `73` | `ekran.drawBitmap(26, 14, BULUT_IKON_32x16, 32, 16, BLACK);` | Flash'taki bulut resmini ekrana çiz |
| `74` | `int y = 32 + ((millis() / 300) % 2);` | Noktaları yukarı-aşağı 1 piksel oynat |
| `75` | `ekran.fillCircle(12, y, 2, BLACK);` | Sol süs noktasını çiz |
| `76` | `ekran.fillCircle(72, y + 1, 2, BLACK);` | Sağ süs noktasını çiz |
| `77` | `ekran.setCursor(9, 36);` | Alt ipucu satırı |
| `78` | `ekran.print(F("< YSL \| MVI >"));` | Hangi butonun sayfa değiştirdiğini göster |
| `79` | `}` | sayfa0Bulut() biter |
| `81` | `void sayfa1Sekiller() {` | 2. sayfa: kare, daire, üçgen |
| `82` | `baslikCiz(F("GEOMETRI"));` | Başlık çubuğunu çiz |
| `83` | `ekran.drawRect(3, 14, 22, 22, BLACK);` | Boş kare çiz |
| `84` | `ekran.fillRect(8, 19, 12, 12, BLACK);` | İçine dolu küçük kare çiz |
| `85` | `ekran.drawCircle(42, 25, 11, BLACK);` | Ortaya boş daire çiz |
| `86` | `ekran.fillCircle(42, 25, 4, BLACK);` | İçine dolu küçük daire çiz |
| `87` | `ekran.drawTriangle(60, 36, 70, 14, 80, 36, BLACK);` | Sağa üçgen çiz |
| `88` | `ekran.setCursor(6, 40);` | En alt satır |
| `89` | `ekran.print(F("84 x 48 piksel"));` | Ekranın nokta boyutunu yaz |
| `90` | `}` | sayfa1Sekiller() biter |
| `92` | `void sayfa2Kontrast() {` | 3. sayfa: canlı ekran koyuluğu ayarı |
| `93` | `baslikCiz(F("KONTRAST"));` | Başlık çubuğunu çiz |
| `94` | `ekran.setTextSize(2);` | Büyük yazı |
| `95` | `ekran.setCursor(28, 14);` | Ortala |
| `96` | `ekran.print(kontrast);` | Şu anki kontrast sayısını yaz |
| `97` | `ekran.setTextSize(1);` | Küçük yazı |
| `98` | `int barW = constrain(map(kontrast, 35, 80, 0, 76), 0, 76);` | Kontrastı çubuk genişliğine çevir ve sınırla |
| `99` | `ekran.drawRect(3, 32, 78, 6, BLACK);` | Boş çubuk çerçevesi |
| `100` | `ekran.fillRect(4, 33, barW, 4, BLACK);` | Kontrast kadar içini doldur |
| `101` | `ekran.setCursor(4, 40);` | Alt ipucu satırı |
| `102` | `ekran.print(F("SRI:+   KRM:-"));` | Sarı artırır, kırmızı azaltır |
| `103` | `}` | sayfa2Kontrast() biter |
| `105` | `void sayfa3Sistem() {` | 4. sayfa: kart bilgileri |
| `106` | `baslikCiz(F("SISTEM"));` | Başlık çubuğunu çiz |
| `107` | `unsigned long sn = millis() / 1000;` | Milisaniyeyi saniyeye çevir |
| `108` | `ekran.setCursor(2, 14);` | 1. bilgi satırı |
| `109` | `ekran.print(F("Sure: "));` | Etiket |
| `110` | `ekran.print(sn);` | Kart kaç saniyedir açık? |
| `111` | `ekran.print(F(" sn"));` | Birim |
| `113` | `ekran.setCursor(2, 25);` | 2. bilgi satırı |
| `114` | `ekran.print(F("Bos RAM:"));` | Etiket |
| `115` | `ekran.print(bosRam());` | Boş kalan RAM bayt sayısı |
| `116` | `ekran.print(F("B"));` | Bayt simgesi |
| `118` | `ekran.setCursor(2, 36);` | 3. bilgi satırı |
| `119` | `ekran.print(F("ATmega328P 5V"));` | İşlemci adı ve voltajı |
| `120` | `}` | sayfa3Sistem() biter |
| `122` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `123` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `124` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `125` | `pinMode(PIN_BTN_YSL, INPUT_PULLUP);` | Yeşil butonu giriş yap |
| `126` | `pinMode(PIN_BTN_MVI, INPUT_PULLUP);` | Mavi butonu giriş yap |
| `127` | `pinMode(PIN_BTN_KRM, INPUT_PULLUP);` | Kırmızı butonu giriş yap |
| `128` | `pinMode(PIN_BTN_SRI, INPUT_PULLUP);` | Sarı butonu giriş yap |
| `130` | `ekran.begin();` | Ekranı başlat |
| `131` | `ekran.setContrast(kontrast);` | Başlangıç kontrastını uygula |
| `132` | `Serial.println(F("Ders 14: Nokia 5110 Grafik ve Menu Sistemi hazir!"));` | Açılış mesajı |
| `133` | `}` | setup() biter |
| `135` | `void loop() {` | Sürekli tekrar eder |
| `136` | `if (butonTik(PIN_BTN_YSL)) {` | Yeşile basıldıysa bir önceki sayfaya git |
| `137` | `aktifSayfa = (aktifSayfa == 0) ? (TOPLAM_SAYFA - 1) : (aktifSayfa - 1);` | 0'daysa son sayfaya sar |
| `138` | `}` | if bloğu biter |
| `139` | `if (butonTik(PIN_BTN_MVI)) {` | Maviye basıldıysa bir sonraki sayfaya git |
| `140` | `aktifSayfa = (aktifSayfa + 1) % TOPLAM_SAYFA;` | Son sayfadan 0'a sar |
| `141` | `}` | if bloğu biter |
| `143` | `if (aktifSayfa == 2) {` | Yalnızca kontrast sayfasındaysak... |
| `144` | `if (butonTik(PIN_BTN_SRI) && kontrast < 80) {` | ...Sarı basılıysa ve 80'den küçükse... |
| `145` | `kontrast += 2;` | ...kontrastı 2 artır |
| `146` | `ekran.setContrast(kontrast);` | ...ekrana hemen uygula |
| `147` | `}` | artır if bloğu biter |
| `148` | `if (butonTik(PIN_BTN_KRM) && kontrast > 35) {` | ...Kırmızı basılıysa ve 35'ten büyükse... |
| `149` | `kontrast -= 2;` | ...kontrastı 2 azalt |
| `150` | `ekran.setContrast(kontrast);` | ...ekrana hemen uygula |
| `151` | `}` | azalt if bloğu biter |
| `152` | `}` | sayfa 2 if bloğu biter |
| `154` | `ekran.clearDisplay();` | Yeni sayfa çizmek için ekranı temizle |
| `155` | `switch (aktifSayfa) {` | Hangi sayfa seçiliyse onu çiz |
| `156` | `case 0: sayfa0Bulut(); break;` | 1. sayfa |
| `157` | `case 1: sayfa1Sekiller(); break;` | 2. sayfa |
| `158` | `case 2: sayfa2Kontrast(); break;` | 3. sayfa |
| `159` | `case 3: sayfa3Sistem(); break;` | 4. sayfa |
| `160` | `}` | switch bloğu biter |
| `161` | `ekran.display();` | Çizilen sayfayı ekranda göster |
| `162` | `delay(50);` | Ekran titremesin diye 50 ms bekle |
| `163` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 14: Nokia 5110 Grafik ve Menu Sistemi hazir!
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Kendi kartınız için bulduğunuz en net `kontrast` değerini diğer derslerde `ekran.setContrast(...)` içine yazabilirsiniz.
- `84×48` ekranda `textSize(1)` ile tek satıra en fazla **14 karakter** sığar.

---

[⬅️ Ders 13](../ders-13-mikrofon-alkis-anahtari/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 15 ➡️](../ders-15-joystick-ve-mini-oyun/README.md)
