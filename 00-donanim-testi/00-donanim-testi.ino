/**
 * 00 — Bulut Board İlk Bağlantı, Pin Doğrulama ve Donanım Testi
 *
 * Kartın sağlam çalışıp çalışmadığını tek seferde kontrol eder:
 * ekran, robot gözleri (RGB), buzzer, 4 buton ve portlar test edilir.
 */

#include <Adafruit_GFX.h> // Nokia 5110 ekrana yazı ve şekil çizmek için yardımcı kütüphane
#include <Adafruit_PCD8544.h> // Nokia 5110 ekranı çalıştıran sürücü kütüphane
#include <Adafruit_NeoPixel.h> // Renkli WS2812B (RGB) LED'leri yöneten kütüphane

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekranı tanıt: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_RGB_GOZ = 13; // Robotun iki renkli gözünün bağlı olduğu pin numarası (13)
constexpr uint8_t RGB_GOZ_ADET = 2; // Robotun kaç tane renkli gözü var? 2 tane!
Adafruit_NeoPixel gozler(RGB_GOZ_ADET, PIN_RGB_GOZ, NEO_GRB + NEO_KHZ800); // 2 gözü NeoPixel şeridi olarak tanıt

constexpr uint8_t PIN_BUZZER  = 2; // Ses çıkaran buzzer'ın pin numarası (2)
constexpr uint8_t PIN_BTN_YSL = A0; // Yeşil butonun bağlı olduğu pin (A0)
constexpr uint8_t PIN_BTN_MVI = A1; // Mavi butonun bağlı olduğu pin (A1)
constexpr uint8_t PIN_BTN_KRM = A2; // Kırmızı butonun bağlı olduğu pin (A2)
constexpr uint8_t PIN_BTN_SRI = A3; // Sarı butonun bağlı olduğu pin (A3)

constexpr uint8_t PIN_PORT_A1 = 4; // Port A'nın (yeşil yuva) dijital test pini (4)
constexpr uint8_t PIN_PORT_B1 = 3; // Port B'nin (mavi yuva) dijital test pini (3)
constexpr uint8_t PIN_PORT_D1 = 5; // Port D'nin (sarı yuva) dijital test pini (5)
constexpr uint8_t PIN_PORT_E1 = 6; // Port E'nin (mor yuva) dijital test pini (6)
constexpr uint8_t PIN_ADAY_D7 = 7; // A ve E portlarında ikinci pin olabilen 7. pin (test için)

unsigned long sonGuncelleme = 0; // En son ne zaman ekrana yazdığımızı hatırlayan zaman kutusu
constexpr unsigned long ARALIK_MS = 400; // Her 400 milisaniyede bir (saniyede ~2.5 kez) yenile

void setup() { // Kart açıldığında yalnızca 1 kere çalışan hazırlık bölümü başlar
  Serial.begin(9600); // Bilgisayarla 9600 hızında konuşmayı (Seri Monitör) başlat
  delay(200); // Bağlantının oturması için 200 milisaniye (0.2 sn) bekle

  Serial.println(F("=========================================")); // Seri Monitör'e süs çizgisi yaz
  Serial.println(F("  BULUT BOARD DONANIM TESTI BASLADI")); // Testin başladığını haber ver
  Serial.println(F("=========================================")); // Altına bir süs çizgisi daha yaz
  Serial.println(F("Butonlara basin; degerlerin 1->0 veya 0->1")); // Kullanıcıya ne yapacağını söyle
  Serial.println(F("degisip degismedigini kontrol edin.")); // Açıklama cümlesinin ikinci satırı

  pinMode(PIN_BTN_YSL, INPUT_PULLUP); // Yeşil butonu iç yay dirençli giriş yap (boşta 1, basılı 0)
  pinMode(PIN_BTN_MVI, INPUT_PULLUP); // Mavi butonu iç yay dirençli giriş yap
  pinMode(PIN_BTN_KRM, INPUT_PULLUP); // Kırmızı butonu iç yay dirençli giriş yap
  pinMode(PIN_BTN_SRI, INPUT_PULLUP); // Sarı butonu iç yay dirençli giriş yap

  pinMode(PIN_PORT_A1, INPUT_PULLUP); // Port A (D4) pinini test etmek için giriş yap
  pinMode(PIN_PORT_B1, INPUT_PULLUP); // Port B (D3) pinini test etmek için giriş yap
  pinMode(PIN_PORT_D1, INPUT_PULLUP); // Port D (D5) pinini test etmek için giriş yap
  pinMode(PIN_PORT_E1, INPUT_PULLUP); // Port E (D6) pinini test etmek için giriş yap
  pinMode(PIN_ADAY_D7, INPUT_PULLUP); // D7 pinini test etmek için giriş yap

  pinMode(PIN_BUZZER, OUTPUT); // Buzzer pinini ses verebilmesi için çıkış yap
  tone(PIN_BUZZER, 523, 100); // İnce Do notası (523 Hz) ile 100 ms bip çal
  delay(120); // Bir sonraki notadan önce 120 ms bekle
  tone(PIN_BUZZER, 659, 100); // Mi notası (659 Hz) ile 100 ms bip çal
  delay(120); // Bir sonraki notadan önce 120 ms bekle
  tone(PIN_BUZZER, 784, 160); // Sol notası (784 Hz) ile 160 ms bip çal
  delay(180); // Nota bitene kadar 180 ms bekle
  noTone(PIN_BUZZER); // Buzzer'ı tamamen sustur

  ekran.begin(); // Nokia 5110 ekranı uyandır ve başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla (soluksa artır, siyahsa azalt)
  ekran.clearDisplay(); // Ekrandaki eski her şeyi sil (temiz sayfa)
  ekran.setTextColor(BLACK); // Yazı rengini siyah yap
  ekran.setTextSize(1); // Yazı boyutunu küçük (normal) boyuta getir
  ekran.setCursor(4, 4); // İmleci soldan 4, üstten 4 piksele götür
  ekran.println(F("BULUT BOARD")); // Ekrana "BULUT BOARD" yaz
  ekran.setCursor(4, 16); // İmleci bir alt satıra (soldan 4, üstten 16) al
  ekran.println(F("Donanim Testi")); // Ekrana "Donanim Testi" yaz
  ekran.drawFastHLine(0, 28, 84, BLACK); // 28. satıra baştan sona ince siyah çizgi çiz
  ekran.setCursor(4, 34); // İmleci çizginin altına (soldan 4, üstten 34) al
  ekran.println(F("Hazir! (9600)")); // Ekrana "Hazir! (9600)" yaz
  ekran.display(); // Hazırlanan tüm çizimleri ekrana gerçekten yansıt

  gozler.begin(); // Robot gözlerini başlat
  gozler.setBrightness(35); // Gözleri yakmasın ve USB yorulmasın diye parlaklığı 35/255 yap
  gozler.setPixelColor(0, gozler.Color(255, 0, 0)); // Sol gözü kırmızı yap
  gozler.setPixelColor(1, gozler.Color(0, 255, 0)); // Sağ gözü yeşil yap
  gozler.show(); // Seçilen renkleri gözlere gönder
  delay(500); // Yarım saniye (500 ms) bu renkleri izle

  gozler.setPixelColor(0, gozler.Color(0, 0, 255)); // Sol gözü mavi yap
  gozler.setPixelColor(1, gozler.Color(255, 180, 0)); // Sağ gözü sarı yap
  gozler.show(); // Yeni renkleri gözlere gönder
  delay(500); // Yarım saniye daha izle

  gozler.clear(); // İki gözü de söndürmek için belleği temizle
  gozler.show(); // Söndürme emrini gözlere gönder
} // setup() hazırlık bölümü burada biter

void loop() { // Kart açık olduğu sürece durmadan tekrarlanan ana bölüm başlar
  if (millis() - sonGuncelleme < ARALIK_MS) { // Henüz 400 ms geçmediyse...
    return; // ...şimdilik bir şey yapma, hemen başa dön!
  } // if bloğu biter
  sonGuncelleme = millis(); // Geçti! Şimdi son güncelleme saatini şu an olarak kaydet

  int bYsl = digitalRead(PIN_BTN_YSL); // Yeşil butonu oku (0=basılı, 1=bırakılmış)
  int bMvi = digitalRead(PIN_BTN_MVI); // Mavi butonu oku
  int bKrm = digitalRead(PIN_BTN_KRM); // Kırmızı butonu oku
  int bSri = digitalRead(PIN_BTN_SRI); // Sarı butonu oku

  int valA4 = analogRead(A4); // A4 pininin analog değerini (0-1023) ölç
  int valA5 = analogRead(A5); // A5 pininin analog değerini (0-1023) ölç
  int valA6 = analogRead(A6); // A6 pininin analog değerini (0-1023) ölç
  int valA7 = analogRead(A7); // A7 pininin analog değerini (0-1023) ölç

  int d3 = digitalRead(PIN_PORT_B1); // Port B (D3) dijital durumunu oku
  int d4 = digitalRead(PIN_PORT_A1); // Port A (D4) dijital durumunu oku
  int d5 = digitalRead(PIN_PORT_D1); // Port D (D5) dijital durumunu oku
  int d6 = digitalRead(PIN_PORT_E1); // Port E (D6) dijital durumunu oku
  int d7 = digitalRead(PIN_ADAY_D7); // D7 dijital durumunu oku

  Serial.print(F("BTN[A0-A3]: ")); // Seri Monitör'e buton başlığını yaz
  Serial.print(bYsl); Serial.print(' '); // Yeşil buton değerini ve bir boşluk yaz
  Serial.print(bMvi); Serial.print(' '); // Mavi buton değerini ve bir boşluk yaz
  Serial.print(bKrm); Serial.print(' '); // Kırmızı buton değerini ve bir boşluk yaz
  Serial.print(bSri); // Sarı buton değerini yaz
  Serial.print(F(" | ANA[A4..A7]: ")); // Analog değer başlığını yaz
  Serial.print(valA4); Serial.print(','); // A4 değerini ve virgül yaz
  Serial.print(valA5); Serial.print(','); // A5 değerini ve virgül yaz
  Serial.print(valA6); Serial.print(','); // A6 değerini ve virgül yaz
  Serial.print(valA7); // A7 değerini yaz
  Serial.print(F(" | D[3,4,5,6,7]: ")); // Dijital port başlığını yaz
  Serial.print(d3); Serial.print(d4); // D3 ve D4 değerlerini yaz
  Serial.print(d5); Serial.print(d6); // D5 ve D6 değerlerini yaz
  Serial.println(d7); // D7 değerini yazıp alt satıra geç

  if (bYsl == LOW || bMvi == LOW || bKrm == LOW || bSri == LOW) { // Herhangi bir butona basıldıysa...
    gozler.setPixelColor(0, gozler.Color(0, 200, 120)); // Sol gözü nane yeşili yak
    gozler.setPixelColor(1, gozler.Color(0, 200, 120)); // Sağ gözü nane yeşili yak
    gozler.show(); // Gözlerdeki rengi güncelle
  } else { // Hiçbir butona basılmıyorsa...
    gozler.clear(); // Göz renklerini temizle
    gozler.show(); // Gözleri söndür
  } // if/else bloğu biter

  ekran.clearDisplay(); // Ekranı temizle (yeni sayfa)
  ekran.setCursor(0, 0); // En sol üst köşeye git
  ekran.print(F("BTN:")); // Ekrana "BTN:" yaz
  ekran.print(bYsl); ekran.print(bMvi); // Yeşil ve mavi buton durumunu yan yana yaz
  ekran.print(bKrm); ekran.print(bSri); // Kırmızı ve sarı buton durumunu yan yana yaz

  ekran.setCursor(0, 10); // 2. satır sol tarafa git
  ekran.print(F("A4:")); ekran.print(valA4); // A4 analog değerini yaz
  ekran.setCursor(44, 10); // 2. satır sağ tarafa git
  ekran.print(F("A5:")); ekran.print(valA5); // A5 analog değerini yaz

  ekran.setCursor(0, 20); // 3. satır sol tarafa git
  ekran.print(F("A6:")); ekran.print(valA6); // A6 analog değerini yaz
  ekran.setCursor(44, 20); // 3. satır sağ tarafa git
  ekran.print(F("A7:")); ekran.print(valA7); // A7 analog değerini yaz

  ekran.drawFastHLine(0, 30, 84, BLACK); // 30. satıra ayırıcı çizgi çiz
  ekran.setCursor(0, 34); // Çizginin altına git
  ekran.print(F("D34567: ")); // Dijital pin etiketini yaz
  ekran.print(d3); ekran.print(d4); // D3 ve D4 durumunu yaz
  ekran.print(d5); ekran.print(d6); // D5 ve D6 durumunu yaz
  ekran.print(d7); // D7 durumunu yaz
  ekran.display(); // Hazırlanan ekran görüntüsünü Nokia 5110'a gönder
} // loop() bölümü biter ve hemen tekrar başlar
