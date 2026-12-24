# Ders 05 — Adreslenebilir RGB LED'ler: Robot Gözleri ve Rengarenk Halka

[⬅️ Ders 04](../ders-04-makey-dokunmatik-piyano/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 06 ➡️](../ders-06-trafik-lambasi/README.md)

## 🎯 Dersin Amacı
**WS2812B (NeoPixel)** adreslenebilir LED'lerin tek kablo üzerinden nasıl yüzlerce renk ürettiğini, **RGB / HSV renk modelini** ve `millis()` ile **akıcı, bloklamasız animasyon** yazmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Robot Gözleri** (2× WS2812B RGB LED — dahili, `D13`)
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **4× Dahili Buton** (`A0–A3`)
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| Robot Gözleri (2 LED) | Dahili | `D13` |
| **Rengarenk Bulutcuk** (4 LED) | **Port E (Mor)** | `D6` |
| Mod Butonları | Dahili | `A0` Gökkuşağı · `A3` Polis · `A2` Nefes · `A1` Kapat |

## 💡 Çalışma Mantığı
- Klasik bir RGB LED için 3 ayrı pin gerekir. **WS2812B (NeoPixel)** LED'lerin her birinin içinde minik bir sürücü çip bulunur; bu sayede **tek bir dijital pinle** her LED'e bağımsız `(R, G, B)` değeri (0–255) gönderilir!
- **`ColorHSV(ton)`** tek bir açı değeriyle (`0–65535`) gökkuşağının tüm renklerini pürüzsüz gezmeyi sağlar.
- **`gamma32()`** insan gözünün ışık hassasiyetini dengeleyerek geçişleri daha doğal yapar.

> **ℹ️ D13 Notu:** Robot gözleri `D13` pinini mavi LED ile paylaşır. Veri gönderilirken mavi LED'in hafifçe yanıp sönmesi tamamen normaldir.

## ⚠️ Sık Yapılan Hatalar
- `setBrightness(255)` ile tüm LED'leri beyaz yakmak USB portundan fazla akım çeker; eğitim projelerinde **`30–60`** arası parlaklık hem göz sağlığı hem USB güvenliği için idealdir.
- `setPixelColor()` sonrasında **`show()`** çağırmayı unutmak (değişiklik ekrana/LED'e yansımaz).
- Renkler ters görünürse (kırmızı yerine yeşil) `NEO_GRB` yerine `NEO_RGB` deneyin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `halka` üzerindeki 4 LED'i sırayla dönen tek bir beyaz nokta ("kara şimşek / yükleniyor" halkası) yapın.
2. **Orta:** Sol gözü sıcak (turuncu), sağ gözü soğuk (turkuaz) yapıp butonla göz renklerini değiştirin.
3. **Zor:** Ders 04'teki Makey pad'leriyle birleştirip her meyveye dokunduğunuzda Rengarenk halkada farklı bir renk patlaması oluşturun!

## 🔍 Kodun Adım Adım Açıklaması

- İki ayrı `Adafruit_NeoPixel` nesnesi oluşturulur: `gozler` (`D13`, 2 LED) ve `halka` (`D6`, 4 LED).
- `gokkusagiKare()`: `ColorHSV(ton)` + `gamma32()` ile pürüzsüz renk geçişi üretir.
- `loop()`: `delay()` yerine `millis()` kullandığı için animasyon çalışırken buton değişimine anında tepki verir.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-05-rgb-gozler-ve-rengarenk.ino](ders-05-rgb-gozler-ve-rengarenk.ino)

```cpp
/**
 * Ders 05 — Adreslenebilir RGB LED'ler: Robot Gözleri ve Rengarenk Halka
 *
 * Bu ders hem ana kart üzerindeki 2x WS2812B Robot Gözü LED'lerini (D13)
 * hem de Port E (D6) üzerine bağlanan Rengarenk Bulutcuk (4x WS2812B halka)
 * modülünü Adafruit_NeoPixel kütüphanesiyle sürer.
 *
 * Buton kontrolleri:
 *  - Yeşil  (A0): Gökkuşağı animasyonu
 *  - Sarı   (A3): Kırmızı/Mavi polis çakarı
 *  - Kırmızı(A2): Sıcak ateş / nefes alma efekti
 *  - Mavi   (A1): Tüm LED'leri kapat
 *
 * Bağlantı:
 *  - Rengarenk Bulutcuk -> Port E (Mor, D6)
 */

#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_GOZLER    = 13; // Robot gözleri (2 LED)
constexpr uint8_t ADET_GOZLER   = 2;

constexpr uint8_t PIN_RENGARENK = 6;  // Port E (Mor, D6) -> Rengarenk Bulutcuk (4 LED)
constexpr uint8_t ADET_HALKA    = 4;

// Buton pinleri
constexpr uint8_t PIN_BTN_YSL = A0;
constexpr uint8_t PIN_BTN_MVI = A1;
constexpr uint8_t PIN_BTN_KRM = A2;
constexpr uint8_t PIN_BTN_SRI = A3;

Adafruit_NeoPixel gozler(ADET_GOZLER, PIN_GOZLER, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel halka(ADET_HALKA, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

enum AnimasyonModu { MOD_GOKKUSAGI, MOD_POLIS, MOD_NEFES, MOD_KAPALI };
AnimasyonModu aktifMod = MOD_GOKKUSAGI;

uint16_t renkAci = 0;
unsigned long sonKareMs = 0;

void hepsiniGoster() {
  gozler.show();
  halka.show();
}

void hepsiniTemizle() {
  gozler.clear();
  halka.clear();
  hepsiniGoster();
}

// 0-65535 arası HSV tonunu RGB renge çevirip her iki şeride uygular
void gokkusagiKare() {
  for (uint8_t i = 0; i < ADET_GOZLER; i++) {
    uint16_t ton = renkAci + (i * 32768UL / ADET_GOZLER);
    gozler.setPixelColor(i, gozler.gamma32(gozler.ColorHSV(ton)));
  }
  for (uint8_t i = 0; i < ADET_HALKA; i++) {
    uint16_t ton = renkAci + (i * 65536UL / ADET_HALKA);
    halka.setPixelColor(i, halka.gamma32(halka.ColorHSV(ton)));
  }
  hepsiniGoster();
  renkAci += 512;
}

void polisKare(bool faz) {
  uint32_t solRenk = faz ? halka.Color(255, 0, 0) : halka.Color(0, 0, 255);
  uint32_t sagRenk = faz ? halka.Color(0, 0, 255) : halka.Color(255, 0, 0);

  gozler.setPixelColor(0, solRenk);
  gozler.setPixelColor(1, sagRenk);

  halka.setPixelColor(0, solRenk);
  halka.setPixelColor(1, solRenk);
  halka.setPixelColor(2, sagRenk);
  halka.setPixelColor(3, sagRenk);
  hepsiniGoster();
}

void nefesKare(uint8_t adim) {
  // 0..255..0 üçgen dalga
  uint8_t seviye = (adim < 128) ? (adim * 2) : ((255 - adim) * 2);
  uint32_t renk = halka.Color(seviye, seviye / 4, 0); // Sıcak kehribar/ateş
  for (uint8_t i = 0; i < ADET_GOZLER; i++) gozler.setPixelColor(i, renk);
  for (uint8_t i = 0; i < ADET_HALKA; i++)  halka.setPixelColor(i, renk);
  hepsiniGoster();
}

void setup() {
  Serial.begin(9600);

  pinMode(PIN_BTN_YSL, INPUT_PULLUP);
  pinMode(PIN_BTN_MVI, INPUT_PULLUP);
  pinMode(PIN_BTN_KRM, INPUT_PULLUP);
  pinMode(PIN_BTN_SRI, INPUT_PULLUP);

  gozler.begin();
  halka.begin();

  // USB akım güvenliği için parlaklık 40/255 tutulur
  gozler.setBrightness(40);
  halka.setBrightness(40);
  hepsiniTemizle();

  Serial.println(F("Ders 05: Robot Gozleri + Rengarenk Bulutcuk hazir!"));
  Serial.println(F("Yesil=Gokkusagi, Sari=Polis, Kirmizi=Nefes, Mavi=Kapat"));
}

void loop() {
  // Butonlardan anında mod değiştir (delay() olmadığı için gecikme yok!)
  if (digitalRead(PIN_BTN_YSL) == LOW) { aktifMod = MOD_GOKKUSAGI; }
  if (digitalRead(PIN_BTN_SRI) == LOW) { aktifMod = MOD_POLIS; }
  if (digitalRead(PIN_BTN_KRM) == LOW) { aktifMod = MOD_NEFES; }
  if (digitalRead(PIN_BTN_MVI) == LOW) { aktifMod = MOD_KAPALI; hepsiniTemizle(); }

  unsigned long simdi = millis();
  static bool polisFaz = false;
  static uint8_t nefesAdim = 0;

  switch (aktifMod) {
    case MOD_GOKKUSAGI:
      if (simdi - sonKareMs >= 25) {
        sonKareMs = simdi;
        gokkusagiKare();
      }
      break;
    case MOD_POLIS:
      if (simdi - sonKareMs >= 160) {
        sonKareMs = simdi;
        polisFaz = !polisFaz;
        polisKare(polisFaz);
      }
      break;
    case MOD_NEFES:
      if (simdi - sonKareMs >= 20) {
        sonKareMs = simdi;
        nefesKare(nefesAdim++);
      }
      break;
    case MOD_KAPALI:
      break;
  }
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 05: Robot Gozleri + Rengarenk Bulutcuk hazir!
Yesil=Gokkusagi, Sari=Polis, Kirmizi=Nefes, Mavi=Kapat
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Renkler yeşil/kırmızı ters görünürse `NEO_GRB` yerine `NEO_RGB` yazın.
- USB'den beslerken parlaklığı `30–60` arasında tutmak kartı ve gözleri korur.

---

[⬅️ Ders 04](../ders-04-makey-dokunmatik-piyano/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 06 ➡️](../ders-06-trafik-lambasi/README.md)
