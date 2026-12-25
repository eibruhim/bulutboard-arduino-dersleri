# Ders 05 — Adreslenebilir RGB LED'ler: Robot Gözleri ve Rengarenk Halka

[⬅️ Ders 04](../ders-04-makey-dokunmatik-piyano/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 06 ➡️](../ders-06-trafik-lambasi/README.md)

## 🎯 Dersin Amacı
**WS2812B (NeoPixel)** adreslenebilir LED'lerin tek kablo üzerinden nasıl yüzlerce renk ürettiğini, **RGB / HSV renk modelini** ve `millis()` ile **akıcı, bloklamasız animasyon** yazmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Robot Gözleri** (2× WS2812B RGB LED — dahili, `D13`)
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **4× Dahili Buton** (`A0–A3`)
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| Robot Gözleri (2 LED) | Dahili | `D13` |
| **Rengarenk Bulutcuk** (4 LED) | **Port E (Mor)** | `D6` |
| Mod Butonları | Dahili | `A0` Gökkuşağı · `A3` Polis · `A2` Nefes · `A1` Kapat |

## 💡 Çalışma Mantığı
- Klasik bir RGB LED için 3 ayrı pin gerekir. **WS2812B (NeoPixel)** LED'lerin her birinin içinde minik bir sürücü çip bulunur; bu sayede **tek bir dijital pinle** her LED'e bağımsız `(R, G, B)` değeri (0–255) gönderilir!
- **`ColorHSV(ton)`** tek bir açı değeriyle (`0–65535`) gökkuşağının tüm renklerini pürüzsüz gezmeyi sağlar.
- **`gamma32()`** insan gözünün ışık hassasiyetini dengeleyerek geçişleri daha doğal yapar.

> **ℹ️ D13 Notu:** Robot gözleri `D13` pinini mavi LED ile paylaşır. Veri gönderilirken mavi LED'in hafifçe yanıp sönmesi tamamen normaldir.

## ⚠️ Sık Yapılan Hatalar
- `setBrightness(255)` ile tüm LED'leri beyaz yakmak USB portundan fazla akım çeker; eğitim projelerinde **`30–60`** arası parlaklık hem göz sağlığı hem USB güvenliği için idealdir.
- `setPixelColor()` sonrasında **`show()`** çağırmayı unutmak (değişiklik ekrana/LED'e yansımaz).
- Renkler ters görünürse (kırmızı yerine yeşil) `NEO_GRB` yerine `NEO_RGB` deneyin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `halka` üzerindeki 4 LED'i sırayla dönen tek bir beyaz nokta ("kara şimşek / yükleniyor" halkası) yapın.
2. **Orta:** Sol gözü sıcak (turuncu), sağ gözü soğuk (turkuaz) yapıp butonla göz renklerini değiştirin.
3. **Zor:** Ders 04'teki Makey pad'leriyle birleştirip her meyveye dokunduğunuzda Rengarenk halkada farklı bir renk patlaması oluşturun!

## 🔍 Kodun Adım Adım Açıklaması

- İki ayrı `Adafruit_NeoPixel` nesnesi oluşturulur: `gozler` (`D13`, 2 LED) ve `halka` (`D6`, 4 LED).
- `gokkusagiKare()`: `ColorHSV(ton)` + `gamma32()` ile pürüzsüz renk geçişi üretir.
- `loop()`: `delay()` yerine `millis()` kullandığı için animasyon çalışırken buton değişimine anında tepki verir.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-05-rgb-gozler-ve-rengarenk.ino](ders-05-rgb-gozler-ve-rengarenk.ino)

```cpp
/**
 * Ders 05 — Adreslenebilir RGB LED'ler: Robot Gözleri ve Rengarenk Halka
 *
 * Hem robotun iki renkli gözünü (D13) hem Rengarenk Bulutcuk halkasını (Port E, D6)
 * 4 farklı butonla renkli animasyonlarda çalıştırır!
 */

#include <Adafruit_NeoPixel.h> // Akıllı renkli WS2812B LED'leri süren kütüphaneyi ekle

constexpr uint8_t PIN_GOZLER    = 13; // Robotun iki renkli gözünün pin numarası (13)
constexpr uint8_t ADET_GOZLER   = 2; // Robot gözlerinde 2 adet LED var

constexpr uint8_t PIN_RENGARENK = 6; // Rengarenk Bulutcuk halkasının bağlı olduğu pin (Port E = 6)
constexpr uint8_t ADET_HALKA    = 4; // Rengarenk halkada 4 adet LED var

constexpr uint8_t PIN_BTN_YSL = A0; // Yeşil buton: gökkuşağı modu
constexpr uint8_t PIN_BTN_MVI = A1; // Mavi buton: hepsini kapat
constexpr uint8_t PIN_BTN_KRM = A2; // Kırmızı buton: nefes alma modu
constexpr uint8_t PIN_BTN_SRI = A3; // Sarı buton: polis çakarı modu

Adafruit_NeoPixel gozler(ADET_GOZLER, PIN_GOZLER, NEO_GRB + NEO_KHZ800); // Göz LED grubunu oluştur
Adafruit_NeoPixel halka(ADET_HALKA, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // Halka LED grubunu oluştur

enum AnimasyonModu { MOD_GOKKUSAGI, MOD_POLIS, MOD_NEFES, MOD_KAPALI }; // Seçebileceğimiz 4 modun isimleri
AnimasyonModu aktifMod = MOD_GOKKUSAGI; // Başlangıçta gökkuşağı modu açık olsun

uint16_t renkAci = 0; // Gökkuşağı renk çemberindeki şu anki açı (0-65535)
unsigned long sonKareMs = 0; // Son animasyon karesinin zamanını tutar

void hepsiniGoster() { // Hazırlanan renkleri hem gözlere hem halkaya gönderen fonksiyon
  gozler.show(); // Robot gözlerindeki renkleri güncelle
  halka.show(); // Rengarenk halkadaki renkleri güncelle
} // hepsiniGoster() biter

void hepsiniTemizle() { // Bütün LED'leri söndüren fonksiyon
  gozler.clear(); // Göz hafızasını sıfırla (siyah = kapalı)
  halka.clear(); // Halka hafızasını sıfırla (siyah = kapalı)
  hepsiniGoster(); // Söndürme emrini LED'lere gönder
} // hepsiniTemizle() biter

void gokkusagiKare() { // Gökkuşağı animasyonunun tek bir karesini çizen fonksiyon
  for (uint8_t i = 0; i < ADET_GOZLER; i++) { // 2 göz için dön
    uint16_t ton = renkAci + (i * 32768UL / ADET_GOZLER); // Her göze farklı renk tonu ver
    gozler.setPixelColor(i, gozler.gamma32(gozler.ColorHSV(ton))); // Yumuşak gökkuşağı rengini göze ata
  } // göz döngüsü biter
  for (uint8_t i = 0; i < ADET_HALKA; i++) { // 4 halka LED'i için dön
    uint16_t ton = renkAci + (i * 65536UL / ADET_HALKA); // Halkadaki her LED'e sırayla renk dağıt
    halka.setPixelColor(i, halka.gamma32(halka.ColorHSV(ton))); // Yumuşak gökkuşağı rengini LED'e ata
  } // halka döngüsü biter
  hepsiniGoster(); // Tüm yeni renkleri aynı anda göster
  renkAci += 512; // Bir sonraki kare için renk çemberini biraz döndür
} // gokkusagiKare() biter

void polisKare(bool faz) { // Kırmızı-mavi polis ışığı çakan fonksiyon
  uint32_t solRenk = faz ? halka.Color(255, 0, 0) : halka.Color(0, 0, 255); // Faz doğruysa kırmızı, yanlışsa mavi
  uint32_t sagRenk = faz ? halka.Color(0, 0, 255) : halka.Color(255, 0, 0); // Sağ taraf hep solun tersi renk!

  gozler.setPixelColor(0, solRenk); // Sol göze sol rengi ver
  gozler.setPixelColor(1, sagRenk); // Sağ göze sağ rengi ver

  halka.setPixelColor(0, solRenk); // Halkanın 1. LED'ine sol rengi ver
  halka.setPixelColor(1, solRenk); // Halkanın 2. LED'ine sol rengi ver
  halka.setPixelColor(2, sagRenk); // Halkanın 3. LED'ine sağ rengi ver
  halka.setPixelColor(3, sagRenk); // Halkanın 4. LED'ine sağ rengi ver
  hepsiniGoster(); // Çakar renklerini LED'lere gönder
} // polisKare() biter

void nefesKare(uint8_t adim) { // Ateş gibi yavaşça parlayıp sönen efekt
  uint8_t seviye = (adim < 128) ? (adim * 2) : ((255 - adim) * 2); // 0->254->0 üçgen dalga parlaklık
  uint32_t renk = halka.Color(seviye, seviye / 4, 0); // Sıcak turuncu/kehribar rengi oluştur
  for (uint8_t i = 0; i < ADET_GOZLER; i++) gozler.setPixelColor(i, renk); // İki göze aynı rengi ver
  for (uint8_t i = 0; i < ADET_HALKA; i++)  halka.setPixelColor(i, renk); // 4 halka LED'ine aynı rengi ver
  hepsiniGoster(); // Nefes rengini LED'lere gönder
} // nefesKare() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat

  pinMode(PIN_BTN_YSL, INPUT_PULLUP); // Yeşil butonu giriş yap
  pinMode(PIN_BTN_MVI, INPUT_PULLUP); // Mavi butonu giriş yap
  pinMode(PIN_BTN_KRM, INPUT_PULLUP); // Kırmızı butonu giriş yap
  pinMode(PIN_BTN_SRI, INPUT_PULLUP); // Sarı butonu giriş yap

  gozler.begin(); // Robot gözlerini başlat
  halka.begin(); // Rengarenk halkayı başlat

  gozler.setBrightness(40); // USB dostu olması ve göz kamaştırmaması için parlaklık 40/255
  halka.setBrightness(40); // Halka parlaklığını da 40/255 yap
  hepsiniTemizle(); // Başlangıçta temiz (kapalı) başla

  Serial.println(F("Ders 05: Robot Gozleri + Rengarenk Bulutcuk hazir!")); // Açılış mesajını yaz
  Serial.println(F("Yesil=Gokkusagi, Sari=Polis, Kirmizi=Nefes, Mavi=Kapat")); // Tuş görevlerini yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (digitalRead(PIN_BTN_YSL) == LOW) { aktifMod = MOD_GOKKUSAGI; } // Yeşile basıldıysa gökkuşağına geç
  if (digitalRead(PIN_BTN_SRI) == LOW) { aktifMod = MOD_POLIS; } // Sarıya basıldıysa polis çakarına geç
  if (digitalRead(PIN_BTN_KRM) == LOW) { aktifMod = MOD_NEFES; } // Kırmızıya basıldıysa nefes efektine geç
  if (digitalRead(PIN_BTN_MVI) == LOW) { aktifMod = MOD_KAPALI; hepsiniTemizle(); } // Maviye basıldıysa kapat

  unsigned long simdi = millis(); // Kartın saatinden şu anki süreyi oku
  static bool polisFaz = false; // Polis çakarı sırası (turuncu-mavi değişimi için hatırlanır)
  static uint8_t nefesAdim = 0; // Nefes efektinin o anki adımı (0-255, kendi kendine başa döner)

  switch (aktifMod) { // Hangi mod aktifse sadece o bölümü çalıştır
    case MOD_GOKKUSAGI: // Gökkuşağı modu seçiliyse
      if (simdi - sonKareMs >= 25) { // Her 25 ms'de bir yeni kare çiz
        sonKareMs = simdi; // Son kare zamanını güncelle
        gokkusagiKare(); // Gökkuşağını 1 adım ilerlet
      } // zaman if bloğu biter
      break; // switch'ten çık
    case MOD_POLIS: // Polis çakarı seçiliyse
      if (simdi - sonKareMs >= 160) { // Her 160 ms'de bir renkleri değiştir
        sonKareMs = simdi; // Son kare zamanını güncelle
        polisFaz = !polisFaz; // Fazı ters çevir (true <-> false)
        polisKare(polisFaz); // Yeni çakar karesini çiz
      } // zaman if bloğu biter
      break; // switch'ten çık
    case MOD_NEFES: // Nefes alma modu seçiliyse
      if (simdi - sonKareMs >= 20) { // Her 20 ms'de bir parlaklığı değiştir
        sonKareMs = simdi; // Son kare zamanını güncelle
        nefesKare(nefesAdim++); // Efekti çiz ve adımı 1 artır
      } // zaman if bloğu biter
      break; // switch'ten çık
    case MOD_KAPALI: // Kapalı mod seçiliyse
      break; // Hiçbir şey yapma
  } // switch bloğu biter
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `100` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_NeoPixel.h>` | Akıllı renkli WS2812B LED'leri süren kütüphaneyi ekle |
| `10` | `constexpr uint8_t PIN_GOZLER    = 13;` | Robotun iki renkli gözünün pin numarası (13) |
| `11` | `constexpr uint8_t ADET_GOZLER   = 2;` | Robot gözlerinde 2 adet LED var |
| `13` | `constexpr uint8_t PIN_RENGARENK = 6;` | Rengarenk Bulutcuk halkasının bağlı olduğu pin (Port E = 6) |
| `14` | `constexpr uint8_t ADET_HALKA    = 4;` | Rengarenk halkada 4 adet LED var |
| `16` | `constexpr uint8_t PIN_BTN_YSL = A0;` | Yeşil buton: gökkuşağı modu |
| `17` | `constexpr uint8_t PIN_BTN_MVI = A1;` | Mavi buton: hepsini kapat |
| `18` | `constexpr uint8_t PIN_BTN_KRM = A2;` | Kırmızı buton: nefes alma modu |
| `19` | `constexpr uint8_t PIN_BTN_SRI = A3;` | Sarı buton: polis çakarı modu |
| `21` | `Adafruit_NeoPixel gozler(ADET_GOZLER, PIN_GOZLER, NEO_GRB + NEO_KHZ800);` | Göz LED grubunu oluştur |
| `22` | `Adafruit_NeoPixel halka(ADET_HALKA, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);` | Halka LED grubunu oluştur |
| `24` | `enum AnimasyonModu { MOD_GOKKUSAGI, MOD_POLIS, MOD_NEFES, MOD_KAPALI };` | Seçebileceğimiz 4 modun isimleri |
| `25` | `AnimasyonModu aktifMod = MOD_GOKKUSAGI;` | Başlangıçta gökkuşağı modu açık olsun |
| `27` | `uint16_t renkAci = 0;` | Gökkuşağı renk çemberindeki şu anki açı (0-65535) |
| `28` | `unsigned long sonKareMs = 0;` | Son animasyon karesinin zamanını tutar |
| `30` | `void hepsiniGoster() {` | Hazırlanan renkleri hem gözlere hem halkaya gönderen fonksiyon |
| `31` | `gozler.show();` | Robot gözlerindeki renkleri güncelle |
| `32` | `halka.show();` | Rengarenk halkadaki renkleri güncelle |
| `33` | `}` | hepsiniGoster() biter |
| `35` | `void hepsiniTemizle() {` | Bütün LED'leri söndüren fonksiyon |
| `36` | `gozler.clear();` | Göz hafızasını sıfırla (siyah = kapalı) |
| `37` | `halka.clear();` | Halka hafızasını sıfırla (siyah = kapalı) |
| `38` | `hepsiniGoster();` | Söndürme emrini LED'lere gönder |
| `39` | `}` | hepsiniTemizle() biter |
| `41` | `void gokkusagiKare() {` | Gökkuşağı animasyonunun tek bir karesini çizen fonksiyon |
| `42` | `for (uint8_t i = 0; i < ADET_GOZLER; i++) {` | 2 göz için dön |
| `43` | `uint16_t ton = renkAci + (i * 32768UL / ADET_GOZLER);` | Her göze farklı renk tonu ver |
| `44` | `gozler.setPixelColor(i, gozler.gamma32(gozler.ColorHSV(ton)));` | Yumuşak gökkuşağı rengini göze ata |
| `45` | `}` | göz döngüsü biter |
| `46` | `for (uint8_t i = 0; i < ADET_HALKA; i++) {` | 4 halka LED'i için dön |
| `47` | `uint16_t ton = renkAci + (i * 65536UL / ADET_HALKA);` | Halkadaki her LED'e sırayla renk dağıt |
| `48` | `halka.setPixelColor(i, halka.gamma32(halka.ColorHSV(ton)));` | Yumuşak gökkuşağı rengini LED'e ata |
| `49` | `}` | halka döngüsü biter |
| `50` | `hepsiniGoster();` | Tüm yeni renkleri aynı anda göster |
| `51` | `renkAci += 512;` | Bir sonraki kare için renk çemberini biraz döndür |
| `52` | `}` | gokkusagiKare() biter |
| `54` | `void polisKare(bool faz) {` | Kırmızı-mavi polis ışığı çakan fonksiyon |
| `55` | `uint32_t solRenk = faz ? halka.Color(255, 0, 0) : halka.Color(0, 0, 255);` | Faz doğruysa kırmızı, yanlışsa mavi |
| `56` | `uint32_t sagRenk = faz ? halka.Color(0, 0, 255) : halka.Color(255, 0, 0);` | Sağ taraf hep solun tersi renk! |
| `58` | `gozler.setPixelColor(0, solRenk);` | Sol göze sol rengi ver |
| `59` | `gozler.setPixelColor(1, sagRenk);` | Sağ göze sağ rengi ver |
| `61` | `halka.setPixelColor(0, solRenk);` | Halkanın 1. LED'ine sol rengi ver |
| `62` | `halka.setPixelColor(1, solRenk);` | Halkanın 2. LED'ine sol rengi ver |
| `63` | `halka.setPixelColor(2, sagRenk);` | Halkanın 3. LED'ine sağ rengi ver |
| `64` | `halka.setPixelColor(3, sagRenk);` | Halkanın 4. LED'ine sağ rengi ver |
| `65` | `hepsiniGoster();` | Çakar renklerini LED'lere gönder |
| `66` | `}` | polisKare() biter |
| `68` | `void nefesKare(uint8_t adim) {` | Ateş gibi yavaşça parlayıp sönen efekt |
| `69` | `uint8_t seviye = (adim < 128) ? (adim * 2) : ((255 - adim) * 2);` | 0->254->0 üçgen dalga parlaklık |
| `70` | `uint32_t renk = halka.Color(seviye, seviye / 4, 0);` | Sıcak turuncu/kehribar rengi oluştur |
| `71` | `for (uint8_t i = 0; i < ADET_GOZLER; i++) gozler.setPixelColor(i, renk);` | İki göze aynı rengi ver |
| `72` | `for (uint8_t i = 0; i < ADET_HALKA; i++)  halka.setPixelColor(i, renk);` | 4 halka LED'ine aynı rengi ver |
| `73` | `hepsiniGoster();` | Nefes rengini LED'lere gönder |
| `74` | `}` | nefesKare() biter |
| `76` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `77` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `79` | `pinMode(PIN_BTN_YSL, INPUT_PULLUP);` | Yeşil butonu giriş yap |
| `80` | `pinMode(PIN_BTN_MVI, INPUT_PULLUP);` | Mavi butonu giriş yap |
| `81` | `pinMode(PIN_BTN_KRM, INPUT_PULLUP);` | Kırmızı butonu giriş yap |
| `82` | `pinMode(PIN_BTN_SRI, INPUT_PULLUP);` | Sarı butonu giriş yap |
| `84` | `gozler.begin();` | Robot gözlerini başlat |
| `85` | `halka.begin();` | Rengarenk halkayı başlat |
| `87` | `gozler.setBrightness(40);` | USB dostu olması ve göz kamaştırmaması için parlaklık 40/255 |
| `88` | `halka.setBrightness(40);` | Halka parlaklığını da 40/255 yap |
| `89` | `hepsiniTemizle();` | Başlangıçta temiz (kapalı) başla |
| `91` | `Serial.println(F("Ders 05: Robot Gozleri + Rengarenk Bulutcuk hazir!"));` | Açılış mesajını yaz |
| `92` | `Serial.println(F("Yesil=Gokkusagi, Sari=Polis, Kirmizi=Nefes, Mavi=Kapat"));` | Tuş görevlerini yaz |
| `93` | `}` | setup() biter |
| `95` | `void loop() {` | Sürekli tekrar eder |
| `96` | `if (digitalRead(PIN_BTN_YSL) == LOW) { aktifMod = MOD_GOKKUSAGI; }` | Yeşile basıldıysa gökkuşağına geç |
| `97` | `if (digitalRead(PIN_BTN_SRI) == LOW) { aktifMod = MOD_POLIS; }` | Sarıya basıldıysa polis çakarına geç |
| `98` | `if (digitalRead(PIN_BTN_KRM) == LOW) { aktifMod = MOD_NEFES; }` | Kırmızıya basıldıysa nefes efektine geç |
| `99` | `if (digitalRead(PIN_BTN_MVI) == LOW) { aktifMod = MOD_KAPALI; hepsiniTemizle(); }` | Maviye basıldıysa kapat |
| `101` | `unsigned long simdi = millis();` | Kartın saatinden şu anki süreyi oku |
| `102` | `static bool polisFaz = false;` | Polis çakarı sırası (turuncu-mavi değişimi için hatırlanır) |
| `103` | `static uint8_t nefesAdim = 0;` | Nefes efektinin o anki adımı (0-255, kendi kendine başa döner) |
| `105` | `switch (aktifMod) {` | Hangi mod aktifse sadece o bölümü çalıştır |
| `106` | `case MOD_GOKKUSAGI:` | Gökkuşağı modu seçiliyse |
| `107` | `if (simdi - sonKareMs >= 25) {` | Her 25 ms'de bir yeni kare çiz |
| `108` | `sonKareMs = simdi;` | Son kare zamanını güncelle |
| `109` | `gokkusagiKare();` | Gökkuşağını 1 adım ilerlet |
| `110` | `}` | zaman if bloğu biter |
| `111` | `break;` | switch'ten çık |
| `112` | `case MOD_POLIS:` | Polis çakarı seçiliyse |
| `113` | `if (simdi - sonKareMs >= 160) {` | Her 160 ms'de bir renkleri değiştir |
| `114` | `sonKareMs = simdi;` | Son kare zamanını güncelle |
| `115` | `polisFaz = !polisFaz;` | Fazı ters çevir (true <-> false) |
| `116` | `polisKare(polisFaz);` | Yeni çakar karesini çiz |
| `117` | `}` | zaman if bloğu biter |
| `118` | `break;` | switch'ten çık |
| `119` | `case MOD_NEFES:` | Nefes alma modu seçiliyse |
| `120` | `if (simdi - sonKareMs >= 20) {` | Her 20 ms'de bir parlaklığı değiştir |
| `121` | `sonKareMs = simdi;` | Son kare zamanını güncelle |
| `122` | `nefesKare(nefesAdim++);` | Efekti çiz ve adımı 1 artır |
| `123` | `}` | zaman if bloğu biter |
| `124` | `break;` | switch'ten çık |
| `125` | `case MOD_KAPALI:` | Kapalı mod seçiliyse |
| `126` | `break;` | Hiçbir şey yapma |
| `127` | `}` | switch bloğu biter |
| `128` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 05: Robot Gozleri + Rengarenk Bulutcuk hazir!
Yesil=Gokkusagi, Sari=Polis, Kirmizi=Nefes, Mavi=Kapat
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Renkler yeşil/kırmızı ters görünürse `NEO_GRB` yerine `NEO_RGB` yazın.
- USB'den beslerken parlaklığı `30–60` arasında tutmak kartı ve gözleri korur.

---

[⬅️ Ders 04](../ders-04-makey-dokunmatik-piyano/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 06 ➡️](../ders-06-trafik-lambasi/README.md)
