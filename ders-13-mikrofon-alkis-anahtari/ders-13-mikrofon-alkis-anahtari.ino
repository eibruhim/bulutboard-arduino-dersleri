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
