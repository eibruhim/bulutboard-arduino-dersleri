# Ders 17 — Motor Bulutcuk: SG90 Mini Servo ve 5V Mini Fan Kontrolü

[⬅️ Ders 16](../ders-16-mesafe-park-sensoru/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 18 ➡️](../ders-18-role-ve-guvenli-anahtarlama/README.md)

## 🎯 Dersin Amacı
**Motor Bulutcuk** üzerindeki **SG90 Mini Servo Motor** (`Servo.h`, `Timer1`) ve **5V Mini Fan** (PWM hız kontrolü) çıkışlarını tek projede öğrenmek ve sensör verisiyle otomatik aktüatör kontrolü yapmak.

## 🧩 Kullanılan Modüller
- **Motor Bulutcuk**
- **SG90 Mini Servo Motor** (3-pin çıkış)
- **5V Mini Fan** (2-pin beyaz JST çıkış)
- **Potansiyometre Bulutcuk (`POT`)**
- **Sıcaklık Bulutcuk (`LM35`)**
- **Nokia 5110 LCD** (dahili, `D8–D12`) ve **Sarı Buton (`A3`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Motor Bulutcuk** (SG90 Servo / 5V Fan) | **Port E (Mor)** | `D6~` (PWM / Servo) |
| **POT Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sıcaklık Bulutcuk (LM35)** | **Port D (Sarı)** | `A7` |

**SG90 Kablo Sırası (Motor Bulutcuk PCB baskısı):**
- **Kahverengi** → `GND`
- **Kırmızı** → `5V`
- **Sarı / Turuncu** → `SİNYAL`

## 💡 Önemli Teknik Notlar
1. **Neden `detach()` çağırıyoruz?** `Servo.h` bir pine bağlandığında (`attach`) o pin üzerinde `Timer1` kesmesiyle 50 Hz darbe üretir. Fan moduna geçince **`detach()`** ile `D6` pinini serbest bırakıp `analogWrite()` PWM'e döneriz!
2. **Kalkış Torku (Fan PWM 110):** DC fanlar düşük PWM'de (`< 90`) dönmeyip sadece vızıldar. Bu yüzden fan çalışırken minimum `110/255` uyguladık.
3. **Güç Uyarısı:** Fan ve servo yüksek ani akım çekebilir; hareket sırasında kart resetlenirse **harici 9 V adaptör/pil beslemesi** bağlayın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `FAN_BASLANGIC_C` eşiğini odanızın sıcaklığına göre ayarlayın (elinizi LM35'e tutunca fan çalışsın!).
2. **Orta:** Yeşil (`A0`) ve Mavi (`A1`) butonlarla servoyu anında `0°` (KAPALI) ve `90°` (AÇIK) konumuna getiren **bariyer tuşları** ekleyin.
3. **Zor:** Ders 16'daki `Mesafe Bulutcuk` ile birleştirip araç yaklaşınca açılan, 3 saniye sonra kapanan **otomatik garaj kapısı** yapın!

## 🔍 Kodun Adım Adım Açıklaması

- `moduUygula(yeniFanModu)`: Fan moduna geçerken `bariyerServo.detach()` ile `Timer1`'i serbest bırakır, servo moduna geçerken `analogWrite(PIN_MOTOR, 0)` ile PWM'i kapatır.
- **Histerezisli fan kontrolü:** `>= 27.0 °C`'de kalkış torku için minimum `PWM 110` ile açılır, `<= 25.0 °C`'de durur (titreme yok!).

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-17-motor-servo-ve-fan.ino](ders-17-motor-servo-ve-fan.ino)

```cpp
/**
 * Ders 17 — Motor Bulutcuk: SG90 Mini Servo Motor ve 5V Mini Fan Kontrolü
 *
 * Motor Bulutcuk üzerinde iki çıkış bulunur:
 *  - 3-pin Servo çıkışı -> SG90 Mini Servo (KAHVE=GND, KIRMIZI=5V, SARI=SİNYAL)
 *  - 2-pin JST Fan çıkışı -> 5V Mini Fan (+ / -)
 *
 * Bu ders iki ayrı kontrol modunu tek bir programda sunar.
 * Sarı Buton (A3) ile modlar arasında geçiş yapabilirsiniz:
 *   MOD 0 (SERVO BARİYER): Potansiyometre (Port B -> A6) açıyı 0°-180° ayarlar.
 *   MOD 1 (AKILLI FAN)   : Sıcaklık (LM35, Port D -> A7) 27°C üstünde fanı hızlandırır!
 *
 * Bağlantılar:
 *  - Motor Bulutcuk (Servo veya Fan takılı) -> Port E (Mor, D6)
 *  - Potansiyometre Bulutcuk (POT)          -> Port B (Mavi, A6)
 *  - Sıcaklık Bulutcuk (LM35)               -> Port D (Sarı, A7)
 *
 * NOT: Aynı anda hem Servo hem Fan sürecekseniz Motor Bulutcuk'un fiziksel
 *      tasarımında iki çıkış ayrı ayrı test edilir; mod geçişinde ilgili
 *      aktüatörü güvenli şekilde devre dışı bırakırız.
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <Servo.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);
Servo bariyerServo;

constexpr uint8_t PIN_MOTOR   = 6;  // Port E (Mor, D6~ PWM & Servo)
constexpr uint8_t PIN_POT     = A6; // Port B (A6)
constexpr uint8_t PIN_LM35    = A7; // Port D (A7)
constexpr uint8_t PIN_MOD_BTN = A3; // Sarı buton: Servo <-> Fan modu

constexpr float FAN_DURMA_C     = 25.0f; // Histerezis alt eşiği (fanın titremesini önler)
constexpr float FAN_BASLANGIC_C = 27.0f;
constexpr float FAN_TAM_HIZ_C   = 35.0f;

bool fanModu = false;
bool fanCalisiyor = false;
unsigned long sonBtnMs = 0;

float sicaklikOkuC() {
  long toplam = 0;
  (void)analogRead(PIN_LM35);
  for (int i = 0; i < 16; i++) {
    toplam += analogRead(PIN_LM35);
    delay(2);
  }
  return ((toplam / 16.0f) * 5000.0f / 1024.0f) / 10.0f;
}

void moduUygula(bool yeniFanModu) {
  fanModu = yeniFanModu;
  if (fanModu) {
    // Servo Timer1 kontrolünü bırak, D6'yı PWM fan çıkışı yap
    if (bariyerServo.attached()) {
      bariyerServo.detach();
    }
    pinMode(PIN_MOTOR, OUTPUT);
    analogWrite(PIN_MOTOR, 0);
    Serial.println(F(">> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)"));
  } else {
    analogWrite(PIN_MOTOR, 0);
    bariyerServo.attach(PIN_MOTOR);
    bariyerServo.write(90);
    Serial.println(F(">> MOD: SG90 SERVO (POT -> Aci)"));
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_MOD_BTN, INPUT_PULLUP);

  ekran.begin();
  ekran.setContrast(55);

  moduUygula(false);
  Serial.println(F("Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!"));
  Serial.println(F("SARI buton (A3) ile SERVO <-> FAN gecisi yapin."));
}

void loop() {
  if (digitalRead(PIN_MOD_BTN) == LOW && (millis() - sonBtnMs >= 300)) {
    sonBtnMs = millis();
    moduUygula(!fanModu);
  }

  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);

  if (!fanModu) {
    // --- MOD 0: SG90 SERVO KONTROLÜ ---
    int pot = analogRead(PIN_POT);
    int aci = map(pot, 0, 1023, 0, 180);
    bariyerServo.write(aci);

    ekran.print(F("SERVO MODU"));
    ekran.drawFastHLine(0, 9, 84, BLACK);
    ekran.setTextSize(2);
    ekran.setCursor(16, 14);
    ekran.print(aci);
    ekran.setTextSize(1);
    ekran.print(F(" der"));

    int barW = map(aci, 0, 180, 0, 80);
    ekran.drawRect(0, 32, 84, 6, BLACK);
    ekran.fillRect(2, 34, barW, 2, BLACK);
    ekran.setCursor(0, 40);
    ekran.print(F("SARI: FAN MOD"));

    Serial.print(F("POT=")); Serial.print(pot);
    Serial.print(F(" | Aci=")); Serial.println(aci);
  } else {
    // --- MOD 1: SICAKLIĞA BAĞLI 5V MİNİ FAN ---
    float c = sicaklikOkuC();
    int fanPwm = 0;

    // Histerezis: 27°C üstünde açılır, 25°C altına inince durur (titremeyi önler!)
    if (!fanCalisiyor && c >= FAN_BASLANGIC_C) {
      fanCalisiyor = true;
    } else if (fanCalisiyor && c <= FAN_DURMA_C) {
      fanCalisiyor = false;
    }

    if (fanCalisiyor) {
      // Fanın kalkış torku için en az PWM 110 uygula
      fanPwm = constrain(
        map((int)(c * 10), (int)(FAN_DURMA_C * 10), (int)(FAN_TAM_HIZ_C * 10), 110, 255),
        110, 255
      );
    }
    analogWrite(PIN_MOTOR, fanPwm);
    int hizYuzde = (fanPwm == 0) ? 0 : map(fanPwm, 0, 255, 0, 100);

    ekran.print(F("AKILLI FAN"));
    ekran.drawFastHLine(0, 9, 84, BLACK);
    ekran.setTextSize(2);
    ekran.setCursor(6, 13);
    ekran.print(c, 1);
    ekran.setTextSize(1);
    ekran.print(F("C"));

    ekran.setCursor(0, 31);
    ekran.print(F("Fan: %"));
    ekran.print(hizYuzde);
    ekran.print(fanPwm > 0 ? F(" ACIK") : F(" DURDU"));

    ekran.setCursor(0, 40);
    ekran.print(F("SARI: SERVO"));

    Serial.print(F("Sicaklik=")); Serial.print(c, 1);
    Serial.print(F("C | Fan PWM=")); Serial.println(fanPwm);
  }

  ekran.display();
  delay(80);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!
SARI buton (A3) ile SERVO <-> FAN gecisi yapin.
>> MOD: SG90 SERVO (POT -> Aci)
POT=512 | Aci=90
>> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)
Sicaklik=28.4C | Fan PWM=171
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- SG90 kablosunu ters takmayın (**Kahverengi = GND**, **Kırmızı = 5V**, **Sarı = SİNYAL**).
- Servo hareket ederken kart resetlenirse harici **9 V adaptör / pil** kullanın.

---

[⬅️ Ders 16](../ders-16-mesafe-park-sensoru/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 18 ➡️](../ders-18-role-ve-guvenli-anahtarlama/README.md)
