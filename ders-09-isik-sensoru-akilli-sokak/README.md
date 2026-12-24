# Ders 09 — Işık Bulutcuk (LDR) ile Otomatik Akıllı Sokak Lambası

[⬅️ Ders 08](../ders-08-potansiyometre-ve-pwm/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 10 ➡️](../ders-10-sicaklik-lm35-termometre/README.md)

## 🎯 Dersin Amacı
**LDR (Işık Bağımlı Direnç)** sensörünü okumayı, **histerezis (Schmitt Trigger)** ile kararsız eşik geçişlerini önlemeyi ve ters orantılı PWM aydınlatma kontrolünü öğrenmek.

## 🧩 Kullanılan Modüller
- **Işık Bulutcuk (LDR)**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Işık Bulutcuk (LDR)** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı: Neden Histerezis?
Tek bir eşik (`450`) kullansaydık akşam üzeri ışık `449 ↔ 451` oynadığında sokak lambası **sürekli açılıp kapanarak titrerdi**.
- Çift eşik (`ESIK_KARANLIK = 380`, `ESIK_AYDINLIK = 520`) arasında bir **ölü bant (140 birim)** bırakarak lambanın kararlı çalışmasını sağlarız!

## ⚠️ Sık Yapılan Hatalar
- Sensörün üzerini kapattığınızda Seri Monitör'deki `Ham` değer **düşmek yerine yükseliyorsa** `KARANLIKTA_DUSUK` sabitini `false` yapın.
- Oda ışığı ile el gölgesi arasındaki gerçek değerleri görüp `ESIK_KARANLIK` ve `ESIK_AYDINLIK` değerlerini kalibre edin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Gündüz modunda `Rengarenk Bulutcuk` tamamen sönsün, yalnızca gece yansın.
2. **Orta:** Gece moduna **ilk geçildiği anda** 150 ms'lik yumuşak bir geçişle lambayı yakın.
3. **Zor:** Telefon fenerini sensöre tutup çektiğinizde saniyedeki flaş sayısını sayan bir **ışık sinyali sayacı** yapın.

## 🔍 Kodun Adım Adım Açıklaması

- `isikOkuOrtalama()`: 8 ölçümün ortalamasını alarak ani gölge/gürültü sıçramalarını yumuşatır.
- `ESIK_KARANLIK (380)` ve `ESIK_AYDINLIK (520)`: Çift eşikli **histerezis** bandı alacakaranlıkta titremeyi tamamen önler.
- `geceModu` aktifken ortam karardıkça `lambaPwm` `60 → 255` arasında ters orantılı artar.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-09-isik-sensoru-akilli-sokak.ino](ders-09-isik-sensoru-akilli-sokak.ino)

```cpp
/**
 * Ders 09 — Işık Bulutcuk (LDR) ile Otomatik Akıllı Sokak Lambası
 *
 * Ortam aydınlığını LDR (Işık Bulutcuk) ile ölçer:
 *  - Histerezis (Schmitt Trigger) sayesinde alacakaranlıkta lambanın
 *    titreyerek yanıp sönmesini engeller!
 *  - Karanlık çöktükçe Sokak Lambası PWM ile yumuşakça parlar.
 *  - Rengarenk Bulutcuk ortam durumunu renkli gösterir:
 *      Aydınlık -> Turkuaz/Mavi (gündüz)
 *      Alacakaranlık -> Kehribar
 *      Karanlık -> Sıcak beyaz / sarı
 *
 * Bağlantılar:
 *  - Işık Bulutcuk          -> Port B (Mavi, A6)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı, D5~ PWM)
 *  - Rengarenk Bulutcuk     -> Port E (Mor,  D6)
 */

#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_LDR         = A6; // Port B (A6 - analog)
constexpr uint8_t PIN_SOKAK_LAMBA = 5;  // Port D (D5~ PWM)
constexpr uint8_t PIN_RENGARENK   = 6;  // Port E (D6)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);

// KALİBRASYON: Seri Monitör'de oda ışığı ve elinizle kapattığınız değerlere bakın!
// Bazı LDR modüllerinde karanlıkta değer DÜŞER, bazılarında YÜKSELİR.
constexpr bool KARANLIKTA_DUSUK = true;
constexpr int ESIK_KARANLIK     = 380; // Bunun altına inince lamba AÇILIR
constexpr int ESIK_AYDINLIK     = 520; // Bunun üstüne çıkınca lamba KAPANIR (histerezis!)

bool geceModu = false;

int isikOkuOrtalama() {
  long toplam = 0;
  for (int i = 0; i < 8; i++) {
    toplam += analogRead(PIN_LDR);
    delay(4);
  }
  return (int)(toplam / 8);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  halka.begin();
  halka.setBrightness(35);

  Serial.println(F("Ders 09: Akilli Sokak Lambasi (LDR + Histerezis)"));
  Serial.println(F("Sensorun uzerini elinizle kapatip test edin."));
}

void loop() {
  int ham = isikOkuOrtalama();
  // Modül yönüne göre normalize: 0 = zifiri karanlık, 1023 = çok aydınlık
  int aydinlik = KARANLIKTA_DUSUK ? ham : (1023 - ham);

  // Histerezisli gece/gündüz kararı
  if (!geceModu && aydinlik < ESIK_KARANLIK) {
    geceModu = true;
  } else if (geceModu && aydinlik > ESIK_AYDINLIK) {
    geceModu = false;
  }

  int lambaPwm = 0;
  uint32_t halkaRenk;

  if (geceModu) {
    // Karanlık arttıkça parlaklık artar (ters orantı)
    lambaPwm = constrain(map(aydinlik, 50, ESIK_AYDINLIK, 255, 60), 60, 255);
    halkaRenk = halka.Color(255, 190, 80); // Sıcak gece ışığı
  } else {
    lambaPwm = 0;
    halkaRenk = halka.Color(0, 140, 220);  // Gündüz göstergesi
  }

  analogWrite(PIN_SOKAK_LAMBA, lambaPwm);
  for (uint8_t i = 0; i < 4; i++) {
    halka.setPixelColor(i, halkaRenk);
  }
  halka.show();

  Serial.print(F("Ham="));
  Serial.print(ham);
  Serial.print(F(" | Aydinlik="));
  Serial.print(aydinlik);
  Serial.print(F(" | Mod="));
  Serial.print(geceModu ? F("GECE ") : F("GUNDUZ"));
  Serial.print(F(" | PWM="));
  Serial.println(lambaPwm);

  delay(200);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 09: Akilli Sokak Lambasi (LDR + Histerezis)
Ham=642 | Aydinlik=642 | Mod=GUNDUZ | PWM=0
Ham=215 | Aydinlik=215 | Mod=GECE  | PWM=200
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Elinizle kapattığınızda `Ham` değer artıyorsa `KARANLIKTA_DUSUK = false` yapın.
- Sınıf/oda ışığınıza göre eşikleri **Kalibrasyon Aracı** ile yeniden belirleyebilirsiniz.

---

[⬅️ Ders 08](../ders-08-potansiyometre-ve-pwm/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 10 ➡️](../ders-10-sicaklik-lm35-termometre/README.md)
