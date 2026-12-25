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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-16-mesafe-park-sensoru.ino](ders-16-mesafe-park-sensoru.ino)

```cpp
/**
 * Ders 16 — Mesafe Bulutcuk (HC-SR04) ile Akıllı Park Sensörü
 *
 * Yarasa gibi ses dalgası yollayarak önündeki engelin kaç cm uzakta
 * olduğunu ölçer; yaklaştıkça trafik ışığını ve bip sesini hızlandırır!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Trafik lambası LED sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_TRIG   = A4; // Ses dalgası yollayan pin (Port C = A4)
constexpr uint8_t PIN_ECHO   = A5; // Yankıyı dinleyen pin (Port C = A5)
constexpr uint8_t PIN_TRAFIK = 6; // Trafik lambası pini (Port E = D6)
constexpr uint8_t PIN_BUZZER = 2; // Park uyarı bip sesi için buzzer (2)

Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800); // 3'lü trafik lambasını tanıt

constexpr unsigned long TIMEOUT_US = 30000UL; // 30 ms bekle; yankı dönmezse donmadan devam et
unsigned long sonBipMs = 0; // Son bip sesinin zamanı

int tekMesafeOkuCm() { // Sensörden tek bir mesafe ölçümü (cm) alan fonksiyon
  digitalWrite(PIN_TRIG, LOW); // Önce TRIG pinini temizle (0V)
  delayMicroseconds(2); // 2 mikrosaniye bekle
  digitalWrite(PIN_TRIG, HIGH); // 10 mikrosaniyelik ultrasonik ses darbesi başlat
  delayMicroseconds(10); // 10 mikrosaniye açık tut
  digitalWrite(PIN_TRIG, LOW); // Darbeyi kapat

  unsigned long sureUs = pulseIn(PIN_ECHO, HIGH, TIMEOUT_US); // Yankının geri dönme süresini ölç (maks 30 ms)
  if (sureUs < 116UL) { // 116 µs altı (< 2 cm) veya 0 (zaman aşımı) geçersizdir
    return 999; // Menzil dışı işareti olarak 999 döndür
  } // if bloğu biter
  return (int)(sureUs * 0.0343f / 2.0f); // Ses hızıyla (gidiş-dönüş / 2) santimetreye çevir
} // tekMesafeOkuCm() biter

int mesafeOkuMedyanCm() { // 3 ölçüm alıp ortancasını (medyan) seçerek hatalı zıplamaları siler
  int a = tekMesafeOkuCm(); delay(15); // 1. ölçümü al ve 15 ms bekle
  int b = tekMesafeOkuCm(); delay(15); // 2. ölçümü al ve 15 ms bekle
  int c = tekMesafeOkuCm(); // 3. ölçümü al

  if ((a <= b && b <= c) || (c <= b && b <= a)) return b; // b ortadaysa b'yi döndür
  if ((b <= a && a <= c) || (c <= a && a <= b)) return a; // a ortadaysa a'yı döndür
  return c; // Yoksa c ortadadır, c'yi döndür
} // mesafeOkuMedyanCm() biter

void trafikGoster(bool krm, bool sri, bool ysl) { // Trafik lambasındaki 3 ışığı ayarlayan fonksiyon
  trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0); // Üst kırmızı
  trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0); // Orta sarı
  trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0); // Alt yeşil
  trafik.show(); // Renkleri lambaya gönder
} // trafikGoster() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_TRIG, OUTPUT); // TRIG ses gönderdiği için çıkış
  pinMode(PIN_ECHO, INPUT); // ECHO yankı dinlediği için giriş
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  trafik.begin(); // Trafik lambasını başlat
  trafik.setBrightness(55); // Parlaklık 55/255

  Serial.println(F("Ders 16: Ultrasonik Park Sensoru hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  int cm = mesafeOkuMedyanCm(); // Filtrelenmiş temiz mesafeyi (cm) al
  unsigned long simdi = millis(); // Kartın saatini oku
  const char* durum = "GUVENLI"; // Başlangıç durum etiketi

  if (cm <= 10) { // 10 cm veya daha yakınsa...
    durum = "DUR!"; // ...acil dur!
    trafikGoster(true, false, false); // Kırmızı ışık
    tone(PIN_BUZZER, 1600); // Kesintisiz tiz uyarı sesi
  } else if (cm <= 20) { // 11 - 20 cm arası çok yakınsa...
    durum = "COK YAKIN"; // Durum etiketi
    trafikGoster(true, true, false); // Kırmızı + sarı
    if (simdi - sonBipMs >= 160) { // Hızlı bip (160 ms'de bir)
      sonBipMs = simdi; // Zamanı güncelle
      tone(PIN_BUZZER, 1300, 70); // Kısa uyarı sesi
    } // bip if bloğu biter
  } else if (cm <= 40) { // 21 - 40 cm arasıysa...
    durum = "DIKKAT"; // Durum etiketi
    trafikGoster(false, true, false); // Sarı ışık
    if (simdi - sonBipMs >= 420) { // Yavaş bip (420 ms'de bir)
      sonBipMs = simdi; // Zamanı güncelle
      tone(PIN_BUZZER, 1000, 80); // Kısa uyarı sesi
    } // bip if bloğu biter
  } else { // 40 cm'den uzaksa güvenli!
    durum = (cm >= 900) ? "MENZIL DISI" : "GUVENLI"; // 999 ise menzil dışı yaz
    trafikGoster(false, false, true); // Yeşil ışık
    noTone(PIN_BUZZER); // Ses kapalı
  } // mesafe karar bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("PARK SENSORU")); // Başlık
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(6, 13); // Mesafe konumu
  if (cm >= 900) { // Menzil dışıysa...
    ekran.print(F("---")); // ...çizgi göster
  } else { // Geçerli mesafeyse...
    ekran.print(cm); // ...sayıyı büyük yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.print(F(" cm")); // ...birimini ekle
  } // if/else biter

  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 31); // Durum satırı
  ekran.print(durum); // Durum kelimesini yaz

  int barW = (cm >= 900) ? 0 : constrain(map(cm, 60, 5, 0, 80), 0, 80); // Yaklaştıkça uzayan çubuk
  ekran.drawRect(0, 41, 84, 7, BLACK); // Çubuk çerçevesi
  ekran.fillRect(2, 43, barW, 3, BLACK); // Çubuk doluluğu
  ekran.display(); // Ekranda göster

  Serial.print(F("Mesafe: ")); // Bilgisayara etiket
  Serial.print(cm); // cm değeri
  Serial.print(F(" cm | ")); // Ayırıcı
  Serial.println(durum); // Durumu yazıp alt satıra geç

  delay(60); // 60 ms bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `102` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <Adafruit_NeoPixel.h>` | Trafik lambası LED sürücüsü |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_TRIG   = A4;` | Ses dalgası yollayan pin (Port C = A4) |
| `15` | `constexpr uint8_t PIN_ECHO   = A5;` | Yankıyı dinleyen pin (Port C = A5) |
| `16` | `constexpr uint8_t PIN_TRAFIK = 6;` | Trafik lambası pini (Port E = D6) |
| `17` | `constexpr uint8_t PIN_BUZZER = 2;` | Park uyarı bip sesi için buzzer (2) |
| `19` | `Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800);` | 3'lü trafik lambasını tanıt |
| `21` | `constexpr unsigned long TIMEOUT_US = 30000UL;` | 30 ms bekle; yankı dönmezse donmadan devam et |
| `22` | `unsigned long sonBipMs = 0;` | Son bip sesinin zamanı |
| `24` | `int tekMesafeOkuCm() {` | Sensörden tek bir mesafe ölçümü (cm) alan fonksiyon |
| `25` | `digitalWrite(PIN_TRIG, LOW);` | Önce TRIG pinini temizle (0V) |
| `26` | `delayMicroseconds(2);` | 2 mikrosaniye bekle |
| `27` | `digitalWrite(PIN_TRIG, HIGH);` | 10 mikrosaniyelik ultrasonik ses darbesi başlat |
| `28` | `delayMicroseconds(10);` | 10 mikrosaniye açık tut |
| `29` | `digitalWrite(PIN_TRIG, LOW);` | Darbeyi kapat |
| `31` | `unsigned long sureUs = pulseIn(PIN_ECHO, HIGH, TIMEOUT_US);` | Yankının geri dönme süresini ölç (maks 30 ms) |
| `32` | `if (sureUs < 116UL) {` | 116 µs altı (< 2 cm) veya 0 (zaman aşımı) geçersizdir |
| `33` | `return 999;` | Menzil dışı işareti olarak 999 döndür |
| `34` | `}` | if bloğu biter |
| `35` | `return (int)(sureUs * 0.0343f / 2.0f);` | Ses hızıyla (gidiş-dönüş / 2) santimetreye çevir |
| `36` | `}` | tekMesafeOkuCm() biter |
| `38` | `int mesafeOkuMedyanCm() {` | 3 ölçüm alıp ortancasını (medyan) seçerek hatalı zıplamaları siler |
| `39` | `int a = tekMesafeOkuCm(); delay(15);` | 1. ölçümü al ve 15 ms bekle |
| `40` | `int b = tekMesafeOkuCm(); delay(15);` | 2. ölçümü al ve 15 ms bekle |
| `41` | `int c = tekMesafeOkuCm();` | 3. ölçümü al |
| `43` | `if ((a <= b && b <= c) \|\| (c <= b && b <= a)) return b;` | b ortadaysa b'yi döndür |
| `44` | `if ((b <= a && a <= c) \|\| (c <= a && a <= b)) return a;` | a ortadaysa a'yı döndür |
| `45` | `return c;` | Yoksa c ortadadır, c'yi döndür |
| `46` | `}` | mesafeOkuMedyanCm() biter |
| `48` | `void trafikGoster(bool krm, bool sri, bool ysl) {` | Trafik lambasındaki 3 ışığı ayarlayan fonksiyon |
| `49` | `trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0);` | Üst kırmızı |
| `50` | `trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0);` | Orta sarı |
| `51` | `trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0);` | Alt yeşil |
| `52` | `trafik.show();` | Renkleri lambaya gönder |
| `53` | `}` | trafikGoster() biter |
| `55` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `56` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `57` | `pinMode(PIN_TRIG, OUTPUT);` | TRIG ses gönderdiği için çıkış |
| `58` | `pinMode(PIN_ECHO, INPUT);` | ECHO yankı dinlediği için giriş |
| `59` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer çıkış |
| `61` | `ekran.begin();` | Ekranı başlat |
| `62` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `64` | `trafik.begin();` | Trafik lambasını başlat |
| `65` | `trafik.setBrightness(55);` | Parlaklık 55/255 |
| `67` | `Serial.println(F("Ders 16: Ultrasonik Park Sensoru hazir!"));` | Açılış mesajı |
| `68` | `}` | setup() biter |
| `70` | `void loop() {` | Sürekli tekrar eder |
| `71` | `int cm = mesafeOkuMedyanCm();` | Filtrelenmiş temiz mesafeyi (cm) al |
| `72` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `73` | `const char* durum = "GUVENLI";` | Başlangıç durum etiketi |
| `75` | `if (cm <= 10) {` | 10 cm veya daha yakınsa... |
| `76` | `durum = "DUR!";` | ...acil dur! |
| `77` | `trafikGoster(true, false, false);` | Kırmızı ışık |
| `78` | `tone(PIN_BUZZER, 1600);` | Kesintisiz tiz uyarı sesi |
| `79` | `} else if (cm <= 20) {` | 11 - 20 cm arası çok yakınsa... |
| `80` | `durum = "COK YAKIN";` | Durum etiketi |
| `81` | `trafikGoster(true, true, false);` | Kırmızı + sarı |
| `82` | `if (simdi - sonBipMs >= 160) {` | Hızlı bip (160 ms'de bir) |
| `83` | `sonBipMs = simdi;` | Zamanı güncelle |
| `84` | `tone(PIN_BUZZER, 1300, 70);` | Kısa uyarı sesi |
| `85` | `}` | bip if bloğu biter |
| `86` | `} else if (cm <= 40) {` | 21 - 40 cm arasıysa... |
| `87` | `durum = "DIKKAT";` | Durum etiketi |
| `88` | `trafikGoster(false, true, false);` | Sarı ışık |
| `89` | `if (simdi - sonBipMs >= 420) {` | Yavaş bip (420 ms'de bir) |
| `90` | `sonBipMs = simdi;` | Zamanı güncelle |
| `91` | `tone(PIN_BUZZER, 1000, 80);` | Kısa uyarı sesi |
| `92` | `}` | bip if bloğu biter |
| `93` | `} else {` | 40 cm'den uzaksa güvenli! |
| `94` | `durum = (cm >= 900) ? "MENZIL DISI" : "GUVENLI";` | 999 ise menzil dışı yaz |
| `95` | `trafikGoster(false, false, true);` | Yeşil ışık |
| `96` | `noTone(PIN_BUZZER);` | Ses kapalı |
| `97` | `}` | mesafe karar bloğu biter |
| `99` | `ekran.clearDisplay();` | Ekranı temizle |
| `100` | `ekran.setTextSize(1);` | Küçük yazı |
| `101` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `102` | `ekran.print(F("PARK SENSORU"));` | Başlık |
| `103` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `105` | `ekran.setTextSize(2);` | Büyük yazı |
| `106` | `ekran.setCursor(6, 13);` | Mesafe konumu |
| `107` | `if (cm >= 900) {` | Menzil dışıysa... |
| `108` | `ekran.print(F("---"));` | ...çizgi göster |
| `109` | `} else {` | Geçerli mesafeyse... |
| `110` | `ekran.print(cm);` | ...sayıyı büyük yaz |
| `111` | `ekran.setTextSize(1);` | Küçük yazı |
| `112` | `ekran.print(F(" cm"));` | ...birimini ekle |
| `113` | `}` | if/else biter |
| `115` | `ekran.setTextSize(1);` | Küçük yazı |
| `116` | `ekran.setCursor(0, 31);` | Durum satırı |
| `117` | `ekran.print(durum);` | Durum kelimesini yaz |
| `119` | `int barW = (cm >= 900) ? 0 : constrain(map(cm, 60, 5, 0, 80), 0, 80);` | Yaklaştıkça uzayan çubuk |
| `120` | `ekran.drawRect(0, 41, 84, 7, BLACK);` | Çubuk çerçevesi |
| `121` | `ekran.fillRect(2, 43, barW, 3, BLACK);` | Çubuk doluluğu |
| `122` | `ekran.display();` | Ekranda göster |
| `124` | `Serial.print(F("Mesafe: "));` | Bilgisayara etiket |
| `125` | `Serial.print(cm);` | cm değeri |
| `126` | `Serial.print(F(" cm \| "));` | Ayırıcı |
| `127` | `Serial.println(durum);` | Durumu yazıp alt satıra geç |
| `129` | `delay(60);` | 60 ms bekle |
| `130` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
