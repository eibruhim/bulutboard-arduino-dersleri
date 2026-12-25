/**
 * Ders 12 — Sıvı Algılayıcı Bulutcuk ile Su Seviyesi ve Taşma Alarmı
 *
 * Bir bardaktaki/depodaki suyun seviyesini ölçer, ekranda canlı olarak
 * dolan bir su deposu çizer ve taşma tehlikesinde alarm verir!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Trafik lambası LED sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_SIVI   = A7; // Sıvı algılayıcı pini (Port D = A7, sadece analog!)
constexpr uint8_t PIN_TRAFIK = 6; // Trafik lambası pini (Port E = D6)
constexpr uint8_t PIN_BUZZER = 2; // Taşma alarmı buzzer pini (2)

Adafruit_NeoPixel trafik(3, PIN_TRAFIK, NEO_GRB + NEO_KHZ800); // 3'lü trafik lambasını tanıt

constexpr int SIVI_MAKS_ADC = 620; // Sensör suya tam batınca okunan en yüksek sayı

unsigned long sonAlarmMs = 0; // Son alarm sesinin zamanını tutar

int siviOku() { // 10 ölçümün ortalamasını alan fonksiyon
  long toplam = 0; // Toplam kutusu
  for (int i = 0; i < 10; i++) { // 10 kere ölçüm al
    toplam += analogRead(PIN_SIVI); // Her ölçümü toplama ekle
    delay(3); // 3 ms bekle
  } // for döngüsü biter
  return (int)(toplam / 10); // Ortalamayı döndür
} // siviOku() biter

void trafikGoster(bool krm, bool sri, bool ysl) { // Trafik lambasındaki 3 ışığı kontrol eden fonksiyon
  trafik.setPixelColor(0, krm ? trafik.Color(255, 0, 0)   : 0); // Üst kırmızı
  trafik.setPixelColor(1, sri ? trafik.Color(255, 160, 0) : 0); // Orta sarı
  trafik.setPixelColor(2, ysl ? trafik.Color(0, 255, 0)   : 0); // Alt yeşil
  trafik.show(); // Renkleri lambaya gönder
} // trafikGoster() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  trafik.begin(); // Trafik lambasını başlat
  trafik.setBrightness(50); // Parlaklığı 50/255 yap
  trafikGoster(false, false, false); // Başta bütün lambalar kapalı

  Serial.println(F("Ders 12: Su Seviyesi ve Tasma Alarmi hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  int ham = siviOku(); // Ortalama sıvı sensörü sayısını oku
  int yuzde = constrain(map(ham, 40, SIVI_MAKS_ADC, 0, 100), 0, 100); // %0-100 su seviyesine çevir

  const char* durum = "BOS"; // Başlangıç durum etiketi
  bool flas = ((millis() / 250) % 2 == 0); // Çeyrek saniyede bir true/false değişen flaş anahtarı

  if (yuzde < 5) { // %5'ten azsa...
    durum = "BOS"; // "BOS"
    trafikGoster(false, false, false); // Bütün ışıklar kapalı
    noTone(PIN_BUZZER); // Alarm kapalı
  } else if (yuzde < 35) { // %5 - %34 arasıysa...
    durum = "DUSUK"; // "DUSUK"
    trafikGoster(false, false, true); // Sadece yeşil yanar
    noTone(PIN_BUZZER); // Alarm kapalı
  } else if (yuzde < 65) { // %35 - %64 arasıysa...
    durum = "ORTA"; // "ORTA"
    trafikGoster(false, true, true); // Yeşil + sarı yanar
    noTone(PIN_BUZZER); // Alarm kapalı
  } else if (yuzde < 85) { // %65 - %84 arasıysa...
    durum = "YUKSEK"; // "YUKSEK"
    trafikGoster(false, true, false); // Sadece sarı yanar (dikkat!)
    noTone(PIN_BUZZER); // Alarm kapalı
  } else { // %85 ve üstüyse taşma riski!
    durum = "TASMA!"; // "TASMA!"
    trafikGoster(flas, false, false); // Kırmızı ışık yanıp söner
    if (millis() - sonAlarmMs >= 500) { // Yarım saniyede bir alarm çal
      sonAlarmMs = millis(); // Zamanı güncelle
      tone(PIN_BUZZER, flas ? 1600 : 1100, 180); // İki farklı tonda siren sesi ver
    } // alarm zaman if bloğu biter
  } // seviye karar bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("SU DEPOSU")); // Başlık
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

  ekran.drawRect(4, 12, 26, 34, BLACK); // Sol tarafta boş su deposu kutusu çiz
  int dolulukH = map(yuzde, 0, 100, 0, 30); // Su yüzdesini kutu içi yüksekliğe çevir
  if (dolulukH > 0) { // Biraz su varsa...
    ekran.fillRect(6, 44 - dolulukH, 22, dolulukH, BLACK); // ...aşağıdan yukarıya doğru siyah doldur!
  } // if bloğu biter

  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(36, 13); // Deponun sağına geç
  ekran.print(yuzde); // Yüzde sayısını büyük yaz
  ekran.setTextSize(1); // Küçük yazı
  ekran.print(F("%")); // % işareti ekle

  ekran.setCursor(36, 31); // Alt satıra in
  ekran.print(durum); // Durum kelimesini yaz

  ekran.setCursor(36, 40); // En alt satır
  ekran.print(F("ADC:")); // Ham değer etiketi
  ekran.print(ham); // Ham ADC sayısını yaz
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("ADC=")); // Bilgisayara ADC etiketi
  Serial.print(ham); // Ham sayı
  Serial.print(F(" | Seviye=%")); // Seviye etiketi
  Serial.print(yuzde); // Yüzde
  Serial.print(F(" | Durum=")); // Durum etiketi
  Serial.println(durum); // Durum yazıp alt satıra geç

  delay(200); // 0.2 saniye bekle
} // loop() biter
