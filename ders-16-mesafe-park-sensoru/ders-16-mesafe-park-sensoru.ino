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
