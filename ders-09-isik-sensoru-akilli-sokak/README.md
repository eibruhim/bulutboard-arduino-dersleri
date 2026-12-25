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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-09-isik-sensoru-akilli-sokak.ino](ders-09-isik-sensoru-akilli-sokak.ino)

```cpp
/**
 * Ders 09 — Işık Bulutcuk (LDR) ile Otomatik Akıllı Sokak Lambası
 *
 * Hava kararınca sokak lambasını kendisi açar, aydınlanınca kapatır!
 * İki farklı eşik (histerezis) sayesinde alacakaranlıkta lamba hiç titremez.
 */

#include <Adafruit_NeoPixel.h> // Rengarenk halkayı süren kütüphane

constexpr uint8_t PIN_LDR         = A6; // Işık sensörü (LDR) pini (Port B = A6, sadece analog!)
constexpr uint8_t PIN_SOKAK_LAMBA = 5; // Sokak lambası pini (Port D = D5, PWM destekli)
constexpr uint8_t PIN_RENGARENK   = 6; // Rengarenk Bulutcuk pini (Port E = D6)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li Rengarenk halkayı tanıt

constexpr bool KARANLIKTA_DUSUK = true; // Çoğu LDR modülünde karanlıkta sayı düşer (tersse false yap!)
constexpr int ESIK_KARANLIK     = 380; // Bu sayının altına inince GECE modu başlar
constexpr int ESIK_AYDINLIK     = 520; // Bu sayının üstüne çıkınca GÜNDÜZ moduna döner (histerezis!)

bool geceModu = false; // Şu an gece modunda mıyız? (başlangıçta gündüz)

int isikOkuOrtalama() { // Titremesiz ölçüm için 8 kez okuyup ortalama alan fonksiyon
  long toplam = 0; // Toplamı tutacak büyük sayı kutusu
  for (int i = 0; i < 8; i++) { // 8 kere ölçüm al
    toplam += analogRead(PIN_LDR); // Her ölçümü toplama ekle
    delay(4); // Ölçümler arasında 4 ms bekle
  } // for döngüsü biter
  return (int)(toplam / 8); // Toplamı 8'e bölerek ortalamayı geri döndür
} // isikOkuOrtalama() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambasını çıkış yap
  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(35); // Parlaklığı 35/255 olarak ayarla

  Serial.println(F("Ders 09: Akilli Sokak Lambasi (LDR + Histerezis)")); // Başlık mesajı
  Serial.println(F("Sensorun uzerini elinizle kapatip test edin.")); // Test önerisi
} // setup() biter

void loop() { // Sürekli tekrar eder
  int ham = isikOkuOrtalama(); // LDR'den ortalama ışık değerini al
  int aydinlik = KARANLIKTA_DUSUK ? ham : (1023 - ham); // 0=karanlık, 1023=aydınlık olacak şekilde düzenle

  if (!geceModu && aydinlik < ESIK_KARANLIK) { // Gündüzdeyken hava iyice karardıysa...
    geceModu = true; // ...GECE moduna geç!
  } else if (geceModu && aydinlik > ESIK_AYDINLIK) { // Gecedeyken hava iyice aydınlandıysa...
    geceModu = false; // ...GÜNDÜZ moduna geç!
  } // histerezis if/else bloğu biter

  int lambaPwm = 0; // Sokak lambası parlaklığı (başta 0)
  uint32_t halkaRenk; // Halkada yanacak renk

  if (geceModu) { // Eğer gece modundaysak...
    lambaPwm = constrain(map(aydinlik, 50, ESIK_AYDINLIK, 255, 60), 60, 255); // Karardıkça parlaklığı artır!
    halkaRenk = halka.Color(255, 190, 80); // Halkayı sıcak sarı gece ışığı yap
  } else { // Gündüz modundaysak...
    lambaPwm = 0; // ...sokak lambasını kapat
    halkaRenk = halka.Color(0, 140, 220); // ...halkayı gökyüzü mavisi yap
  } // if/else bloğu biter

  analogWrite(PIN_SOKAK_LAMBA, lambaPwm); // Hesaplanan parlaklığı sokak lambasına gönder
  for (uint8_t i = 0; i < 4; i++) { // Halkadaki 4 LED için dön
    halka.setPixelColor(i, halkaRenk); // Seçilen rengi ver
  } // for döngüsü biter
  halka.show(); // Rengi halkaya gönder

  Serial.print(F("Ham=")); // Ham değer etiketi
  Serial.print(ham); // Ham LDR sayısı
  Serial.print(F(" | Aydinlik=")); // Aydınlık etiketi
  Serial.print(aydinlik); // Normalize aydınlık sayısı
  Serial.print(F(" | Mod=")); // Mod etiketi
  Serial.print(geceModu ? F("GECE ") : F("GUNDUZ")); // Şu anki modu yaz
  Serial.print(F(" | PWM=")); // PWM etiketi
  Serial.println(lambaPwm); // Lamba parlaklığını yazıp alt satıra geç

  delay(200); // 200 ms bekle (saniyede 5 ölçüm)
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `57` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_NeoPixel.h>` | Rengarenk halkayı süren kütüphane |
| `10` | `constexpr uint8_t PIN_LDR         = A6;` | Işık sensörü (LDR) pini (Port B = A6, sadece analog!) |
| `11` | `constexpr uint8_t PIN_SOKAK_LAMBA = 5;` | Sokak lambası pini (Port D = D5, PWM destekli) |
| `12` | `constexpr uint8_t PIN_RENGARENK   = 6;` | Rengarenk Bulutcuk pini (Port E = D6) |
| `14` | `Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);` | 4 LED'li Rengarenk halkayı tanıt |
| `16` | `constexpr bool KARANLIKTA_DUSUK = true;` | Çoğu LDR modülünde karanlıkta sayı düşer (tersse false yap!) |
| `17` | `constexpr int ESIK_KARANLIK     = 380;` | Bu sayının altına inince GECE modu başlar |
| `18` | `constexpr int ESIK_AYDINLIK     = 520;` | Bu sayının üstüne çıkınca GÜNDÜZ moduna döner (histerezis!) |
| `20` | `bool geceModu = false;` | Şu an gece modunda mıyız? (başlangıçta gündüz) |
| `22` | `int isikOkuOrtalama() {` | Titremesiz ölçüm için 8 kez okuyup ortalama alan fonksiyon |
| `23` | `long toplam = 0;` | Toplamı tutacak büyük sayı kutusu |
| `24` | `for (int i = 0; i < 8; i++) {` | 8 kere ölçüm al |
| `25` | `toplam += analogRead(PIN_LDR);` | Her ölçümü toplama ekle |
| `26` | `delay(4);` | Ölçümler arasında 4 ms bekle |
| `27` | `}` | for döngüsü biter |
| `28` | `return (int)(toplam / 8);` | Toplamı 8'e bölerek ortalamayı geri döndür |
| `29` | `}` | isikOkuOrtalama() biter |
| `31` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `32` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `33` | `pinMode(PIN_SOKAK_LAMBA, OUTPUT);` | Sokak lambasını çıkış yap |
| `34` | `halka.begin();` | Rengarenk halkayı başlat |
| `35` | `halka.setBrightness(35);` | Parlaklığı 35/255 olarak ayarla |
| `37` | `Serial.println(F("Ders 09: Akilli Sokak Lambasi (LDR + Histerezis)"));` | Başlık mesajı |
| `38` | `Serial.println(F("Sensorun uzerini elinizle kapatip test edin."));` | Test önerisi |
| `39` | `}` | setup() biter |
| `41` | `void loop() {` | Sürekli tekrar eder |
| `42` | `int ham = isikOkuOrtalama();` | LDR'den ortalama ışık değerini al |
| `43` | `int aydinlik = KARANLIKTA_DUSUK ? ham : (1023 - ham);` | 0=karanlık, 1023=aydınlık olacak şekilde düzenle |
| `45` | `if (!geceModu && aydinlik < ESIK_KARANLIK) {` | Gündüzdeyken hava iyice karardıysa... |
| `46` | `geceModu = true;` | ...GECE moduna geç! |
| `47` | `} else if (geceModu && aydinlik > ESIK_AYDINLIK) {` | Gecedeyken hava iyice aydınlandıysa... |
| `48` | `geceModu = false;` | ...GÜNDÜZ moduna geç! |
| `49` | `}` | histerezis if/else bloğu biter |
| `51` | `int lambaPwm = 0;` | Sokak lambası parlaklığı (başta 0) |
| `52` | `uint32_t halkaRenk;` | Halkada yanacak renk |
| `54` | `if (geceModu) {` | Eğer gece modundaysak... |
| `55` | `lambaPwm = constrain(map(aydinlik, 50, ESIK_AYDINLIK, 255, 60), 60, 255);` | Karardıkça parlaklığı artır! |
| `56` | `halkaRenk = halka.Color(255, 190, 80);` | Halkayı sıcak sarı gece ışığı yap |
| `57` | `} else {` | Gündüz modundaysak... |
| `58` | `lambaPwm = 0;` | ...sokak lambasını kapat |
| `59` | `halkaRenk = halka.Color(0, 140, 220);` | ...halkayı gökyüzü mavisi yap |
| `60` | `}` | if/else bloğu biter |
| `62` | `analogWrite(PIN_SOKAK_LAMBA, lambaPwm);` | Hesaplanan parlaklığı sokak lambasına gönder |
| `63` | `for (uint8_t i = 0; i < 4; i++) {` | Halkadaki 4 LED için dön |
| `64` | `halka.setPixelColor(i, halkaRenk);` | Seçilen rengi ver |
| `65` | `}` | for döngüsü biter |
| `66` | `halka.show();` | Rengi halkaya gönder |
| `68` | `Serial.print(F("Ham="));` | Ham değer etiketi |
| `69` | `Serial.print(ham);` | Ham LDR sayısı |
| `70` | `Serial.print(F(" \| Aydinlik="));` | Aydınlık etiketi |
| `71` | `Serial.print(aydinlik);` | Normalize aydınlık sayısı |
| `72` | `Serial.print(F(" \| Mod="));` | Mod etiketi |
| `73` | `Serial.print(geceModu ? F("GECE ") : F("GUNDUZ"));` | Şu anki modu yaz |
| `74` | `Serial.print(F(" \| PWM="));` | PWM etiketi |
| `75` | `Serial.println(lambaPwm);` | Lamba parlaklığını yazıp alt satıra geç |
| `77` | `delay(200);` | 200 ms bekle (saniyede 5 ölçüm) |
| `78` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
