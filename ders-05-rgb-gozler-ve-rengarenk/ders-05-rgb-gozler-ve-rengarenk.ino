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
