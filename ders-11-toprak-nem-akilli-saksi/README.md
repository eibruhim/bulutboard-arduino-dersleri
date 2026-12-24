# Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi

[⬅️ Ders 10](../ders-10-sicaklik-lm35-termometre/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 12 ➡️](../ders-12-sivi-algilayici-su-seviye/README.md)

## 🎯 Dersin Amacı
**Toprak Nem sensörü** kalibrasyonunu (`KURU_DEGER` / `ISLAK_DEGER`), yüzde dönüşümünü, **elektroliz / korozyon koruma** bilincini ve Nokia 5110 ekranda **dinamik yüz ifadesi arayüzü** tasarlamayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Toprak Nem Bulutcuk**
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Dahili Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Toprak Nem Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Kuru toprak elektriği çok az iletir → yüksek direnç → yüksek analog okuma (`~980`).
- Islak toprak iyonlar sayesinde elektriği daha iyi iletir → düşük analog okuma (`~320`).
- `map(ham, 980, 320, 0, 100)` ile ters ölçekli okuma doğrudan **`%0–%100`** nem oranına çevrilir.

> **⚠️ Elektroliz ve Korozyon Uyarısı:** Sensörün iki açık metal bacağı sürekli ıslak toprakta gerilim altında kalırsa oksitlenir. Deneyden sonra probları peçeteyle kurulayın; kalıcı saksı projelerinde toprağa **yalnızca metal uçları** batırın (üstteki elektronik bileşenleri kuru tutun!).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kendi saksı toprağınız için havadaki ve sulu bardaktaki gerçek değerleri Seri Monitör'den okuyup `KURU_DEGER` ve `ISLAK_DEGER` sabitlerini kalibre edin.
2. **Orta:** Kuru/İyi/Islak eşiklerini (`30`, `65`) kaktüs (`15–40`) veya fesleğen (`45–75`) gibi farklı bitkilere göre butonla seçilebilir yapın!
3. **Zor:** Ders 18'e gelince `Sokak Lambası` yerine **Röle Bulutcuk** bağlayıp mini su pompasıyla otomatik sulama yapın (Final projesinde hazır!).

## 🔍 Kodun Adım Adım Açıklaması

- `nemOkuYuzde(&hamDeger)`: Hem kalibrasyon için ham ADC'yi hem de yüzdeyi tek fonksiyonda **işaretçi (pointer)** ile döndürür.
- `yuzde < 30` durumunda `SULA!` mesajı, üzgün yüz, kırmızı halka, yanıp sönen lamba ve seyrek (4 sn'de bir) buzzer uyarısı devreye girer.
- `yuzde` arttıkça alt kısımdaki çubuk grafik genişler.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-11-toprak-nem-akilli-saksi.ino](ders-11-toprak-nem-akilli-saksi.ino)

```cpp
/**
 * Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi
 *
 * Saksı toprağındaki nem oranını ölçer (%0 = kuru, %100 = ıslak):
 *  - Nokia 5110 ekranda bitki durumu, nem yüzdesi, bar grafik ve
 *    duygusal yüz ifadesi (mutlu / nötr / susuz!) çizer.
 *  - Rengarenk Bulutcuk:
 *      < %30 (Kuru)  : Kırmızı + Sokak Lambası yanıp söner + kısa bip
 *      %30–%65 (İyi) : Yeşil
 *      > %65 (Islak) : Mavi
 *
 * ÖNEMLİ BAKIM UYARISI:
 * Sürekli toprakta bırakılan metal problar elektroliz nedeniyle oksitlenir.
 * Ölçüm aralıklarını uzun tutun ve deney sonrası probları kurulayın!
 *
 * Bağlantılar:
 *  - Toprak Nem Bulutcuk    -> Port B (Mavi, A6)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı, D5~)
 *  - Rengarenk Bulutcuk     -> Port E (Mor,  D6)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_TOPRAK      = A6; // Port B (A6)
constexpr uint8_t PIN_SOKAK_LAMBA = 5;  // Port D (D5~)
constexpr uint8_t PIN_RENGARENK   = 6;  // Port E (D6)
constexpr uint8_t PIN_BUZZER      = 2;

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

// KALİBRASYON DEĞERLERİ:
// Çoğu dirençsel sensörde HAVADA (tam kuru) değer ~900-1023,
// ISLAK toprakta/suda değer ~250-450 civarındadır.
// Seri Monitör'de kendi ölçümlerinizi görüp gerekirse güncelleyin!
constexpr int KURU_DEGER  = 980;
constexpr int ISLAK_DEGER = 320;

unsigned long sonUyariMs = 0;

int nemOkuYuzde(int* hamOut) {
  long toplam = 0;
  for (int i = 0; i < 10; i++) {
    toplam += analogRead(PIN_TOPRAK);
    delay(4);
  }
  int ham = (int)(toplam / 10);
  *hamOut = ham;
  return constrain(map(ham, KURU_DEGER, ISLAK_DEGER, 0, 100), 0, 100);
}

// Yüz ifadesi çizici (merkez cx, cy)
void yuzCiz(int cx, int cy, int ruhHali) {
  ekran.drawCircle(cx, cy, 11, BLACK);
  ekran.fillCircle(cx - 4, cy - 3, 1, BLACK);
  ekran.fillCircle(cx + 4, cy - 3, 1, BLACK);

  if (ruhHali == 1) {
    // Mutlu (gülücük)
    ekran.drawLine(cx - 4, cy + 3, cx - 2, cy + 5, BLACK);
    ekran.drawLine(cx - 2, cy + 5, cx + 2, cy + 5, BLACK);
    ekran.drawLine(cx + 2, cy + 5, cx + 4, cy + 3, BLACK);
  } else if (ruhHali == 0) {
    // Düz ağız
    ekran.drawFastHLine(cx - 4, cy + 4, 9, BLACK);
  } else {
    // Susamış / üzgün
    ekran.drawLine(cx - 4, cy + 6, cx - 2, cy + 4, BLACK);
    ekran.drawLine(cx - 2, cy + 4, cx + 2, cy + 4, BLACK);
    ekran.drawLine(cx + 2, cy + 4, cx + 4, cy + 6, BLACK);
  }
}

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) {
  uint32_t renk = halka.Color(r, g, b);
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);
  halka.show();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);

  halka.begin();
  halka.setBrightness(35);

  Serial.println(F("Ders 11: Akilli Bitki Takip Sistemi hazir!"));
}

void loop() {
  int hamDeger = 0;
  int nemYuzde = nemOkuYuzde(&hamDeger);

  int ruhHali = 1;
  const char* mesaj = "IYI";

  if (nemYuzde < 30) {
    ruhHali = -1;
    mesaj = "SULA!";
    halkaRenk(255, 0, 0);
    // Dikkat çekici yanıp sönen uyarı ışığı + seyrek bip
    digitalWrite(PIN_SOKAK_LAMBA, ((millis() / 500) % 2 == 0) ? HIGH : LOW);
    if (millis() - sonUyariMs >= 4000) {
      sonUyariMs = millis();
      tone(PIN_BUZZER, 700, 100);
    }
  } else if (nemYuzde <= 65) {
    ruhHali = 1;
    mesaj = "MUTLU";
    halkaRenk(0, 220, 40);
    digitalWrite(PIN_SOKAK_LAMBA, LOW);
  } else {
    ruhHali = 0;
    mesaj = "ISLAK";
    halkaRenk(0, 100, 255);
    digitalWrite(PIN_SOKAK_LAMBA, LOW);
  }

  // LCD ekran çizimi
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("AKILLI SAKSI"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  yuzCiz(15, 25, ruhHali);

  ekran.setTextSize(2);
  ekran.setCursor(32, 14);
  ekran.print(nemYuzde);
  ekran.setTextSize(1);
  ekran.print(F("%"));

  ekran.setCursor(34, 31);
  ekran.print(mesaj);

  // Alt bar grafik
  int barW = map(nemYuzde, 0, 100, 0, 80);
  ekran.drawRect(0, 41, 84, 7, BLACK);
  ekran.fillRect(2, 43, barW, 3, BLACK);
  ekran.display();

  Serial.print(F("Ham="));
  Serial.print(hamDeger);
  Serial.print(F(" | Nem=%"));
  Serial.print(nemYuzde);
  Serial.print(F(" | Durum="));
  Serial.println(mesaj);

  delay(500);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 11: Akilli Bitki Takip Sistemi hazir!
Ham=980 | Nem=%0 | Durum=SULA!
Ham=540 | Nem=%66 | Durum=ISLAK
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Farklı toprak türlerinde `KURU_DEGER` ve `ISLAK_DEGER` değişir; saksınız için mutlaka kalibre edin.
- Elektroliz nedeniyle sensörü deney sonrası kurulayın ve elektronik üst kısmı ıslatmayın!

---

[⬅️ Ders 10](../ders-10-sicaklik-lm35-termometre/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 12 ➡️](../ders-12-sivi-algilayici-su-seviye/README.md)
