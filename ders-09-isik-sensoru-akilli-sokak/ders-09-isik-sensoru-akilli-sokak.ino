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
