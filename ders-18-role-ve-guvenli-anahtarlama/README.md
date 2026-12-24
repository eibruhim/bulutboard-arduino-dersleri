# Ders 18 — Röle Bulutcuk ile Düşük Voltajlı Otomasyon ve Güvenlik

[⬅️ Ders 17](../ders-17-motor-servo-ve-fan/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 19 ➡️](../ders-19-bluetooth-uzaktan-kontrol/README.md)

## 🎯 Dersin Amacı
**Elektromekanik röle** çalışma prensibini (`COM` / `NO` kontakları), **aktif-HIGH / aktif-LOW** mantığını, **3 modlu otomasyonu** (manuel / ışığa duyarlı / zamanlayıcı) ve **elektrik güvenliği kurallarını** öğrenmek.

## 🧩 Kullanılan Modüller
- **Röle Bulutcuk** (5 V tek kanallı röle)
- **Işık Bulutcuk (`LDR`)**
- **Dokunmatik Bulutcuk**
- **Nokia 5110 LCD** (dahili, `D8–D12`), **Sarı Buton (`A3`)**, **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Röle Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Işık Bulutcuk (LDR)** | **Port B (Mavi)** | `A6` |
| **Dokunmatik Bulutcuk** | **Port D (Sarı)** | `D5` |

### Düşük Voltajlı Örnek Yük Bağlantısı (Pilli LED / 5 V Zil)
```text
   (+) ───────[ YÜK (5V-12V) ]─────── [NO] Röle Klemensi [COM] ─────── (─)
```
> **🚨 HAYATİ GÜVENLİK UYARISI:**
> Bu eğitim setindeki tüm projeler **düşük voltajlı DC (5 V – 12 V)** içindir.
> **220 V AC priz / şebeke elektriğini yetkili gözetimi olmadan kesinlikle bağlamayın!**

## 💡 Çalışma Mantığı
- Röle, küçük bir Arduino sinyaliyle (`5 V / ~20 mA`) içindeki elektromıknatısı enerjilendirir ve mekanik bir anahtarı ("tık!" sesiyle) kapatarak daha güçlü bir devreyi izole şekilde açar.
- Röle modülünüz ters çalışıyorsa koddaki `ROLE_AKTIF_HIGH` değerini `false` yapın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `ZAMANLI_SURE_MS` değerini `30000` (30 saniye) yaparak merdiven otomatiği yapın.
2. **Orta:** **Röle** açıkken `D13` mavi LED sürekli yansın, kapalıyken saniyede 1 kez göz kırpsın.
3. **Zor:** Aynı güvenlik mantığını **Toprak Nem** sensörüyle birleştirip kuru toprakta 5 saniyelik sulama darbesi veren akıllı pompa kontrolcüsü yapın!

## 🔍 Kodun Adım Adım Açıklaması

- `roleYaz(acik)`: Durum değişmedikçe tekrar yazmaz; açılış/kapanışta farklı frekansta kısa bip üretir ve `acilmaMs`'yi günceller.
- `ZAMANLI` mod: Dokunmatik tetiklendikten **10 saniye** sonra röleyi emniyet amaçlı otomatik kapatır.
- `OTOMATIK` mod: LDR histerezisi (`380 / 520`) ile karanlıkta kararlı anahtarlama yapar.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-18-role-ve-guvenli-anahtarlama.ino](ders-18-role-ve-guvenli-anahtarlama.ino)

```cpp
/**
 * Ders 18 — Röle Bulutcuk ile Düşük Voltajlı Otomasyon ve Güvenlik
 *
 * Röle Bulutcuk üzerindeki elektromekanik anahtarı (COM / NO klemensi)
 * 3 farklı modda kontrol eder (Sarı buton A3 ile mod değiştir):
 *   MANUEL   : Dokunmatik Bulutcuk (Port D -> D5) ile aç/kapa
 *   OTOMATIK : Işık Bulutcuk (Port B -> A6) karanlık olunca röleyi aç (histerezisli!)
 *   ZAMANLI  : Röle açıldığında 10 saniye sonra kendini güvenle kapatır (emniyet!)
 *
 * GÜVENLİK UYARISI:
 * Yalnızca DÜŞÜK VOLTAJLI DC yükler (5V-12V LED şerit, mini pompa, zil, pilli lamba)
 * bağlayın. 220V AC şebeke elektriği hayati tehlike taşır!
 *
 * Bağlantılar:
 *  - Röle Bulutcuk       -> Port A (Yeşil, D4)
 *  - Işık Bulutcuk (LDR) -> Port B (Mavi,  A6)
 *  - Dokunmatik Bulutcuk -> Port D (Sarı,  D5)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_ROLE       = 4;  // Port A (Yeşil, D4)
constexpr uint8_t PIN_LDR        = A6; // Port B (Mavi,  A6)
constexpr uint8_t PIN_DOKUNMATIK = 5;  // Port D (Sarı,  D5)
constexpr uint8_t PIN_MOD_BTN    = A3; // Sarı buton
constexpr uint8_t PIN_BUZZER     = 2;

// Röle aktif-HIGH ise true, aktif-LOW (ters) ise false yapın!
constexpr bool ROLE_AKTIF_HIGH = true;

constexpr int LDR_KARANLIK = 380;
constexpr int LDR_AYDINLIK = 520;
constexpr unsigned long ZAMANLI_SURE_MS = 10000UL;

enum RoleModu { MOD_MANUEL, MOD_OTOMATIK, MOD_ZAMANLI };
RoleModu aktifMod = MOD_MANUEL;

bool roleAcik = false;
bool oncekiDokunma = false;
unsigned long acilmaMs = 0;
unsigned long sonModBtnMs = 0;

void roleYaz(bool acik) {
  if (acik == roleAcik) return;
  roleAcik = acik;
  bool seviye = ROLE_AKTIF_HIGH ? acik : !acik;
  digitalWrite(PIN_ROLE, seviye ? HIGH : LOW);
  if (acik) {
    acilmaMs = millis();
    tone(PIN_BUZZER, 900, 60);
  } else {
    tone(PIN_BUZZER, 500, 60);
  }
  Serial.println(acik ? F(">> ROLE: CEKTI (ACIK)") : F(">> ROLE: BIRAKTI (KAPALI)"));
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_ROLE, OUTPUT);
  // Başlangıçta röle kesinlikle kapalı olsun
  digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH);

  pinMode(PIN_DOKUNMATIK, INPUT);
  pinMode(PIN_MOD_BTN, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  ekran.begin();
  ekran.setContrast(55);

  Serial.println(F("Ders 18: Role Otomasyon ve Guvenlik hazir!"));
  Serial.println(F("DIKKAT: Yalnizca dusuk voltajli DC yuk baglayin!"));
}

void loop() {
  unsigned long simdi = millis();

  // Sarı buton ile mod geçişi
  if (digitalRead(PIN_MOD_BTN) == LOW && (simdi - sonModBtnMs >= 300)) {
    sonModBtnMs = simdi;
    aktifMod = (RoleModu)((aktifMod + 1) % 3);
    tone(PIN_BUZZER, 1200, 40);
  }

  // Dokunmatik kenar algılama
  bool dokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH);
  bool dokunmaTetik = (dokunma && !oncekiDokunma);
  oncekiDokunma = dokunma;

  int isik = analogRead(PIN_LDR);
  const char* modAdi = "MANUEL";

  switch (aktifMod) {
    case MOD_MANUEL:
      modAdi = "MANUEL";
      if (dokunmaTetik) roleYaz(!roleAcik);
      break;

    case MOD_OTOMATIK:
      modAdi = "OTOMATIK";
      if (!roleAcik && isik < LDR_KARANLIK)      roleYaz(true);
      else if (roleAcik && isik > LDR_AYDINLIK)  roleYaz(false);
      break;

    case MOD_ZAMANLI:
      modAdi = "ZAMANLI";
      if (dokunmaTetik) roleYaz(true); // 10 sn başlat / uzat
      if (roleAcik && (simdi - acilmaMs >= ZAMANLI_SURE_MS)) {
        roleYaz(false);
      }
      break;
  }

  // Nokia 5110 durum ekranı
  ekran.clearDisplay();
  ekran.setTextSize(1);
  ekran.setCursor(0, 0);
  ekran.print(F("ROLE: "));
  ekran.print(modAdi);
  ekran.drawFastHLine(0, 9, 84, BLACK);

  ekran.setTextSize(2);
  ekran.setCursor(10, 14);
  ekran.print(roleAcik ? F("ACIK") : F("KAPALI"));
  ekran.setTextSize(1);

  ekran.setCursor(0, 32);
  ekran.print(F("Isik ADC: "));
  ekran.print(isik);

  ekran.setCursor(0, 40);
  if (aktifMod == MOD_ZAMANLI && roleAcik) {
    unsigned long kalan = (ZAMANLI_SURE_MS - (simdi - acilmaMs)) / 1000UL;
    ekran.print(F("Kalan: "));
    ekran.print(kalan);
    ekran.print(F(" sn"));
  } else {
    ekran.print(F("SARI: MOD DEG"));
  }
  ekran.display();

  delay(80);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 18: Role Otomasyon ve Guvenlik hazir!
DIKKAT: Yalnizca dusuk voltajli DC yuk baglayin!
>> ROLE: CEKTI (ACIK)
>> ROLE: BIRAKTI (KAPALI)
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Röleniz ters çalışıyorsa `ROLE_AKTIF_HIGH = false` yapın.
- **220 V AC şebeke elektriğini kesinlikle bağlamayın!**

---

[⬅️ Ders 17](../ders-17-motor-servo-ve-fan/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 19 ➡️](../ders-19-bluetooth-uzaktan-kontrol/README.md)
