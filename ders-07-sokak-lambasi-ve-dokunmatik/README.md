# Ders 07 — Dokunmatik Bulutcuk ile Sokak Lambası ve PWM Dimmer

[⬅️ Ders 06](../ders-06-trafik-lambasi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 08 ➡️](../ders-08-potansiyometre-ve-pwm/README.md)

## 🎯 Dersin Amacı
**Kapasitif dokunmatik sensör** okuma, **kenar algılama (edge detection)** ile tek dokunuşta durum değiştirme ve **`analogWrite()` PWM** ile LED parlaklığını yumuşakça (`fade`) kontrol etmeyi öğrenmek.

## 🧩 Kullanılan Modüller
- **Dokunmatik Bulutcuk** (kapasitif sensör)
- **Sokak Lambası Bulutcuk** (3× beyaz LED sokak direği)
- **Dahili Mavi LED (`D13`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Dokunmatik Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |

> **Neden Port D (`D5`)?** Port D'nin PWM sinyali `Timer0` ile üretilir; ileride `D2` buzzer (`Timer2`) ekleseniz bile parlaklık ayarı hiç bozulmaz!

## 💡 Çalışma Mantığı
- **PWM (Darbe Genişlik Modülasyonu):** Arduino'nun `analogWrite(pin, 0..255)` fonksiyonu LED'i saniyede yüzlerce kez açıp kapatır. `130` değeri sinyalin yaklaşık `%51`'inin `5 V` olduğu anlamına gelir; insan gözü bunu **orta parlaklık** olarak algılar.
- **Yükselen Kenar Algılama (`simdi && !onceki`):** Parmağınızı sensörde 1 saniye tutarsanız 200 kez kademe atlamasını önler; yalnızca `LOW → HIGH` geçişinde **1 kez** tetiklenir.

## ⚠️ Sık Yapılan Hatalar
- Dokunmatik Bulutcuk üzerindeki metal halkaya ıslak elle veya başka bir metalle temas ettirmek yanlış tetikleme yapabilir.
- `Sokak Lambası` yerine yanlışlıkla `Rengarenk` bağlarsanız PWM çalışmaz (WS2812B veri protokolü bekler).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kademe sayısını 5'e çıkarın (`0, 25, 80, 160, 255`).
2. **Orta:** Uzun dokunmada (2 saniye basılı tutma) lambayı doğrudan kapatan bir özellik ekleyin.
3. **Zor:** Lambanın her kademe değişiminde `D2` buzzer'dan giderek incelen kısa bir onay sesi çaldırın.

## 🔍 Kodun Adım Adım Açıklaması

- `simdiDokunma && !oncekiDokunma`: **Yükselen kenar algılama** — parmağı basılı tutsanız bile yalnızca 1 kademe ilerler.
- `(aktifKademe + 1) % 4`: Modülüs aritmetiğiyle `0 → 1 → 2 → 3 → 0` döngüsünü tek satırda kurar.
- Yumuşak geçiş (`fade`): `mevcutPwm` hedefe her `5 ms`'de `1` adım yaklaşarak gözü yormayan açılış/kapanış sağlar.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-07-sokak-lambasi-ve-dokunmatik.ino](ders-07-sokak-lambasi-ve-dokunmatik.ino)

```cpp
/**
 * Ders 07 — Dokunmatik Bulutcuk ile Sokak Lambası ve PWM Dimmer
 *
 * Dokunmatik Bulutcuk sensörüne her dokunduğunuzda (yükselen kenar algılama)
 * Sokak Lambası Bulutcuk 4 kademe arasında geçiş yapar:
 *   Kademe 0: KAPALI      (PWM = 0)
 *   Kademe 1: LOŞ / GECE  (PWM = 45)
 *   Kademe 2: ORTA        (PWM = 130)
 *   Kademe 3: TAM PARLAK  (PWM = 255)
 *
 * Bağlantılar:
 *  - Dokunmatik Bulutcuk    -> Port A (Yeşil, D4)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı,  D5 - PWM destekli)
 */

constexpr uint8_t PIN_DOKUNMATIK   = 4;  // Port A (Yeşil, D4)
constexpr uint8_t PIN_SOKAK_LAMBA  = 5;  // Port D (Sarı,  D5~ PWM)
constexpr uint8_t PIN_LED_MAVI     = 13;

// Kademelerin PWM parlaklık değerleri (0 - 255)
constexpr uint8_t KADEMELER[4]     = {0, 45, 130, 255};
const char* const KADEME_ADLARI[4] = {"KAPALI", "LOS (%18)", "ORTA (%51)", "TAM (%100)"};

uint8_t aktifKademe = 0;
uint8_t mevcutPwm = 0;
bool oncekiDokunma = false;
unsigned long sonKademeDegisimMs = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_DOKUNMATIK, INPUT);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  pinMode(PIN_LED_MAVI, OUTPUT);

  analogWrite(PIN_SOKAK_LAMBA, 0);
  Serial.println(F("Ders 07: Dokunmatik PWM Sokak Lambasi hazir!"));
  Serial.println(F("Her dokunusta parlaklik degisir: Kapali -> Los -> Orta -> Tam"));
}

void loop() {
  bool simdiDokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH);

  // Yükselen kenar (false -> true): parmağı basılı tutsanız bile tek dokunuş sayar!
  if (simdiDokunma && !oncekiDokunma && (millis() - sonKademeDegisimMs >= 180)) {
    sonKademeDegisimMs = millis();
    aktifKademe = (aktifKademe + 1) % 4;

    Serial.print(F("Kademe: "));
    Serial.print(aktifKademe);
    Serial.print(F(" -> "));
    Serial.print(KADEME_ADLARI[aktifKademe]);
    Serial.print(F(" (PWM="));
    Serial.print(KADEMELER[aktifKademe]);
    Serial.println(')');
  }
  oncekiDokunma = simdiDokunma;

  // Dahili mavi LED dokunma anını anlık göstersin
  digitalWrite(PIN_LED_MAVI, simdiDokunma ? HIGH : LOW);

  // Yumuşak parlaklık geçişi (fade) — gözü yormaz!
  uint8_t hedefPwm = KADEMELER[aktifKademe];
  if (mevcutPwm < hedefPwm) mevcutPwm++;
  else if (mevcutPwm > hedefPwm) mevcutPwm--;

  analogWrite(PIN_SOKAK_LAMBA, mevcutPwm);
  delay(5);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 07: Dokunmatik PWM Sokak Lambasi hazir!
Her dokunusta parlaklik degisir: Kapali -> Los -> Orta -> Tam
Kademe: 1 -> LOS (%18) (PWM=45)
Kademe: 2 -> ORTA (%51) (PWM=130)
Kademe: 3 -> TAM (%100) (PWM=255)
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Dokunmatik sensörünüz basılıyken `LOW` veriyorsa `digitalRead(PIN_DOKUNMATIK) == LOW` olarak güncelleyin.
- PWM için `D5` (`Port D`) kullandığımız için ileride `tone()` eklense bile titreme olmaz.

---

[⬅️ Ders 06](../ders-06-trafik-lambasi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 08 ➡️](../ders-08-potansiyometre-ve-pwm/README.md)
