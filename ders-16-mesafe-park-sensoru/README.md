# Ders 16 — Mesafe Bulutcuk (HC-SR04) ile Akıllı Park Sensörü

[⬅️ Ders 15](../ders-15-joystick-ve-mini-oyun/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 17 ➡️](../ders-17-motor-servo-ve-fan/README.md)

## 🎯 Dersin Amacı
**HC-SR04 ultrasonik mesafe sensörünün** ses hızı fiziğini, `pulseIn()` **zaman aşımı (timeout)** kullanımını ve **medyan filtresi** ile hatalı ölçümleri temizlemeyi öğrenmek.

## 🧩 Kullanılan Modüller
- **Mesafe Bulutcuk (HC-SR04)**
- **Trafik Lambası Bulutcuk** (3× adreslenebilir LED)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Dahili Buzzer (`D2`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pinleri |
| --- | --- | --- |
| **Mesafe Bulutcuk (HC-SR04)** | **Port C (Kırmızı)** | **`TRIG = A4`, `ECHO = A5`** |
| **Trafik Lambası Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
1. `TRIG` pinine **10 µs** darbe gönderilir; sensör 40 kHz ultrasonik ses dalgası yayar.
2. Dalga bir engele çarpıp geri döndüğünde `ECHO` pininden gidiş-dönüş süresi (`µs`) okunur.
3. `mesafe_cm = sure_us × 0.0343 / 2` (havada ses hızı ≈ 343 m/s).
4. **Neden Medyan Filtresi?** Ortalama filtresi tek bir `999 cm` gürültü okumasından çok etkilenir; 3 ölçümün **ortancası (medyan)** sıçramaları tamamen yok eder!

## ⚠️ Sık Yapılan Hatalar
- **Hep `---` veya `0 cm`:** `TRIG` ve `ECHO` pinlerini koda `A5 ↔ A4` yer değiştirerek deneyin.
- Yumuşak kumaş/yün gibi yüzeyler ses dalgalarını soğurur; test için elinizi veya düz bir kitabı kullanın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Park uyarı mesafelerini (`10, 20, 40 cm`) kendi garaj maketinize göre yeniden ayarlayın.
2. **Orta:** Mesafe `15 cm`'den küçük olduğunda ekrana büyük harflerle ters renk **`DUR!`** uyarı kutusu çizin.
3. **Zor:** Ders 17'den sonra **SG90 Servo Motor** ekleyip araç `20 cm`'ye yaklaşınca otomatik açılan otopark bariyeri yapın!

## 🔍 Kodun Adım Adım Açıklaması

- `pulseIn(PIN_ECHO, HIGH, 30000UL)`: `30 ms` zaman aşımı donmayı önler; `< 116 µs` (`< 2 cm`) geçersiz yankıları eler.
- `mesafeOkuMedyanCm()`: 3 ardışık ölçümün ortancasını (medyan) alarak gürültüyü bastırır.
- Mesafe küçüldükçe bip aralığı kısalır (`420 ms → 160 ms → sürekli`) ve alt yaklaşım çubuğu dolar.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-16-mesafe-park-sensoru.ino](ders-16-mesafe-park-sensoru.ino)

```cpp
/**
 * Ders 16 — Mesafe Bulutcuk (HC-SR04) ile Akıllı Park Sensörü
 *
 * HC-SR04 ultrasonik sensörü kullanarak mesafeyi cm cinsinden ölçer.
 * Hatalı yankıları elemek için 3 ölçümlük MEDYAN FİLTRESİ ve
 * donmayı önlemek için 30 ms pulseIn() zaman aşımı kullanır!
 *
 * Tepkiler:
 *  > 40 cm    : Güvenli (Trafik: Yeşil, sessiz)
 *  20 - 40 cm : Dikkat  (Trafik: Sarı, yavaş bip)
 *  10 - 20 cm : Yakın   (Trafik: Sarı + Kırmızı, hızlı bip)
 *  <= 10 cm   : DUR!    (Trafik: Kırmızı, kesintisiz uyarı)
 *
 * Bağlantılar:
 *  - Mesafe Bulutcuk (HC-SR04) -> Port C (Kırmızı: A4, A5)
 *    NOT: Modül ters pin dizilimiyle hep 0 cm gösterirse TRIG/ECHO değerlerini
 *    A4 <-> A5 yer değiştirin!
 *  - Trafik Lambası Bulutcuk   -> Port E (Mor, D6)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Adafruit_NeoPixel.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_TRIG   = A4; // Port C (Kırmızı)
constexpr uint8_t PIN_ECHO   = A5; // Port C (Kırmızı)
constexpr uint8_t PIN_TRAFIK = 6;  // Port E (Mor, D6)
constexpr uint8_t PIN_BUZZER = 2;

Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800);

// 30 ms zaman aşımı (~500 cm maksimum menzil, donmayı önler)
constexpr unsigned long TIMEOUT_US = 30000UL;
unsigned long sonBipMs = 0;

int tekMesafeOkuCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long sureUs = pulseIn(PIN_ECHO, HIGH, TIMEOUT_US);
  // HC-SR04 alt sınırı ~2 cm (~116 µs); 0 = zaman aşımı / yankı yok
  if (sureUs < 116UL) {
    return 999; // Menzil dışı / geçersiz yankı
  }
  // Ses hızı ≈ 343 m/s = 0.0343 cm/µs; gidiş-dönüş olduğu için / 2
  return (int)(sureUs * 0.0343f / 2.0f);
}

// 3 ölçümün medyanını (ortanca) alarak anlık sıçramaları temizle
int mesafeOkuMedyanCm() {
  int a = tekMesafeOkuCm(); delay(15);
  int b = tekMesafeOkuCm(); delay(15);
  int c = tekMesafeOkuCm();

  if ((a <= b && b <= c) || (c <= b && b <= a)) return b;
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a;
  return c;
}

void trafikGoster(bool krm, bool sri, bool ysl) {
  trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0);
  trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0);
  trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0);
  trafik.show();
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);

  trafik.begin();
  trafik.setBrightness(55);

  Serial.println(F("Ders 16: Ultrasonik Park Sensoru hazir!"));
}

void loop() {
  int cm = mesafeOkuMedyanCm();
  unsigned long simdi = millis();
  const char* durum = "GUVENLI";

  if (cm <= 10) {
    durum = "DUR!";
    trafikGoster(true, false, false);
    tone(PIN_BUZZER, 1600); // Sürekli uyarı
  } else if (cm <= 20) {
    durum = "COK YAKIN";
    trafikGoster(true, true, false);
    if (simdi - sonBipMs >= 160) {
      sonBipMs = simdi;
      tone(PIN_BUZZER, 1300, 70);
    }
  } else if (cm <= 40) {
    durum = "DIKKAT";
    trafikGoster(false, true, false);
    if (simdi - sonBipMs >= 420) {
      sonBipMs = simdi;
      tone(PIN_BUZZER, 1000, 80);
    }
  } else {
    durum = (cm >= 900) ? "MENZIL DISI" : "GUVENLI";
    trafikGoster(false, false, true);
    noTone(PIN_BUZZER);
  }

  // Nokia 5110 ekran arayüzü
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("PARK SENSORU"));
  ekran.drawFastHLine(0, 9, 84, BLACK);

  ekran.setTextSize(2);
  ekran.setCursor(6, 13);
  if (cm >= 900) {
    ekran.print(F("---"));
  } else {
    ekran.print(cm);
    ekran.setTextSize(1);
    ekran.print(F(" cm"));
  }

  ekran.setTextSize(1);
  ekran.setCursor(0, 31);
  ekran.print(durum);

  // Yaklaşım çubuğu (yaklaştıkça dolar!)
  int barW = (cm >= 900) ? 0 : constrain(map(cm, 60, 5, 0, 80), 0, 80);
  ekran.drawRect(0, 41, 84, 7, BLACK);
  ekran.fillRect(2, 43, barW, 3, BLACK);
  ekran.display();

  Serial.print(F("Mesafe: "));
  Serial.print(cm);
  Serial.print(F(" cm | "));
  Serial.println(durum);

  delay(60);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 16: Ultrasonik Park Sensoru hazir!
Mesafe: 48 cm | GUVENLI
Mesafe: 27 cm | DIKKAT
Mesafe: 9 cm | DUR!
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Hep `---` veya `0 cm` görürseniz `PIN_TRIG` ve `PIN_ECHO` değerlerini **`A5 ↔ A4`** yer değiştirin.
- Keskin açılı veya kumaş yüzeyler ultrasonik yankıyı zayıflatır.

---

[⬅️ Ders 15](../ders-15-joystick-ve-mini-oyun/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 17 ➡️](../ders-17-motor-servo-ve-fan/README.md)
