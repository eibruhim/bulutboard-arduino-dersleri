/**
 * Ekstra Proje 03 — Evrensel Analog Sensör Kalibrasyon Aracı
 *
 * Herhangi bir analog sensörün en küçük (Min), en büyük (Max),
 * anlık voltaj ve önerilen orta eşik değerini canlı olarak gösterir!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_SEC_BTN   = A3; // Sarı buton: ölçülen pini değiştir
constexpr uint8_t PIN_SIFIR_BTN = A1; // Mavi buton: Min/Max kayıtlarını sıfırla
constexpr uint8_t PIN_BUZZER    = 2; // Onay bip sesi için buzzer (2)

constexpr uint8_t ANALOG_PINLER[4] = {A6, A7, A4, A5}; // Sırayla gezilecek 4 analog pin
const char* const PIN_ETIKET[4]    = {"PORT B (A6)", "PORT D (A7)", "PORT C (A4)", "PORT C (A5)"}; // Pinlerin port adları

uint8_t seciliIdx = 0; // Başlangıçta Port B (A6) seçili olsun
int minDeger = 1023; // En düşük okumayı yakalamak için en büyük değerden başla
int maxDeger = 0; // En yüksek okumayı yakalamak için en küçük değerden başla
unsigned long sonBtnMs = 0; // Buton ark önleme zamanı
unsigned long sonRaporMs = 0; // Ekran ve Seri Monitör güncelleme zamanı

void istatistikSifirla() { // Min ve Max değerlerini sıfırlayan fonksiyon
  minDeger = 1023; // Minimumu yeniden başa al
  maxDeger = 0; // Maksimumu yeniden başa al
  tone(PIN_BUZZER, 900, 60); // Kısa onay sesi
  Serial.print(F(">> Sifirlandi: ")); // Bilgisayara etiket
  Serial.println(PIN_ETIKET[seciliIdx]); // Hangi pin sıfırlandı yaz
} // istatistikSifirla() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SEC_BTN, INPUT_PULLUP); // Sarı buton giriş
  pinMode(PIN_SIFIR_BTN, INPUT_PULLUP); // Mavi buton giriş
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  Serial.println(F("Ekstra 03: Sensor Kalibrasyon Araci hazir!")); // Açılış mesajı
  Serial.println(F("Sari(A3)=Pin degistir | Mavi(A1)=Min/Max sifirla")); // Kullanım talimatı
  Serial.println(F("Anlik\tMin\tMax\tEsik")); // Serial Plotter sütun başlıkları
} // setup() biter

void loop() { // Sürekli tekrar eder
  unsigned long simdi = millis(); // Kartın saatini oku

  if (digitalRead(PIN_SEC_BTN) == LOW && (simdi - sonBtnMs >= 280)) { // Sarı butona basıldıysa...
    sonBtnMs = simdi; // Zamanı kaydet
    seciliIdx = (seciliIdx + 1) % 4; // Bir sonraki analog pine geç (0->1->2->3->0)
    istatistikSifirla(); // Yeni pin için Min/Max sıfırla
  } // pin seç if bloğu biter
  if (digitalRead(PIN_SIFIR_BTN) == LOW && (simdi - sonBtnMs >= 280)) { // Mavi butona basıldıysa...
    sonBtnMs = simdi; // Zamanı kaydet
    istatistikSifirla(); // Aynı pinin Min/Max kaydını temizle
  } // sıfırla if bloğu biter

  uint8_t pin = ANALOG_PINLER[seciliIdx]; // Şu an seçili pin numarası
  (void)analogRead(pin); // İlk okumayı at (kanal oturması için)
  long toplam = 0; // Toplam kutusu
  for (uint8_t i = 0; i < 8; i++) { // 8 ölçüm al
    toplam += analogRead(pin); // Toplama ekle
  } // for döngüsü biter
  int anlik = (int)(toplam / 8); // Kararlı ortalama değer

  if (anlik < minDeger) minDeger = anlik; // Yeni en düşük değer bulunduysa kaydet
  if (anlik > maxDeger) maxDeger = anlik; // Yeni en yüksek değer bulunduysa kaydet

  int ortaEsik = (minDeger + maxDeger) / 2; // İki ucun tam ortasını eşik olarak öner!
  long voltajMv = (long)anlik * 5000L / 1023L; // Anlık sayıyı milivolt'a (mV) çevir

  if (simdi - sonRaporMs >= 150) { // Her 150 ms'de bir güncelle
    sonRaporMs = simdi; // Zamanı kaydet

    Serial.print(anlik);    Serial.print('\t'); // Anlık değer + sekme
    Serial.print(minDeger); Serial.print('\t'); // En düşük değer + sekme
    Serial.print(maxDeger); Serial.print('\t'); // En yüksek değer + sekme
    Serial.println(ortaEsik); // Önerilen orta eşik ve alt satır

    ekran.clearDisplay(); // Ekranı temizle
    ekran.setTextSize(1); // Küçük yazı
    ekran.setCursor(0, 0); // Sol üst köşe
    ekran.print(PIN_ETIKET[seciliIdx]); // Seçili port adını yaz
    ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

    ekran.setTextSize(2); // Büyük yazı
    ekran.setCursor(0, 12); // Sol orta
    ekran.print(anlik); // Anlık ADC sayısını büyük yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.setCursor(50, 16); // Sağ orta
    ekran.print(voltajMv); // Voltajı yaz
    ekran.print(F("mV")); // Milivolt birimi

    int barW = constrain(map(anlik, 0, 1023, 0, 80), 0, 80); // 0-1023'ü çubuk genişliğine çevir
    ekran.drawRect(0, 29, 84, 6, BLACK); // Çubuk çerçevesi
    ekran.fillRect(2, 31, barW, 2, BLACK); // Çubuk doluluğu

    ekran.setCursor(0, 39); // En alt sol
    ekran.print(F("Mn:")); ekran.print(minDeger); // Min değeri yaz
    ekran.setCursor(42, 39); // En alt sağ
    ekran.print(F("Mx:")); ekran.print(maxDeger); // Max değeri yaz
    ekran.display(); // Ekranda göster
  } // rapor if bloğu biter
} // loop() biter
