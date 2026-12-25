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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-07-sokak-lambasi-ve-dokunmatik.ino](ders-07-sokak-lambasi-ve-dokunmatik.ino)

```cpp
/**
 * Ders 07 — Dokunmatik Bulutcuk ile Sokak Lambası ve PWM Dimmer
 *
 * Dokunmatik sensöre her dokunuşta sokak lambası 4 parlaklık kademesi
 * arasında yumuşakça geçiş yapar: Kapalı -> Loş -> Orta -> Tam -> Kapalı.
 */

constexpr uint8_t PIN_DOKUNMATIK   = 4; // Dokunmatik Bulutcuk pini (Port A = 4)
constexpr uint8_t PIN_SOKAK_LAMBA  = 5; // Sokak Lambası Bulutcuk pini (Port D = 5, PWM destekli)
constexpr uint8_t PIN_LED_MAVI     = 13; // Kart üzerindeki Mavi LED pini (13)

constexpr uint8_t KADEMELER[4]     = {0, 45, 130, 255}; // 4 parlaklık seviyesi (0=kapalı, 255=en parlak)
const char* const KADEME_ADLARI[4] = {"KAPALI", "LOS (%18)", "ORTA (%51)", "TAM (%100)"}; // Kademelerin isimleri

uint8_t aktifKademe = 0; // Şu an seçili olan kademe (başta 0 = KAPALI)
uint8_t mevcutPwm = 0; // Lambanın o anki yumuşak parlaklık değeri
bool oncekiDokunma = false; // Bir önceki turda dokunuluyor muydu? (kenar algılama için)
unsigned long sonKademeDegisimMs = 0; // En son ne zaman kademe değiştirdiğimizi tutar

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_DOKUNMATIK, INPUT); // Dokunmatik sensör pinini giriş yap
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambası pinini çıkış yap
  pinMode(PIN_LED_MAVI, OUTPUT); // Mavi LED pinini çıkış yap

  analogWrite(PIN_SOKAK_LAMBA, 0); // Başlangıçta lambayı tamamen kapalı tut
  Serial.println(F("Ders 07: Dokunmatik PWM Sokak Lambasi hazir!")); // Açılış mesajı
  Serial.println(F("Her dokunusta parlaklik degisir: Kapali -> Los -> Orta -> Tam")); // Talimat yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  bool simdiDokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH); // Sensöre şu an dokunuluyor mu?

  if (simdiDokunma && !oncekiDokunma && (millis() - sonKademeDegisimMs >= 180)) { // Sadece ilk dokunuş anında (yükselen kenar) çalış!
    sonKademeDegisimMs = millis(); // Son değişim saatini kaydet
    aktifKademe = (aktifKademe + 1) % 4; // Kademeyi 1 artır; 4 olunca 0'a sar

    Serial.print(F("Kademe: ")); // "Kademe: " yaz
    Serial.print(aktifKademe); // Kademe numarasını yaz
    Serial.print(F(" -> ")); // Ok işareti çiz
    Serial.print(KADEME_ADLARI[aktifKademe]); // Kademenin Türkçe adını yaz
    Serial.print(F(" (PWM=")); // PWM etiketini yaz
    Serial.print(KADEMELER[aktifKademe]); // Parlaklık sayısını yaz
    Serial.println(')'); // Parantezi kapatıp alt satıra geç
  } // dokunma if bloğu biter
  oncekiDokunma = simdiDokunma; // Bu turun dokunma bilgisini bir sonraki tur için sakla

  digitalWrite(PIN_LED_MAVI, simdiDokunma ? HIGH : LOW); // Dokunulduğu sürece Mavi LED'i yak

  uint8_t hedefPwm = KADEMELER[aktifKademe]; // Ulaşmak istediğimiz parlaklık hedefi
  if (mevcutPwm < hedefPwm) mevcutPwm++; // Daha sönükse parlaklığı 1 artır
  else if (mevcutPwm > hedefPwm) mevcutPwm--; // Daha parlaksa parlaklığı 1 azalt

  analogWrite(PIN_SOKAK_LAMBA, mevcutPwm); // Yeni yumuşak parlaklığı lambaya uygula
  delay(5); // Her adım arası 5 ms bekle ki geçiş gözü yormadan yumuşak olsun
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `39` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `constexpr uint8_t PIN_DOKUNMATIK   = 4;` | Dokunmatik Bulutcuk pini (Port A = 4) |
| `9` | `constexpr uint8_t PIN_SOKAK_LAMBA  = 5;` | Sokak Lambası Bulutcuk pini (Port D = 5, PWM destekli) |
| `10` | `constexpr uint8_t PIN_LED_MAVI     = 13;` | Kart üzerindeki Mavi LED pini (13) |
| `12` | `constexpr uint8_t KADEMELER[4]     = {0, 45, 130, 255};` | 4 parlaklık seviyesi (0=kapalı, 255=en parlak) |
| `13` | `const char* const KADEME_ADLARI[4] = {"KAPALI", "LOS (%18)", "ORTA (%51)", "TAM (%100)"};` | Kademelerin isimleri |
| `15` | `uint8_t aktifKademe = 0;` | Şu an seçili olan kademe (başta 0 = KAPALI) |
| `16` | `uint8_t mevcutPwm = 0;` | Lambanın o anki yumuşak parlaklık değeri |
| `17` | `bool oncekiDokunma = false;` | Bir önceki turda dokunuluyor muydu? (kenar algılama için) |
| `18` | `unsigned long sonKademeDegisimMs = 0;` | En son ne zaman kademe değiştirdiğimizi tutar |
| `20` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `21` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `22` | `pinMode(PIN_DOKUNMATIK, INPUT);` | Dokunmatik sensör pinini giriş yap |
| `23` | `pinMode(PIN_SOKAK_LAMBA, OUTPUT);` | Sokak lambası pinini çıkış yap |
| `24` | `pinMode(PIN_LED_MAVI, OUTPUT);` | Mavi LED pinini çıkış yap |
| `26` | `analogWrite(PIN_SOKAK_LAMBA, 0);` | Başlangıçta lambayı tamamen kapalı tut |
| `27` | `Serial.println(F("Ders 07: Dokunmatik PWM Sokak Lambasi hazir!"));` | Açılış mesajı |
| `28` | `Serial.println(F("Her dokunusta parlaklik degisir: Kapali -> Los -> Orta -> Tam"));` | Talimat yaz |
| `29` | `}` | setup() biter |
| `31` | `void loop() {` | Sürekli tekrar eder |
| `32` | `bool simdiDokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH);` | Sensöre şu an dokunuluyor mu? |
| `34` | `if (simdiDokunma && !oncekiDokunma && (millis() - sonKademeDegisimMs >= 180)) {` | Sadece ilk dokunuş anında (yükselen kenar) çalış! |
| `35` | `sonKademeDegisimMs = millis();` | Son değişim saatini kaydet |
| `36` | `aktifKademe = (aktifKademe + 1) % 4;` | Kademeyi 1 artır; 4 olunca 0'a sar |
| `38` | `Serial.print(F("Kademe: "));` | "Kademe: " yaz |
| `39` | `Serial.print(aktifKademe);` | Kademe numarasını yaz |
| `40` | `Serial.print(F(" -> "));` | Ok işareti çiz |
| `41` | `Serial.print(KADEME_ADLARI[aktifKademe]);` | Kademenin Türkçe adını yaz |
| `42` | `Serial.print(F(" (PWM="));` | PWM etiketini yaz |
| `43` | `Serial.print(KADEMELER[aktifKademe]);` | Parlaklık sayısını yaz |
| `44` | `Serial.println(')');` | Parantezi kapatıp alt satıra geç |
| `45` | `}` | dokunma if bloğu biter |
| `46` | `oncekiDokunma = simdiDokunma;` | Bu turun dokunma bilgisini bir sonraki tur için sakla |
| `48` | `digitalWrite(PIN_LED_MAVI, simdiDokunma ? HIGH : LOW);` | Dokunulduğu sürece Mavi LED'i yak |
| `50` | `uint8_t hedefPwm = KADEMELER[aktifKademe];` | Ulaşmak istediğimiz parlaklık hedefi |
| `51` | `if (mevcutPwm < hedefPwm) mevcutPwm++;` | Daha sönükse parlaklığı 1 artır |
| `52` | `else if (mevcutPwm > hedefPwm) mevcutPwm--;` | Daha parlaksa parlaklığı 1 azalt |
| `54` | `analogWrite(PIN_SOKAK_LAMBA, mevcutPwm);` | Yeni yumuşak parlaklığı lambaya uygula |
| `55` | `delay(5);` | Her adım arası 5 ms bekle ki geçiş gözü yormadan yumuşak olsun |
| `56` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
