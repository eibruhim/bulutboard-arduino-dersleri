# Ders 13 — Mikrofon Bulutcuk ile Alkışlı Lamba ve VU Metre

[⬅️ Ders 12](../ders-12-sivi-algilayici-su-seviye/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 14 ➡️](../ders-14-nokia-5110-grafik-ekran/README.md)

## 🎯 Dersin Amacı
Ses dalgasının **tepe-tepe (peak-to-peak) genlik ölçümünü**, `millis()` penceresi ile **çift alkış (double-clap) örüntü tanımayı** ve canlı **VU Metre** yapmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Mikrofon Bulutcuk**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Mikrofon Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Tek bir `analogRead(A6)` ölçümü ses dalgasının rastgele bir noktasını yakalar ve güvenilmezdir.
- Bunun yerine **40 ms** boyunca sürekli örnekleme alıp **`genlik = enBuyuk - enKucuk`** hesaplarız!
- İlk alkıştan sonra **180–850 ms** içinde ikinci bir alkış gelirse lamba açılıp kapanır; tek gürültü (kapı sesi, öksürük) lambayı yanlışlıkla tetiklemez!

## ⚠️ Sık Yapılan Hatalar
- Modül üzerindeki **mavi trimpotu** küçük bir yıldız tornavidayla yavaşça çevirerek sessiz ortamda `Genlik < 80`, alkışta `Genlik > 300` olacak şekilde ayarlayın.
- Ekrandaki dikey ince çizgi **`ALKIS_ESIGI`** değerini gösterir; çubuk bu çizgiyi geçtiğinde alkış sayılır.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** **Tek alkışla** lambayı açıp kapatan daha basit bir sürüm yazın.
2. **Orta:** **3 alkışla** `Rengarenk Bulutcuk` üzerinde gökkuşağı parti modu açın!
3. **Zor:** Mikrofonun yüksek ses ölçtüğü anları sayıp gürültülü sınıf uyarı sistemi ("Sessiz Ol!") yapın.

## 🔍 Kodun Adım Adım Açıklaması

- `sesGenligiOku()`: `40 ms` boyunca sürekli `min` ve `max` bularak sesin **tepe-tepe (peak-to-peak)** genliğini ölçer.
- `SOGUMA_MS = 160`: Tek bir alkışın oda yankısının yanlışlıkla 2. alkış sayılmasını engeller.
- `CIFT_MIN_MS (180)` – `CIFT_MAX_MS (850)` penceresinde 2 alkış gelirse `Sokak Lambası` durum değiştirir!

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-13-mikrofon-alkis-anahtari.ino](ders-13-mikrofon-alkis-anahtari.ino)

```cpp
/**
 * Ders 13 — Mikrofon Bulutcuk ile Alkışlı Lamba ve VU Metre
 *
 * Mikrofon Bulutcuk (Port B -> A6) üzerinden 40 ms penceresinde
 * tepe-tepe (peak-to-peak) ses genliği ölçer:
 *  - Nokia 5110 ekranda canlı VU metre çubuğu ve lamba durumu
 *  - Rengarenk Bulutcuk: ses şiddetine göre yeşil -> sarı -> kırmızı VU göstergesi
 *  - Çift alkış algılama: 150–700 ms içinde 2 alkış geldiğinde
 *    Sokak Lambası Bulutcuk açılır veya kapanır!
 *
 * İpucu: Modül üzerindeki mavi trimpot hassasiyet ayarı içindir.
 *
 * Bağlantılar:
 *  - Mikrofon Bulutcuk      -> Port B (Mavi, A6)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı, D5~)
 *  - Rengarenk Bulutcuk     -> Port E (Mor,  D6)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_MIKROFON    = A6; // Port B (A6)
constexpr uint8_t PIN_SOKAK_LAMBA = 5;  // Port D (D5~)
constexpr uint8_t PIN_RENGARENK   = 6;  // Port E (D6)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

// KALİBRASYON: Seri Monitör'de sessiz oda ve alkış genliğini görüp ayarlayın!
constexpr int ALKIS_ESIGI        = 260; // Tepe-tepe ses genliği eşiği
constexpr unsigned long PENCERE_MS = 40;
constexpr unsigned long SOGUMA_MS  = 160; // Tek alkış yankısını tekrar sayma
constexpr unsigned long CIFT_MIN_MS = 180;
constexpr unsigned long CIFT_MAX_MS = 850;

bool lambaAcik = false;
unsigned long sonAlkisMs = 0;
uint8_t alkisSayisi = 0;

int sesGenligiOku() {
  unsigned long baslangic = millis();
  int enKucuk = 1023;
  int enBuyuk = 0;

  while (millis() - baslangic < PENCERE_MS) {
    int ornek = analogRead(PIN_MIKROFON);
    if (ornek < enKucuk) enKucuk = ornek;
    if (ornek > enBuyuk) enBuyuk = ornek;
  }
  return enBuyuk - enKucuk;
}

void vuHalkaGoster(int genlik) {
  int yanan = constrain(map(genlik, 15, ALKIS_ESIGI * 2, 0, 4), 0, 4);
  for (uint8_t i = 0; i < 4; i++) {
    if (i < yanan) {
      if (i < 2)      halka.setPixelColor(i, halka.Color(0, 220, 40));
      else if (i == 2) halka.setPixelColor(i, halka.Color(255, 160, 0));
      else             halka.setPixelColor(i, halka.Color(255, 0, 0));
    } else {
      halka.setPixelColor(i, 0);
    }
  }
  halka.show();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  digitalWrite(PIN_SOKAK_LAMBA, LOW);

  ekran.begin();
  ekran.setContrast(55);

  halka.begin();
  halka.setBrightness(40);
  halka.clear();
  halka.show();

  Serial.println(F("Ders 13: Alkisli Lamba ve VU Metre hazir!"));
  Serial.println(F("Cift alkis ile Sokak Lambasi acilir/kapanir."));
}

void loop() {
  int genlik = sesGenligiOku();
  unsigned long simdi = millis();

  // Alkış algılama (soğuma süresi dahil)
  if (genlik >= ALKIS_ESIGI && (simdi - sonAlkisMs) > SOGUMA_MS) {
    unsigned long fark = simdi - sonAlkisMs;
    sonAlkisMs = simdi;

    if (alkisSayisi == 1 && fark >= CIFT_MIN_MS && fark <= CIFT_MAX_MS) {
      // Çift alkış yakalandı!
      lambaAcik = !lambaAcik;
      digitalWrite(PIN_SOKAK_LAMBA, lambaAcik ? HIGH : LOW);
      alkisSayisi = 0;
      Serial.println(lambaAcik ? F(">> CIFT ALKIS: LAMBA ACILDI!") : F(">> CIFT ALKIS: LAMBA KAPANDI!"));
    } else {
      alkisSayisi = 1;
      Serial.print(F("1. alkis (genlik="));
      Serial.print(genlik);
      Serial.println(')');
    }
  }

  // Zaman penceresi dolduysa tek alkışı sıfırla
  if (alkisSayisi == 1 && (simdi - sonAlkisMs) > CIFT_MAX_MS) {
    alkisSayisi = 0;
  }

  // Canlı VU göstergeleri
  vuHalkaGoster(genlik);

  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("SES / VU METRE"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  int barW = constrain(map(genlik, 0, ALKIS_ESIGI * 2, 0, 80), 0, 80);
  ekran.drawRect(0, 14, 84, 11, BLACK);
  ekran.fillRect(2, 16, barW, 7, BLACK);

  // Eşik çizgisi
  int esikX = map(ALKIS_ESIGI, 0, ALKIS_ESIGI * 2, 2, 82);
  ekran.drawFastVLine(esikX, 12, 15, BLACK);

  ekran.setCursor(0, 29);
  ekran.print(F("Genlik: "));
  ekran.print(genlik);

  ekran.setCursor(0, 39);
  ekran.print(F("Lamba: "));
  ekran.print(lambaAcik ? F("ACIK") : F("KAPALI"));
  ekran.display();

  Serial.print(F("Genlik="));
  Serial.println(genlik);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 13: Alkisli Lamba ve VU Metre hazir!
Cift alkis ile Sokak Lambasi acilir/kapanir.
1. alkis (genlik=410)
>> CIFT ALKIS: LAMBA ACILDI!
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Alkış hiç algılanmıyorsa modül üzerindeki **mavi trimpotu** çevirin veya `ALKIS_ESIGI`'ni düşürün (`180`).
- Sürekli tetikleniyorsa eşiği yükseltin (`360`).

---

[⬅️ Ders 12](../ders-12-sivi-algilayici-su-seviye/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 14 ➡️](../ders-14-nokia-5110-grafik-ekran/README.md)
