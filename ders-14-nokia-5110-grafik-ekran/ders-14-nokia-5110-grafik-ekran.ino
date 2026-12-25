/**
 * Ders 14 — Nokia 5110 Grafik LCD: Çizim, PROGMEM Bitmap ve Çok Sayfalı Menü
 *
 * 4 butonla 4 sayfa arasında gezerek bulut resmi çizmeyi, geometrik
 * şekilleri, canlı kontrast ayarını ve boş hafızayı görmeyi öğretir!
 */

#include <Adafruit_GFX.h> // Şekil ve yazı çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <avr/pgmspace.h> // Büyük verileri büyük çantada (Flash / PROGMEM) tutmak için

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_BUZZER  = 2; // Menü "tık" sesi için buzzer (2)
constexpr uint8_t PIN_BTN_YSL = A0; // Yeşil buton: önceki sayfa
constexpr uint8_t PIN_BTN_MVI = A1; // Mavi buton: sonraki sayfa
constexpr uint8_t PIN_BTN_KRM = A2; // Kırmızı buton: kontrastı azalt
constexpr uint8_t PIN_BTN_SRI = A3; // Sarı buton: kontrastı artır

const unsigned char BULUT_IKON_32x16[] PROGMEM = { // 32x16 piksel bulut resmi (1=siyah nokta, 0=beyaz)
  0x00, 0x03, 0xC0, 0x00, // Resmin 1. satır noktaları
  0x00, 0x0F, 0xF0, 0x00, // Resmin 2. satır noktaları
  0x00, 0x1C, 0x38, 0x00, // Resmin 3. satır noktaları
  0x03, 0xF8, 0x1F, 0x80, // Resmin 4. satır noktaları
  0x07, 0xE0, 0x07, 0xC0, // Resmin 5. satır noktaları
  0x0C, 0x00, 0x00, 0x60, // Resmin 6. satır noktaları
  0x18, 0x00, 0x00, 0x30, // Resmin 7. satır noktaları
  0x70, 0x00, 0x00, 0x1C, // Resmin 8. satır noktaları
  0xE0, 0x00, 0x00, 0x0E, // Resmin 9. satır noktaları
  0xC0, 0x00, 0x00, 0x06, // Resmin 10. satır noktaları
  0xC0, 0x00, 0x00, 0x06, // Resmin 11. satır noktaları
  0xE0, 0x00, 0x00, 0x0E, // Resmin 12. satır noktaları
  0x7F, 0xFF, 0xFF, 0xFC, // Resmin 13. satır noktaları (bulutun düz tabanı)
  0x3F, 0xFF, 0xFF, 0xF8, // Resmin 14. satır noktaları
  0x00, 0x00, 0x00, 0x00, // Resmin 15. satırı (boş)
  0x00, 0x00, 0x00, 0x00 // Resmin 16. satırı (boş)
}; // bitmap dizisi biter

uint8_t aktifSayfa = 0; // Şu an hangi sayfadayız? (0, 1, 2 veya 3)
constexpr uint8_t TOPLAM_SAYFA = 4; // Toplam sayfa sayısı
uint8_t kontrast = 55; // Ekran koyuluğu (başta 55)
unsigned long sonTikMs = 0; // Son buton tıklama zamanı

int bosRam() { // Kartın küçük defterinde (2048 bayt SRAM) kaç bayt boş kaldığını ölçer
  extern int __heap_start, *__brkval; // Hafızanın dolu bölümünün başlangıç/bitiş işaretleri
  int v; // Şu anki geçici kutunun hafıza adresini görmek için
  return (int)&v - (__brkval == 0 ? (int)&__heap_start : (int)__brkval); // İki adres arasındaki boşluk = boş RAM!
} // bosRam() biter

bool butonTik(uint8_t pin) { // Butona basılınca kısa bip çalıp true döndüren yardımcı fonksiyon
  if (digitalRead(pin) == LOW && (millis() - sonTikMs >= 200)) { // Basıldıysa ve 200 ms geçtiyse...
    sonTikMs = millis(); // ...saati güncelle
    tone(PIN_BUZZER, 1100, 35); // ...küçük tık sesi çal
    return true; // ...evet basıldı!
  } // if bloğu biter
  return false; // Basılmadı
} // butonTik() biter

void baslikCiz(const __FlashStringHelper* baslik) { // Ekran üstüne siyah şerit ve sayfa no çizen fonksiyon
  ekran.fillRect(0, 0, 84, 10, BLACK); // Üst şeridi siyah doldur
  ekran.setTextColor(WHITE); // Yazıyı beyaz yap (siyahın üstünde okunsun!)
  ekran.setCursor(2, 1); // Sol üstten hafif içeri başla
  ekran.print(baslik); // Sayfa başlığını yaz
  ekran.setCursor(66, 1); // Sağ üst köşeye git
  ekran.print(aktifSayfa + 1); // Sayfa numarasını 1'den başlatarak yaz
  ekran.print('/'); // Araya eğik çizgi koy
  ekran.print(TOPLAM_SAYFA); // Toplam sayfa sayısını yaz
  ekran.setTextColor(BLACK); // Sonraki yazılar için rengi tekrar siyah yap
} // baslikCiz() biter

void sayfa0Bulut() { // 1. sayfa: bulut logosu ve zıplayan noktalar
  baslikCiz(F("BULUT BOARD")); // Başlık çubuğunu çiz
  ekran.drawBitmap(26, 14, BULUT_IKON_32x16, 32, 16, BLACK); // Flash'taki bulut resmini ekrana çiz
  int y = 32 + ((millis() / 300) % 2); // Noktaları yukarı-aşağı 1 piksel oynat
  ekran.fillCircle(12, y, 2, BLACK); // Sol süs noktasını çiz
  ekran.fillCircle(72, y + 1, 2, BLACK); // Sağ süs noktasını çiz
  ekran.setCursor(9, 36); // Alt ipucu satırı
  ekran.print(F("< YSL | MVI >")); // Hangi butonun sayfa değiştirdiğini göster
} // sayfa0Bulut() biter

void sayfa1Sekiller() { // 2. sayfa: kare, daire, üçgen
  baslikCiz(F("GEOMETRI")); // Başlık çubuğunu çiz
  ekran.drawRect(3, 14, 22, 22, BLACK); // Boş kare çiz
  ekran.fillRect(8, 19, 12, 12, BLACK); // İçine dolu küçük kare çiz
  ekran.drawCircle(42, 25, 11, BLACK); // Ortaya boş daire çiz
  ekran.fillCircle(42, 25, 4, BLACK); // İçine dolu küçük daire çiz
  ekran.drawTriangle(60, 36, 70, 14, 80, 36, BLACK); // Sağa üçgen çiz
  ekran.setCursor(6, 40); // En alt satır
  ekran.print(F("84 x 48 piksel")); // Ekranın nokta boyutunu yaz
} // sayfa1Sekiller() biter

void sayfa2Kontrast() { // 3. sayfa: canlı ekran koyuluğu ayarı
  baslikCiz(F("KONTRAST")); // Başlık çubuğunu çiz
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(28, 14); // Ortala
  ekran.print(kontrast); // Şu anki kontrast sayısını yaz
  ekran.setTextSize(1); // Küçük yazı
  int barW = constrain(map(kontrast, 35, 80, 0, 76), 0, 76); // Kontrastı çubuk genişliğine çevir ve sınırla
  ekran.drawRect(3, 32, 78, 6, BLACK); // Boş çubuk çerçevesi
  ekran.fillRect(4, 33, barW, 4, BLACK); // Kontrast kadar içini doldur
  ekran.setCursor(4, 40); // Alt ipucu satırı
  ekran.print(F("SRI:+   KRM:-")); // Sarı artırır, kırmızı azaltır
} // sayfa2Kontrast() biter

void sayfa3Sistem() { // 4. sayfa: kart bilgileri
  baslikCiz(F("SISTEM")); // Başlık çubuğunu çiz
  unsigned long sn = millis() / 1000; // Milisaniyeyi saniyeye çevir
  ekran.setCursor(2, 14); // 1. bilgi satırı
  ekran.print(F("Sure: ")); // Etiket
  ekran.print(sn); // Kart kaç saniyedir açık?
  ekran.print(F(" sn")); // Birim

  ekran.setCursor(2, 25); // 2. bilgi satırı
  ekran.print(F("Bos RAM:")); // Etiket
  ekran.print(bosRam()); // Boş kalan RAM bayt sayısı
  ekran.print(F("B")); // Bayt simgesi

  ekran.setCursor(2, 36); // 3. bilgi satırı
  ekran.print(F("ATmega328P 5V")); // İşlemci adı ve voltajı
} // sayfa3Sistem() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap
  pinMode(PIN_BTN_YSL, INPUT_PULLUP); // Yeşil butonu giriş yap
  pinMode(PIN_BTN_MVI, INPUT_PULLUP); // Mavi butonu giriş yap
  pinMode(PIN_BTN_KRM, INPUT_PULLUP); // Kırmızı butonu giriş yap
  pinMode(PIN_BTN_SRI, INPUT_PULLUP); // Sarı butonu giriş yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(kontrast); // Başlangıç kontrastını uygula
  Serial.println(F("Ders 14: Nokia 5110 Grafik ve Menu Sistemi hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (butonTik(PIN_BTN_YSL)) { // Yeşile basıldıysa bir önceki sayfaya git
    aktifSayfa = (aktifSayfa == 0) ? (TOPLAM_SAYFA - 1) : (aktifSayfa - 1); // 0'daysa son sayfaya sar
  } // if bloğu biter
  if (butonTik(PIN_BTN_MVI)) { // Maviye basıldıysa bir sonraki sayfaya git
    aktifSayfa = (aktifSayfa + 1) % TOPLAM_SAYFA; // Son sayfadan 0'a sar
  } // if bloğu biter

  if (aktifSayfa == 2) { // Yalnızca kontrast sayfasındaysak...
    if (butonTik(PIN_BTN_SRI) && kontrast < 80) { // ...Sarı basılıysa ve 80'den küçükse...
      kontrast += 2; // ...kontrastı 2 artır
      ekran.setContrast(kontrast); // ...ekrana hemen uygula
    } // artır if bloğu biter
    if (butonTik(PIN_BTN_KRM) && kontrast > 35) { // ...Kırmızı basılıysa ve 35'ten büyükse...
      kontrast -= 2; // ...kontrastı 2 azalt
      ekran.setContrast(kontrast); // ...ekrana hemen uygula
    } // azalt if bloğu biter
  } // sayfa 2 if bloğu biter

  ekran.clearDisplay(); // Yeni sayfa çizmek için ekranı temizle
  switch (aktifSayfa) { // Hangi sayfa seçiliyse onu çiz
    case 0: sayfa0Bulut(); break; // 1. sayfa
    case 1: sayfa1Sekiller(); break; // 2. sayfa
    case 2: sayfa2Kontrast(); break; // 3. sayfa
    case 3: sayfa3Sistem(); break; // 4. sayfa
  } // switch bloğu biter
  ekran.display(); // Çizilen sayfayı ekranda göster
  delay(50); // Ekran titremesin diye 50 ms bekle
} // loop() biter
