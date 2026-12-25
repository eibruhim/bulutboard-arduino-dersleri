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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-13-mikrofon-alkis-anahtari.ino](ders-13-mikrofon-alkis-anahtari.ino)

```cpp
/**
 * Ders 13 — Mikrofon Bulutcuk ile Alkışlı Lamba ve VU Metre
 *
 * Mikrofonla ortamdaki ses gücünü ölçer, ekranda ve halkada canlı
 * ses çubuğu (VU metre) gösterir; çift alkışla lambayı açıp kapatır!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Rengarenk halka sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_MIKROFON    = A6; // Mikrofon sensörü pini (Port B = A6)
constexpr uint8_t PIN_SOKAK_LAMBA = 5; // Alkışla açılacak lamba pini (Port D = D5)
constexpr uint8_t PIN_RENGARENK   = 6; // Ses göstergesi halkası pini (Port E = D6)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li halkayı tanıt

constexpr int ALKIS_ESIGI        = 260; // Ses bu gücü geçerse "alkış!" say (trimpotla da ayarlanır)
constexpr unsigned long PENCERE_MS = 40; // Her ölçüm penceresi: 40 milisaniye
constexpr unsigned long SOGUMA_MS  = 160; // Tek alkışın yankısını tekrar saymamak için bekleme
constexpr unsigned long CIFT_MIN_MS = 180; // 2. alkış en erken 180 ms sonra gelebilir
constexpr unsigned long CIFT_MAX_MS = 850; // 2. alkış en geç 850 ms içinde gelmeli

bool lambaAcik = false; // Lamba şu an açık mı? (başlangıçta kapalı)
unsigned long sonAlkisMs = 0; // En son alkışın duyulduğu an
uint8_t alkisSayisi = 0; // Peş peşe kaç alkış duyuldu? (0 veya 1)

int sesGenligiOku() { // 40 ms içinde ses dalgasının en yüksek ve en alçak farkını ölçer
  unsigned long baslangic = millis(); // Ölçüm başlangıç saatini kaydet
  int enKucuk = 1023; // En düşük okumayı bulmak için en büyük sayıdan başla
  int enBuyuk = 0; // En yüksek okumayı bulmak için en küçük sayıdan başla

  while (millis() - baslangic < PENCERE_MS) { // 40 ms dolana kadar durmadan ölç
    int ornek = analogRead(PIN_MIKROFON); // Anlık ses sinyalini oku
    if (ornek < enKucuk) enKucuk = ornek; // Daha küçükse güncelle
    if (ornek > enBuyuk) enBuyuk = ornek; // Daha büyükse güncelle
  } // while döngüsü biter
  return enBuyuk - enKucuk; // Tepe-tepe ses gücünü geri döndür!
} // sesGenligiOku() biter

void vuHalkaGoster(int genlik) { // Ses gücüne göre halkada 0-4 arası LED yakan fonksiyon
  int yanan = constrain(map(genlik, 15, ALKIS_ESIGI * 2, 0, 4), 0, 4); // Kaç LED yanacağını bul
  for (uint8_t i = 0; i < 4; i++) { // 4 LED için sırayla dön
    if (i < yanan) { // Bu LED yanmalıysa...
      if (i < 2)      halka.setPixelColor(i, halka.Color(0, 220, 40)); // İlk 2 LED: yeşil (normal ses)
      else if (i == 2) halka.setPixelColor(i, halka.Color(255, 160, 0)); // 3. LED: sarı (yüksek ses)
      else             halka.setPixelColor(i, halka.Color(255, 0, 0)); // 4. LED: kırmızı (çok güçlü!)
    } else { // Yanmamalıysa...
      halka.setPixelColor(i, 0); // ...kapat
    } // if/else biter
  } // for döngüsü biter
  halka.show(); // Renkleri halkaya gönder
} // vuHalkaGoster() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Lambayı çıkış yap
  digitalWrite(PIN_SOKAK_LAMBA, LOW); // Başlangıçta lambayı kapat

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  halka.begin(); // Halkayı başlat
  halka.setBrightness(40); // Parlaklığı 40/255 yap
  halka.clear(); // Halka hafızasını temizle
  halka.show(); // Halkayı kapat

  Serial.println(F("Ders 13: Alkisli Lamba ve VU Metre hazir!")); // Başlık mesajı
  Serial.println(F("Cift alkis ile Sokak Lambasi acilir/kapanir.")); // Kullanım talimatı
} // setup() biter

void loop() { // Sürekli tekrar eder
  int genlik = sesGenligiOku(); // 40 ms'lik ses gücünü ölç
  unsigned long simdi = millis(); // Kartın saatini oku

  if (genlik >= ALKIS_ESIGI && (simdi - sonAlkisMs) > SOGUMA_MS) { // Güçlü ses geldiyse ve yankı süresi geçtiyse...
    unsigned long fark = simdi - sonAlkisMs; // Önceki alkışla arasındaki süreyi bul
    sonAlkisMs = simdi; // Bu alkışın saatini kaydet

    if (alkisSayisi == 1 && fark >= CIFT_MIN_MS && fark <= CIFT_MAX_MS) { // Doğru aralıkta 2. alkış geldiyse...
      lambaAcik = !lambaAcik; // ...lambayı tersine çevir (açıksa kapat, kapalıysa aç!)
      digitalWrite(PIN_SOKAK_LAMBA, lambaAcik ? HIGH : LOW); // Yeni durumu lambaya uygula
      alkisSayisi = 0; // Sayacı sıfırla
      Serial.println(lambaAcik ? F(">> CIFT ALKIS: LAMBA ACILDI!") : F(">> CIFT ALKIS: LAMBA KAPANDI!")); // Bilgisayara bildir
    } else { // İlk alkışsa...
      alkisSayisi = 1; // ...1. alkış olarak kaydet ve 2.sini bekle
      Serial.print(F("1. alkis (genlik=")); // Bilgi etiketi
      Serial.print(genlik); // Ölçülen ses gücünü yaz
      Serial.println(')'); // Parantezi kapatıp alt satıra geç
    } // çift alkış if/else biter
  } // alkış algılama if bloğu biter

  if (alkisSayisi == 1 && (simdi - sonAlkisMs) > CIFT_MAX_MS) { // 2. alkış zamanında gelmediyse...
    alkisSayisi = 0; // ...1. alkışı unut, baştan başla
  } // zaman aşımı if bloğu biter

  vuHalkaGoster(genlik); // Rengarenk halkada canlı ses seviyesini göster

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("SES / VU METRE")); // Başlık yaz
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

  int barW = constrain(map(genlik, 0, ALKIS_ESIGI * 2, 0, 80), 0, 80); // Ses gücünü çubuk genişliğine çevir
  ekran.drawRect(0, 14, 84, 11, BLACK); // Ses çubuğu çerçevesini çiz
  ekran.fillRect(2, 16, barW, 7, BLACK); // Ses kadar içini doldur

  int esikX = map(ALKIS_ESIGI, 0, ALKIS_ESIGI * 2, 2, 82); // Alkış çizgisinin yerini hesapla
  ekran.drawFastVLine(esikX, 12, 15, BLACK); // Dikey eşik çizgisini çiz

  ekran.setCursor(0, 29); // Alt orta satır
  ekran.print(F("Genlik: ")); // Etiket
  ekran.print(genlik); // Ses gücünü yaz

  ekran.setCursor(0, 39); // En alt satır
  ekran.print(F("Lamba: ")); // Lamba etiketi
  ekran.print(lambaAcik ? F("ACIK") : F("KAPALI")); // Lamba durumunu yaz
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("Genlik=")); // Bilgisayara canlı ses gücünü yaz
  Serial.println(genlik); // Sayıyı yazıp alt satıra geç
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `95` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <Adafruit_NeoPixel.h>` | Rengarenk halka sürücüsü |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_MIKROFON    = A6;` | Mikrofon sensörü pini (Port B = A6) |
| `15` | `constexpr uint8_t PIN_SOKAK_LAMBA = 5;` | Alkışla açılacak lamba pini (Port D = D5) |
| `16` | `constexpr uint8_t PIN_RENGARENK   = 6;` | Ses göstergesi halkası pini (Port E = D6) |
| `18` | `Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);` | 4 LED'li halkayı tanıt |
| `20` | `constexpr int ALKIS_ESIGI        = 260;` | Ses bu gücü geçerse "alkış!" say (trimpotla da ayarlanır) |
| `21` | `constexpr unsigned long PENCERE_MS = 40;` | Her ölçüm penceresi: 40 milisaniye |
| `22` | `constexpr unsigned long SOGUMA_MS  = 160;` | Tek alkışın yankısını tekrar saymamak için bekleme |
| `23` | `constexpr unsigned long CIFT_MIN_MS = 180;` | 2. alkış en erken 180 ms sonra gelebilir |
| `24` | `constexpr unsigned long CIFT_MAX_MS = 850;` | 2. alkış en geç 850 ms içinde gelmeli |
| `26` | `bool lambaAcik = false;` | Lamba şu an açık mı? (başlangıçta kapalı) |
| `27` | `unsigned long sonAlkisMs = 0;` | En son alkışın duyulduğu an |
| `28` | `uint8_t alkisSayisi = 0;` | Peş peşe kaç alkış duyuldu? (0 veya 1) |
| `30` | `int sesGenligiOku() {` | 40 ms içinde ses dalgasının en yüksek ve en alçak farkını ölçer |
| `31` | `unsigned long baslangic = millis();` | Ölçüm başlangıç saatini kaydet |
| `32` | `int enKucuk = 1023;` | En düşük okumayı bulmak için en büyük sayıdan başla |
| `33` | `int enBuyuk = 0;` | En yüksek okumayı bulmak için en küçük sayıdan başla |
| `35` | `while (millis() - baslangic < PENCERE_MS) {` | 40 ms dolana kadar durmadan ölç |
| `36` | `int ornek = analogRead(PIN_MIKROFON);` | Anlık ses sinyalini oku |
| `37` | `if (ornek < enKucuk) enKucuk = ornek;` | Daha küçükse güncelle |
| `38` | `if (ornek > enBuyuk) enBuyuk = ornek;` | Daha büyükse güncelle |
| `39` | `}` | while döngüsü biter |
| `40` | `return enBuyuk - enKucuk;` | Tepe-tepe ses gücünü geri döndür! |
| `41` | `}` | sesGenligiOku() biter |
| `43` | `void vuHalkaGoster(int genlik) {` | Ses gücüne göre halkada 0-4 arası LED yakan fonksiyon |
| `44` | `int yanan = constrain(map(genlik, 15, ALKIS_ESIGI * 2, 0, 4), 0, 4);` | Kaç LED yanacağını bul |
| `45` | `for (uint8_t i = 0; i < 4; i++) {` | 4 LED için sırayla dön |
| `46` | `if (i < yanan) {` | Bu LED yanmalıysa... |
| `47` | `if (i < 2)      halka.setPixelColor(i, halka.Color(0, 220, 40));` | İlk 2 LED: yeşil (normal ses) |
| `48` | `else if (i == 2) halka.setPixelColor(i, halka.Color(255, 160, 0));` | 3. LED: sarı (yüksek ses) |
| `49` | `else             halka.setPixelColor(i, halka.Color(255, 0, 0));` | 4. LED: kırmızı (çok güçlü!) |
| `50` | `} else {` | Yanmamalıysa... |
| `51` | `halka.setPixelColor(i, 0);` | ...kapat |
| `52` | `}` | if/else biter |
| `53` | `}` | for döngüsü biter |
| `54` | `halka.show();` | Renkleri halkaya gönder |
| `55` | `}` | vuHalkaGoster() biter |
| `57` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `58` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `59` | `pinMode(PIN_SOKAK_LAMBA, OUTPUT);` | Lambayı çıkış yap |
| `60` | `digitalWrite(PIN_SOKAK_LAMBA, LOW);` | Başlangıçta lambayı kapat |
| `62` | `ekran.begin();` | Ekranı başlat |
| `63` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `65` | `halka.begin();` | Halkayı başlat |
| `66` | `halka.setBrightness(40);` | Parlaklığı 40/255 yap |
| `67` | `halka.clear();` | Halka hafızasını temizle |
| `68` | `halka.show();` | Halkayı kapat |
| `70` | `Serial.println(F("Ders 13: Alkisli Lamba ve VU Metre hazir!"));` | Başlık mesajı |
| `71` | `Serial.println(F("Cift alkis ile Sokak Lambasi acilir/kapanir."));` | Kullanım talimatı |
| `72` | `}` | setup() biter |
| `74` | `void loop() {` | Sürekli tekrar eder |
| `75` | `int genlik = sesGenligiOku();` | 40 ms'lik ses gücünü ölç |
| `76` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `78` | `if (genlik >= ALKIS_ESIGI && (simdi - sonAlkisMs) > SOGUMA_MS) {` | Güçlü ses geldiyse ve yankı süresi geçtiyse... |
| `79` | `unsigned long fark = simdi - sonAlkisMs;` | Önceki alkışla arasındaki süreyi bul |
| `80` | `sonAlkisMs = simdi;` | Bu alkışın saatini kaydet |
| `82` | `if (alkisSayisi == 1 && fark >= CIFT_MIN_MS && fark <= CIFT_MAX_MS) {` | Doğru aralıkta 2. alkış geldiyse... |
| `83` | `lambaAcik = !lambaAcik;` | ...lambayı tersine çevir (açıksa kapat, kapalıysa aç!) |
| `84` | `digitalWrite(PIN_SOKAK_LAMBA, lambaAcik ? HIGH : LOW);` | Yeni durumu lambaya uygula |
| `85` | `alkisSayisi = 0;` | Sayacı sıfırla |
| `86` | `Serial.println(lambaAcik ? F(">> CIFT ALKIS: LAMBA ACILDI!") : F(">> CIFT ALKIS: LAMBA KAPANDI!"));` | Bilgisayara bildir |
| `87` | `} else {` | İlk alkışsa... |
| `88` | `alkisSayisi = 1;` | ...1. alkış olarak kaydet ve 2.sini bekle |
| `89` | `Serial.print(F("1. alkis (genlik="));` | Bilgi etiketi |
| `90` | `Serial.print(genlik);` | Ölçülen ses gücünü yaz |
| `91` | `Serial.println(')');` | Parantezi kapatıp alt satıra geç |
| `92` | `}` | çift alkış if/else biter |
| `93` | `}` | alkış algılama if bloğu biter |
| `95` | `if (alkisSayisi == 1 && (simdi - sonAlkisMs) > CIFT_MAX_MS) {` | 2. alkış zamanında gelmediyse... |
| `96` | `alkisSayisi = 0;` | ...1. alkışı unut, baştan başla |
| `97` | `}` | zaman aşımı if bloğu biter |
| `99` | `vuHalkaGoster(genlik);` | Rengarenk halkada canlı ses seviyesini göster |
| `101` | `ekran.clearDisplay();` | Ekranı temizle |
| `102` | `ekran.setTextSize(1);` | Küçük yazı |
| `103` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `104` | `ekran.print(F("SES / VU METRE"));` | Başlık yaz |
| `105` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `107` | `int barW = constrain(map(genlik, 0, ALKIS_ESIGI * 2, 0, 80), 0, 80);` | Ses gücünü çubuk genişliğine çevir |
| `108` | `ekran.drawRect(0, 14, 84, 11, BLACK);` | Ses çubuğu çerçevesini çiz |
| `109` | `ekran.fillRect(2, 16, barW, 7, BLACK);` | Ses kadar içini doldur |
| `111` | `int esikX = map(ALKIS_ESIGI, 0, ALKIS_ESIGI * 2, 2, 82);` | Alkış çizgisinin yerini hesapla |
| `112` | `ekran.drawFastVLine(esikX, 12, 15, BLACK);` | Dikey eşik çizgisini çiz |
| `114` | `ekran.setCursor(0, 29);` | Alt orta satır |
| `115` | `ekran.print(F("Genlik: "));` | Etiket |
| `116` | `ekran.print(genlik);` | Ses gücünü yaz |
| `118` | `ekran.setCursor(0, 39);` | En alt satır |
| `119` | `ekran.print(F("Lamba: "));` | Lamba etiketi |
| `120` | `ekran.print(lambaAcik ? F("ACIK") : F("KAPALI"));` | Lamba durumunu yaz |
| `121` | `ekran.display();` | Çizimleri ekrana gönder |
| `123` | `Serial.print(F("Genlik="));` | Bilgisayara canlı ses gücünü yaz |
| `124` | `Serial.println(genlik);` | Sayıyı yazıp alt satıra geç |
| `125` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
