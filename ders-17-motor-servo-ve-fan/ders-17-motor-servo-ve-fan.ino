/**
 * Ders 17 — Motor Bulutcuk: SG90 Mini Servo Motor ve 5V Mini Fan Kontrolü
 *
 * Sarı butonla (A3) iki mod arasında geçiş yapılır:
 *  - SERVO MODU: Potansiyometre ile 0°-180° açı kontrolü (bariyer gibi!)
 *  - FAN MODU  : LM35 sıcaklık 27°C'yi geçince fan kendiliğinden döner!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Servo.h> // SG90 servo motoru açıyla döndüren kütüphane

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11
Servo bariyerServo; // SG90 servo motor nesnesi

constexpr uint8_t PIN_MOTOR   = 6; // Motor Bulutcuk pini (Port E = D6)
constexpr uint8_t PIN_POT     = A6; // Potansiyometre pini (Port B = A6)
constexpr uint8_t PIN_LM35    = A7; // LM35 sıcaklık sensörü pini (Port D = A7)
constexpr uint8_t PIN_MOD_BTN = A3; // Sarı buton: Servo <-> Fan geçişi

constexpr float FAN_DURMA_C     = 25.0f; // Fan 25°C altına inince durur (titremeyi önleyen alt çizgi!)
constexpr float FAN_BASLANGIC_C = 27.0f; // Fan 27°C üstüne çıkınca çalışır
constexpr float FAN_TAM_HIZ_C   = 35.0f; // 35°C ve üstünde tam hız döner

bool fanModu = false; // Başlangıçta SERVO modu açık olsun
bool fanCalisiyor = false; // Fan şu an çalışıyor mu? (histerezis hafızası)
unsigned long sonBtnMs = 0; // Buton ark önleme zamanlayıcısı

float sicaklikOkuC() { // 16 ölçümün ortalamasıyla °C sıcaklık okuyan fonksiyon
  long toplam = 0; // Toplam kutusu
  (void)analogRead(PIN_LM35); // İlk okumayı at (kanal oturması için)
  for (int i = 0; i < 16; i++) { // 16 kere ölçüm al
    toplam += analogRead(PIN_LM35); // Toplama ekle
    delay(2); // 2 ms bekle
  } // for döngüsü biter
  return ((toplam / 16.0f) * 5000.0f / 1024.0f) / 10.0f; // Ortalama ADC'yi °C'ye çevir ve döndür
} // sicaklikOkuC() biter

void moduUygula(bool yeniFanModu) { // Servo ile Fan modu arasında güvenli geçiş yapan fonksiyon
  fanModu = yeniFanModu; // Yeni modu kaydet
  if (fanModu) { // Fan moduna geçiliyorsa...
    if (bariyerServo.attached()) { // Servo hala D6'ya bağlıysa...
      bariyerServo.detach(); // ...servoyu pinden ayır (PWM çalışabilsin!)
    } // if bloğu biter
    pinMode(PIN_MOTOR, OUTPUT); // D6'yı normal çıkış yap
    analogWrite(PIN_MOTOR, 0); // Fanı kapalı başlat
    Serial.println(F(">> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)")); // Bilgi yaz
  } else { // Servo moduna geçiliyorsa...
    analogWrite(PIN_MOTOR, 0); // Önce PWM çıkışını kapat
    bariyerServo.attach(PIN_MOTOR); // Servoyu D6'ya bağla
    bariyerServo.write(90); // Servoyu güvenli orta açıya (90°) al
    Serial.println(F(">> MOD: SG90 SERVO (POT -> Aci)")); // Bilgi yaz
  } // if/else biter
} // moduUygula() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_MOD_BTN, INPUT_PULLUP); // Sarı butonu giriş yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  moduUygula(false); // SERVO moduyla başla
  Serial.println(F("Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!")); // Açılış mesajı
  Serial.println(F("SARI buton (A3) ile SERVO <-> FAN gecisi yapin.")); // Talimat yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (digitalRead(PIN_MOD_BTN) == LOW && (millis() - sonBtnMs >= 300)) { // Sarı butona basıldıysa...
    sonBtnMs = millis(); // Zamanı kaydet
    moduUygula(!fanModu); // Diğer moda geç!
  } // mod buton if bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe

  if (!fanModu) { // --- SERVO MODU ---
    int pot = analogRead(PIN_POT); // Potansiyometreyi oku (0-1023)
    int aci = map(pot, 0, 1023, 0, 180); // 0-1023'ü 0°-180° açıya çevir
    bariyerServo.write(aci); // Servoyu bu açıya döndür!

    ekran.print(F("SERVO MODU")); // Başlık
    ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
    ekran.setTextSize(2); // Büyük yazı
    ekran.setCursor(16, 14); // Orta konum
    ekran.print(aci); // Açıyı büyük yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.print(F(" der")); // Derece kısaltması

    int barW = map(aci, 0, 180, 0, 80); // Açıyı çubuk genişliğine çevir
    ekran.drawRect(0, 32, 84, 6, BLACK); // Boş çubuk çerçevesi
    ekran.fillRect(2, 34, barW, 2, BLACK); // Açı kadar doldur
    ekran.setCursor(0, 40); // Alt satır
    ekran.print(F("SARI: FAN MOD")); // Mod değiştirme ipucu

    Serial.print(F("POT=")); Serial.print(pot); // Bilgisayara POT yaz
    Serial.print(F(" | Aci=")); Serial.println(aci); // Açıyı yazıp alt satıra geç
  } else { // --- FAN MODU ---
    float c = sicaklikOkuC(); // LM35'ten sıcaklığı oku
    int fanPwm = 0; // Başta fan kapalı olsun

    if (!fanCalisiyor && c >= FAN_BASLANGIC_C) { // Kapalıyken 27°C'yi geçtiyse...
      fanCalisiyor = true; // ...fanı AÇ!
    } else if (fanCalisiyor && c <= FAN_DURMA_C) { // Açıkken 25°C altına indiyse...
      fanCalisiyor = false; // ...fanı KAPAT!
    } // histerezis bloğu biter

    if (fanCalisiyor) { // Fan çalışmalıysa...
      fanPwm = constrain( // ...hızı sıcaklığa göre 110 (kalkış torku) - 255 arasında ayarla
        map((int)(c * 10), (int)(FAN_DURMA_C * 10), (int)(FAN_TAM_HIZ_C * 10), 110, 255), // 25°C..35°C -> 110..255
        110, 255 // Alt ve üst güvenlik sınırı
      ); // constrain çağrısı biter
    } // fan hız if bloğu biter
    analogWrite(PIN_MOTOR, fanPwm); // Hesaplanan hızı fana gönder
    int hizYuzde = (fanPwm == 0) ? 0 : map(fanPwm, 0, 255, 0, 100); // Hızı %0-100 olarak hesapla

    ekran.print(F("AKILLI FAN")); // Başlık
    ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
    ekran.setTextSize(2); // Büyük yazı
    ekran.setCursor(6, 13); // Orta konum
    ekran.print(c, 1); // Sıcaklığı 1 basamaklı yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.print(F("C")); // Derece simgesi

    ekran.setCursor(0, 31); // Fan hız satırı
    ekran.print(F("Fan: %")); // Etiket
    ekran.print(hizYuzde); // Yüzde hız
    ekran.print(fanPwm > 0 ? F(" ACIK") : F(" DURDU")); // Açık/durdu bilgisi

    ekran.setCursor(0, 40); // Alt satır
    ekran.print(F("SARI: SERVO")); // Mod değiştirme ipucu

    Serial.print(F("Sicaklik=")); Serial.print(c, 1); // Bilgisayara sıcaklık yaz
    Serial.print(F("C | Fan PWM=")); Serial.println(fanPwm); // Fan hızını yazıp alt satıra geç
  } // mod if/else biter

  ekran.display(); // Çizimleri ekrana gönder
  delay(80); // 80 ms bekle
} // loop() biter
