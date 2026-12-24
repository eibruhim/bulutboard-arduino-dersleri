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

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-14-nokia-5110-grafik-ekran.ino](ders-14-nokia-5110-grafik-ekran.ino)

```cpp
/**
 * Ders 14 — Nokia 5110 Grafik LCD: Çizim, PROGMEM Bitmap ve Çok Sayfalı Menü
 *
 * 84x48 piksel Nokia 5110 ekranın tüm grafik yeteneklerini gösterir:
 *  Sayfa 0: PROGMEM içinde saklanan Bulut Board logosu + animasyonlu yıldızlar
 *  Sayfa 1: Geometrik şekiller (daire, dikdörtgen, üçgen, çizgi)
 *  Sayfa 2: Kontrast ayarı ekranı (Yukarı/Aşağı butonla canlı ayar!)
 *  Sayfa 3: Çalışma süresi (uptime) & boş RAM göstergesi
 *
 * Butonlar:
 *  - Yeşil (A0): Önceki sayfa
 *  - Mavi  (A1): Sonraki sayfa
 *  - Sarı  (A3): Kontrast +2 (Sayfa 2'de)
 *  - Kırmızı(A2): Kontrast -2 (Sayfa 2'de)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <avr/pgmspace.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_BTN_YSL = A0; // Sol / Önceki
constexpr uint8_t PIN_BTN_MVI = A1; // Sağ / Sonraki
constexpr uint8_t PIN_BTN_KRM = A2; // Aşağı / Azalt
constexpr uint8_t PIN_BTN_SRI = A3; // Yukarı / Artır

// 32x16 piksel bulut ikonu (Flash bellekte saklanır -> SRAM tasarrufu!)
const unsigned char BULUT_IKON_32x16[] PROGMEM = {
  0x00, 0x03, 0xC0, 0x00,
  0x00, 0x0F, 0xF0, 0x00,
  0x00, 0x1C, 0x38, 0x00,
  0x03, 0xF8, 0x1F, 0x80,
  0x07, 0xE0, 0x07, 0xC0,
  0x0C, 0x00, 0x00, 0x60,
  0x18, 0x00, 0x00, 0x30,
  0x70, 0x00, 0x00, 0x1C,
  0xE0, 0x00, 0x00, 0x0E,
  0xC0, 0x00, 0x00, 0x06,
  0xC0, 0x00, 0x00, 0x06,
  0xE0, 0x00, 0x00, 0x0E,
  0x7F, 0xFF, 0xFF, 0xFC,
  0x3F, 0xFF, 0xFF, 0xF8,
  0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x00, 0x00
};

uint8_t aktifSayfa = 0;
constexpr uint8_t TOPLAM_SAYFA = 4;
uint8_t kontrast = 55;
unsigned long sonTikMs = 0;

// Boş SRAM miktarını hesaplar (ATmega328P toplam 2048 bayt)
int bosRam() {
  extern int __heap_start, *__brkval;
  int v;
  return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval);
}

bool butonTik(uint8_t pin) {
  if (digitalRead(pin) == LOW && (millis() - sonTikMs >= 200)) {
    sonTikMs = millis();
    tone(PIN_BUZZER, 1100, 35);
    return true;
  }
  return false;
}

void baslikCiz(const __FlashStringHelper* baslik) {
  ekran.fillRect(0, 0, 84, 10, BLACK);
  ekran.setTextColor(WHITE);
  ekran.setCursor(2, 1);
  ekran.print(baslik);
  ekran.setCursor(66, 1);
  ekran.print(aktifSayfa + 1);
  ekran.print('/');
  ekran.print(TOPLAM_SAYFA);
  ekran.setTextColor(BLACK);
}

void sayfa0Bulut() {
  baslikCiz(F("BULUT BOARD"));
  ekran.drawBitmap(26, 14, BULUT_IKON_32x16, 32, 16, BLACK);
  // Küçük kayan nokta animasyonu
  int y = 32 + ((millis() / 300) % 2);
  ekran.fillCircle(12, y, 2, BLACK);
  ekran.fillCircle(72, y + 1, 2, BLACK);
  ekran.setCursor(9, 36);
  ekran.print(F("< YSL | MVI >"));
}

void sayfa1Sekiller() {
  baslikCiz(F("GEOMETRI"));
  ekran.drawRect(3, 14, 22, 22, BLACK);
  ekran.fillRect(8, 19, 12, 12, BLACK);
  ekran.drawCircle(42, 25, 11, BLACK);
  ekran.fillCircle(42, 25, 4, BLACK);
  ekran.drawTriangle(60, 36, 70, 14, 80, 36, BLACK);
  ekran.setCursor(6, 40);
  ekran.print(F("84 x 48 piksel"));
}

void sayfa2Kontrast() {
  baslikCiz(F("KONTRAST"));
  ekran.setTextSize(2);
  ekran.setCursor(28, 14);
  ekran.print(kontrast);
  ekran.setTextSize(1);
  int barW = constrain(map(kontrast, 35, 80, 0, 76), 0, 76);
  ekran.drawRect(3, 32, 78, 6, BLACK);
  ekran.fillRect(4, 33, barW, 4, BLACK);
  ekran.setCursor(4, 40);
  ekran.print(F("SRI:+   KRM:-"));
}

void sayfa3Sistem() {
  baslikCiz(F("SISTEM"));
  unsigned long sn = millis() / 1000;
  ekran.setCursor(2, 14);
  ekran.print(F("Sure: "));
  ekran.print(sn);
  ekran.print(F(" sn"));

  ekran.setCursor(2, 25);
  ekran.print(F("Bos RAM:"));
  ekran.print(bosRam());
  ekran.print(F("B"));

  ekran.setCursor(2, 36);
  ekran.print(F("ATmega328P 5V"));
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_BTN_YSL, INPUT_PULLUP);
  pinMode(PIN_BTN_MVI, INPUT_PULLUP);
  pinMode(PIN_BTN_KRM, INPUT_PULLUP);
  pinMode(PIN_BTN_SRI, INPUT_PULLUP);

  ekran.begin();
  ekran.setContrast(kontrast);
  Serial.println(F("Ders 14: Nokia 5110 Grafik ve Menu Sistemi hazir!"));
}

void loop() {
  if (butonTik(PIN_BTN_YSL)) {
    aktifSayfa = (aktifSayfa == 0) ? (TOPLAM_SAYFA - 1) : (aktifSayfa - 1);
  }
  if (butonTik(PIN_BTN_MVI)) {
    aktifSayfa = (aktifSayfa + 1) % TOPLAM_SAYFA;
  }

  if (aktifSayfa == 2) {
    if (butonTik(PIN_BTN_SRI) && kontrast < 80) {
      kontrast += 2;
      ekran.setContrast(kontrast);
    }
    if (butonTik(PIN_BTN_KRM) && kontrast > 35) {
      kontrast -= 2;
      ekran.setContrast(kontrast);
    }
  }

  ekran.clearDisplay();
  switch (aktifSayfa) {
    case 0: sayfa0Bulut(); break;
    case 1: sayfa1Sekiller(); break;
    case 2: sayfa2Kontrast(); break;
    case 3: sayfa3Sistem(); break;
  }
  ekran.display();
  delay(50);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 14: Nokia 5110 Grafik ve Menu Sistemi hazir!
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Kendi kartınız için bulduğunuz en net `kontrast` değerini diğer derslerde `ekran.setContrast(...)` içine yazabilirsiniz.
- `84×48` ekranda `textSize(1)` ile tek satıra en fazla **14 karakter** sığar.

---

[⬅️ Ders 13](../ders-13-mikrofon-alkis-anahtari/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 15 ➡️](../ders-15-joystick-ve-mini-oyun/README.md)
