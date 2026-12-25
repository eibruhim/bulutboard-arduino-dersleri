/**
 * Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi
 *
 * Bitkinin toprağı kuru mu, mutlu mu, yoksa çok mu ıslak?
 * Ekranda gülen/üzgün yüz çizer ve kuruyunca haber verir!
 */

#include <Adafruit_GFX.h> // Ekrana şekil ve yazı çizen kütüphane
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Rengarenk halka sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_TOPRAK      = A6; // Toprak nem sensörü pini (Port B = A6)
constexpr uint8_t PIN_SOKAK_LAMBA = 5; // Uyarı için Sokak Lambası pini (Port D = D5)
constexpr uint8_t PIN_RENGARENK   = 6; // Rengarenk halka pini (Port E = D6)
constexpr uint8_t PIN_BUZZER      = 2; // Susuzluk uyarısı için buzzer (2)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li halkayı tanıt

constexpr int KURU_DEGER  = 980; // Tam kuru (havada) sensör sayısı — gerekirse kalibre et!
constexpr int ISLAK_DEGER = 320; // Tam ıslak topraktaki sensör sayısı — gerekirse kalibre et!

unsigned long sonUyariMs = 0; // Son bip uyarısının zamanını tutar

int nemOkuYuzde(int* hamOut) { // Hem ham ADC'yi hem de %0-100 nemi döndüren fonksiyon
  long toplam = 0; // 10 ölçüm toplamı
  for (int i = 0; i < 10; i++) { // 10 kere ölçüm al
    toplam += analogRead(PIN_TOPRAK); // Okumayı toplama ekle
    delay(4); // Ölçümler arası 4 ms bekle
  } // for döngüsü biter
  int ham = (int)(toplam / 10); // Ortalamayı bul
  *hamOut = ham; // Ham sayıyı çağıran yerin kutusuna yaz
  return constrain(map(ham, KURU_DEGER, ISLAK_DEGER, 0, 100), 0, 100); // %0-100 nem olarak sınırla ve döndür
} // nemOkuYuzde() biter

void yuzCiz(int cx, int cy, int ruhHali) { // Ekranda gülen, düz veya üzgün yüz çizen fonksiyon
  ekran.drawCircle(cx, cy, 11, BLACK); // Yüzün yuvarlak çevresini çiz
  ekran.fillCircle(cx - 4, cy - 3, 1, BLACK); // Sol gözü çiz
  ekran.fillCircle(cx + 4, cy - 3, 1, BLACK); // Sağ gözü çiz

  if (ruhHali == 1) { // Mutluysa...
    ekran.drawLine(cx - 4, cy + 3, cx - 2, cy + 5, BLACK); // Gülücük sol çizgi
    ekran.drawLine(cx - 2, cy + 5, cx + 2, cy + 5, BLACK); // Gülücük alt çizgi
    ekran.drawLine(cx + 2, cy + 5, cx + 4, cy + 3, BLACK); // Gülücük sağ çizgi
  } else if (ruhHali == 0) { // Nötr (çok ıslak) ise...
    ekran.drawFastHLine(cx - 4, cy + 4, 9, BLACK); // Düz çizgi ağız çiz
  } else { // Susamış / üzgünse...
    ekran.drawLine(cx - 4, cy + 6, cx - 2, cy + 4, BLACK); // Üzgün sol çizgi
    ekran.drawLine(cx - 2, cy + 4, cx + 2, cy + 4, BLACK); // Üzgün üst çizgi
    ekran.drawLine(cx + 2, cy + 4, cx + 4, cy + 6, BLACK); // Üzgün sağ çizgi
  } // if/else bloğu biter
} // yuzCiz() biter

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) { // Halkanın 4 LED'ini aynı renge boyayan fonksiyon
  uint32_t renk = halka.Color(r, g, b); // RGB sayılarından renk oluştur
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk); // 4 LED'e ata
  halka.show(); // Rengi halkaya gönder
} // halkaRenk() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambasını çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Nokia 5110 ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(35); // Parlaklığı 35/255 yap

  Serial.println(F("Ders 11: Akilli Bitki Takip Sistemi hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  int hamDeger = 0; // Ham sensör sayısını saklayacak kutu
  int nemYuzde = nemOkuYuzde(&hamDeger); // Nemi yüzde olarak ve ham sayıyı kutuya al

  int ruhHali = 1; // Yüz ifadesi (1=mutlu, 0=ıslak, -1=susamış)
  const char* mesaj = "IYI"; // Ekranda yazacak kısa mesaj

  if (nemYuzde < 30) { // Toprak %30'un altında kuruysa...
    ruhHali = -1; // Üzgün yüz seç
    mesaj = "SULA!"; // "SULA!" uyarısı seç
    halkaRenk(255, 0, 0); // Halkayı kırmızı yak
    digitalWrite(PIN_SOKAK_LAMBA, ((millis() / 500) % 2 == 0) ? HIGH : LOW); // Lambayı yarım saniyede bir yakıp söndür
    if (millis() - sonUyariMs >= 4000) { // Her 4 saniyede bir kısa bip çal
      sonUyariMs = millis(); // Son uyarı zamanını güncelle
      tone(PIN_BUZZER, 700, 100); // 700 Hz kısa hatırlatma sesi
    } // bip zaman if bloğu biter
  } else if (nemYuzde <= 65) { // %30 - %65 arası ideal nemse...
    ruhHali = 1; // Mutlu yüz seç!
    mesaj = "MUTLU"; // "MUTLU" yaz
    halkaRenk(0, 220, 40); // Halkayı yeşil yak
    digitalWrite(PIN_SOKAK_LAMBA, LOW); // Uyarı lambasını kapat
  } else { // %65 üstü çok ıslaksa...
    ruhHali = 0; // Düz yüz seç
    mesaj = "ISLAK"; // "ISLAK" yaz
    halkaRenk(0, 100, 255); // Halkayı mavi yak
    digitalWrite(PIN_SOKAK_LAMBA, LOW); // Uyarı lambasını kapat
  } // nem karar bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı boyutu
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("AKILLI SAKSI")); // Başlığı yaz
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi çiz

  yuzCiz(15, 25, ruhHali); // Sol tarafta bitkinin yüzünü çiz

  ekran.setTextSize(2); // Büyük yazı boyutu
  ekran.setCursor(32, 14); // Sağ üst kısma geç
  ekran.print(nemYuzde); // Nem yüzdesini büyükçe yaz
  ekran.setTextSize(1); // Küçük boyuta dön
  ekran.print(F("%")); // Yüzde işaretini ekle

  ekran.setCursor(34, 31); // Yüzdenin altına in
  ekran.print(mesaj); // Kısa durum mesajını yaz

  int barW = map(nemYuzde, 0, 100, 0, 80); // Nem yüzdesini alt çubuk genişliğine çevir
  ekran.drawRect(0, 41, 84, 7, BLACK); // Alt çubuk çerçevesini çiz
  ekran.fillRect(2, 43, barW, 3, BLACK); // Nem kadar içini doldur
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("Ham=")); // Ham değer etiketi
  Serial.print(hamDeger); // Ham sensör sayısı
  Serial.print(F(" | Nem=%")); // Nem etiketi
  Serial.print(nemYuzde); // Hesaplanan yüzde
  Serial.print(F(" | Durum=")); // Durum etiketi
  Serial.println(mesaj); // Durumu yazıp alt satıra geç

  delay(500); // Yarım saniye bekle
} // loop() biter
