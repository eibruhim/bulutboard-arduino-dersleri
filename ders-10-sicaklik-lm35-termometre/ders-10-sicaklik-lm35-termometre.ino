/**
 * Ders 10 — Sıcaklık Bulutcuk (LM35) ile Dijital Termometre
 *
 * Oda sıcaklığını °C olarak ölçer, Nokia 5110 ekranda büyük sayıyla
 * gösterir ve Rengarenk halkayı sıcaklığa göre renklendirir!
 */

#include <Adafruit_GFX.h> // Ekrana şekil ve yazı çizen yardımcı kütüphane
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücü kütüphanesi
#include <Adafruit_NeoPixel.h> // Rengarenk halkayı yöneten kütüphane

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_LM35      = A6; // LM35 sıcaklık sensörü pini (Port B = A6)
constexpr uint8_t PIN_RENGARENK = 6; // Rengarenk halka pini (Port E = D6)
constexpr uint8_t PIN_BUZZER    = 2; // Yüksek sıcaklık alarmı için buzzer (2)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li Rengarenk halkayı tanıt

constexpr float ALARM_ESIGI_C   = 32.0f; // 32 derece ve üstünde alarm çalsın!
constexpr uint8_t ORNEK_SAYISI  = 32; // Titremesiz ölçüm için 32 kez ölçüp ortalama al

float minSicaklik = 999.0f; // En düşük sıcaklığı yakalamak için başta çok büyük sayı koy
float maxSicaklik = -999.0f; // En yüksek sıcaklığı yakalamak için başta çok küçük sayı koy
unsigned long sonAlarmMs = 0; // Son alarm sesinin çaldığı an

float sicaklikOkuC() { // LM35'ten ortalama °C sıcaklık okuyan fonksiyon
  long toplam = 0; // 32 ölçümün toplamını tutar
  (void)analogRead(PIN_LM35); // İlk okumayı at (sensör kanalı yeni seçilince oturması için)
  for (uint8_t i = 0; i < ORNEK_SAYISI; i++) { // 32 kere ölçüm yap
    toplam += analogRead(PIN_LM35); // Ölçülen sayıyı toplama ekle
    delay(2); // Ölçümler arasında 2 ms bekle
  } // for döngüsü biter
  float ortalamaAdc = (float)toplam / ORNEK_SAYISI; // Toplamı 32'ye bölerek ortalama bul
  float voltajMv = (ortalamaAdc * 5000.0f) / 1024.0f; // Ortalama sayıyı milivolt'a (mV) çevir
  return voltajMv / 10.0f; // LM35 her 1°C'de 10 mV verir -> 10'a bölünce derece olur!
} // sicaklikOkuC() biter

void renkAyarla(uint8_t r, uint8_t g, uint8_t b) { // Halkanın 4 LED'ini tek renge boyayan fonksiyon
  uint32_t renk = halka.Color(r, g, b); // Kırmızı, Yeşil, Mavi değerlerini tek renge paketle
  for (uint8_t i = 0; i < 4; i++) { // 4 LED için dön
    halka.setPixelColor(i, renk); // Rengi LED'e ata
  } // for döngüsü biter
  halka.show(); // Rengi halkaya gönder
} // renkAyarla() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Nokia 5110 ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextColor(BLACK); // Yazıyı siyah yap
  ekran.setCursor(9, 16); // Yazı başlangıç noktasını ayarla
  ekran.println(F("LM35 TERMO.")); // Açılış başlığını yaz
  ekran.display(); // Ekranda göster

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(35); // Parlaklığı 35/255 yap
  halka.clear(); // Halka hafızasını temizle
  halka.show(); // Halkayı kapat
  delay(800); // Açılış yazısı 0.8 sn görünsün
} // setup() biter

void loop() { // Sürekli tekrar eder
  float sicaklikC = sicaklikOkuC(); // Güncel sıcaklığı ölç

  if (sicaklikC < minSicaklik) minSicaklik = sicaklikC; // Yeni rekor soğuksa kaydet
  if (sicaklikC > maxSicaklik) maxSicaklik = sicaklikC; // Yeni rekor sıcaksa kaydet

  const char* durumMetin = "IDEAL"; // Başlangıç durum yazısı
  if (sicaklikC < 20.0f) { // 20 derecenin altındaysa...
    renkAyarla(0, 80, 255); // ...halkayı soğuk mavi yap
    durumMetin = "SOGUK"; // Durumu "SOGUK" yaz
  } else if (sicaklikC < 27.0f) { // 20 ile 27 derece arasındaysa...
    renkAyarla(0, 220, 40); // ...halkayı ferah yeşil yap
    durumMetin = "IDEAL"; // Durumu "IDEAL" yaz
  } else if (sicaklikC < ALARM_ESIGI_C) { // 27 ile 32 derece arasındaysa...
    renkAyarla(255, 160, 0); // ...halkayı ılık sarı yap
    durumMetin = "ILIK"; // Durumu "ILIK" yaz
  } else { // 32 derece veya daha sıcaksa...
    renkAyarla(255, 0, 0); // ...halkayı kırmızı yap!
    durumMetin = "SICAK!"; // Durumu "SICAK!" yaz
    if (millis() - sonAlarmMs >= 1000) { // Saniyede en fazla 1 kere bip çal
      sonAlarmMs = millis(); // Son alarm zamanını güncelle
      tone(PIN_BUZZER, 1400, 120); // Tiz kısa uyarı sesi ver
    } // alarm zaman if bloğu biter
  } // sıcaklık karar bloğu biter

  ekran.clearDisplay(); // Ekranı yeni çizim için temizle
  ekran.setTextSize(1); // Küçük yazı boyutu
  ekran.setCursor(0, 0); // En sol üst köşe
  ekran.print(F("ISI: ")); // Üst başlığı yaz
  ekran.print(durumMetin); // Yanına durumu yaz (SOGUK/IDEAL/ILIK/SICAK!)
  ekran.drawFastHLine(0, 9, 84, BLACK); // Başlık altına çizgi çek

  ekran.setTextSize(2); // Büyük yazı boyutu
  ekran.setCursor(6, 13); // Ortaya yakın konumlan
  ekran.print(sicaklikC, 1); // Sıcaklığı virgülden sonra 1 basamakla yaz
  ekran.setTextSize(1); // Tekrar küçük boyuta dön
  ekran.print(F("C")); // Derece simgesi yerine C harfi yaz

  int barGenislik = constrain(map((int)(sicaklikC * 10), 100, 450, 0, 78), 0, 78); // 10-45°C'yi çubuk genişliğine çevir
  ekran.drawRect(2, 31, 80, 7, BLACK); // Boş çubuk çerçevesini çiz
  ekran.fillRect(3, 32, barGenislik, 5, BLACK); // Sıcaklık kadar içini siyah doldur

  ekran.setCursor(0, 40); // Alt satır sol
  ekran.print(F("Mn:")); // Minimum etiketi
  ekran.print(minSicaklik, 0); // En düşük sıcaklığı tam sayı yaz
  ekran.setCursor(44, 40); // Alt satır sağ
  ekran.print(F("Mx:")); // Maksimum etiketi
  ekran.print(maxSicaklik, 0); // En yüksek sıcaklığı tam sayı yaz
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("Sicaklik: ")); // Bilgisayara sıcaklık etiketini yaz
  Serial.print(sicaklikC, 1); // Sıcaklık değerini yaz
  Serial.print(F(" C | Min=")); // Min etiketini yaz
  Serial.print(minSicaklik, 1); // Min değerini yaz
  Serial.print(F(" | Max=")); // Max etiketini yaz
  Serial.println(maxSicaklik, 1); // Max değerini yazıp alt satıra geç

  delay(400); // Bir sonraki ölçüm için 0.4 saniye bekle
} // loop() biter
