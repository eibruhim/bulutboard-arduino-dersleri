/**
 * Ekstra Proje 02 — Refleks ve Reaksiyon Süresi Oyunu (1 veya 2 Oyuncu)
 *
 * "BAS!!" yazdığı anda kim daha hızlı basarsa kazanır!
 * Erken basan FAUL olur; en hızlı süre EEPROM'a kalıcı kaydedilir.
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Opsiyonel Rengarenk halka sürücüsü
#include <EEPROM.h> // Kalıcı rekor defteri kütüphanesi

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_HALKA   = 6; // Rengarenk halka pini (Port E = D6, opsiyonel!)
constexpr uint8_t PIN_BUZZER  = 2; // Buzzer pini (2)
constexpr uint8_t PIN_LED     = 13; // Mavi LED pini (13)
constexpr uint8_t PIN_OYUNCU1 = A0; // 1. oyuncu butonu: Yeşil (A0)
constexpr uint8_t PIN_OYUNCU2 = A1; // 2. oyuncu butonu: Mavi (A1)
constexpr uint8_t PIN_BASLA   = A3; // Yeni tur başlatma butonu: Sarı (A3)

Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800); // 4 LED'li halkayı tanıt

constexpr int EEPROM_IMZA_ADR = 10; // Ders 15 ile çakışmasın diye 10. kutuyu kullan
constexpr int EEPROM_REKOR_ADR = 11; // 2 baytlık en iyi süre (11. ve 12. kutu)
constexpr uint8_t EEPROM_IMZA  = 0xC4; // Kayıt geçerlilik işareti

uint16_t enIyiMs = 9999; // Henüz rekor yoksa çok büyük sayı (9999 ms)

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) { // Halkanın 4 LED'ini aynı renge boyar
  uint32_t renk = halka.Color(r, g, b); // RGB rengini oluştur
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk); // 4 LED'e ata
  halka.show(); // Renkleri gönder
} // halkaRenk() biter

uint16_t rekorOku() { // Kayıtlı en hızlı süreyi EEPROM'dan okur
  if (EEPROM.read(EEPROM_IMZA_ADR) != EEPROM_IMZA) return 9999; // İmza yoksa henüz rekor yok
  uint16_t v = 0; // Okunan süreyi tutacak kutu
  EEPROM.get(EEPROM_REKOR_ADR, v); // 2 baytlık sayıyı oku
  return (v == 0 || v > 9999) ? 9999 : v; // Geçersizse 9999, geçerliyse süreyi döndür
} // rekorOku() biter

void rekorKaydet(uint16_t yeniMs) { // Yeni en hızlı süreyi EEPROM'a kaydeder
  EEPROM.update(EEPROM_IMZA_ADR, EEPROM_IMZA); // İmza farklıysa yaz
  EEPROM.put(EEPROM_REKOR_ADR, yeniMs); // Yeni 2 baytlık süreyi kaydet
} // rekorKaydet() biter

void beklemeEkrani() { // Başlangıç/bekleme ekranını çizen fonksiyon
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(15, 0); // Ortalanmış başlık
  ekran.print(F("REAKSIYON")); // Oyun adı
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
  ekran.setCursor(0, 14); // Oyuncu tuşları satırı
  ekran.print(F("O1:YSL  O2:MVI")); // Hangi oyuncu hangi renk?
  ekran.setCursor(2, 26); // Rekor satırı
  ekran.print(F("Rekor: ")); // Etiket
  if (enIyiMs >= 9999) ekran.print(F("---")); // Rekor yoksa çizgi göster
  else { ekran.print(enIyiMs); ekran.print(F("ms")); } // Varsa ms olarak göster
  ekran.setCursor(2, 39); // Alt satır
  ekran.print(F("SARI: BASLAT")); // Başlatma ipucu
  ekran.display(); // Ekranda göster
} // beklemeEkrani() biter

void sonucGoster(const __FlashStringHelper* kazanan, unsigned long sureMs, bool yeniRekor) { // Tur sonucunu çizer
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(kazanan); // Kazanan oyuncuyu yaz
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(4, 14); // Orta konum
  ekran.print(sureMs); // Tepki süresini büyük yaz
  ekran.setTextSize(1); // Küçük yazı
  ekran.print(F("ms")); // Milisaniye birimi
  ekran.setCursor(0, 32); // Rekor bilgisi satırı
  if (yeniRekor) ekran.print(F("YENI REKOR!")); // Rekor kırıldıysa kutla!
  else { ekran.print(F("Rekor: ")); ekran.print(enIyiMs); ekran.print(F("ms")); } // Yoksa eski rekoru yaz
  ekran.setCursor(0, 40); // Alt satır
  ekran.print(F("SARI: TEKRAR")); // Yeniden oynama ipucu
  ekran.display(); // Ekranda göster
} // sonucGoster() biter

void turOyna() { // Tek bir refleks yarışması turunu çalıştırır
  halkaRenk(255, 160, 0); // Sarı ışık: hazırlan!
  digitalWrite(PIN_LED, LOW); // Mavi LED kapalı
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(6, 10); // Orta üst
  ekran.print(F("HAZIR")); // "HAZIR" yaz
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(6, 32); // Alt satır
  ekran.print(F("Erken basma!")); // Uyarı yaz
  ekran.display(); // Ekranda göster

  unsigned long beklemeMs = (unsigned long)random(1500, 4500); // 1.5 - 4.5 sn arası sürpriz bekleme
  unsigned long baslangic = millis(); // Bekleme başlangıç anı
  while (millis() - baslangic < beklemeMs) { // Sürpriz süre boyunca bekle
    if (digitalRead(PIN_OYUNCU1) == LOW || digitalRead(PIN_OYUNCU2) == LOW) { // Biri erken bastıysa FAUL!
      bool o1 = (digitalRead(PIN_OYUNCU1) == LOW); // 1. oyuncu mu erken bastı?
      halkaRenk(255, 0, 0); // Kırmızı faul ışığı
      tone(PIN_BUZZER, 200, 350); // Kalın faul sesi
      ekran.clearDisplay(); // Ekranı temizle
      ekran.setTextSize(2); // Büyük yazı
      ekran.setCursor(10, 8); // Orta konum
      ekran.print(F("FAUL!")); // "FAUL!" yaz
      ekran.setTextSize(1); // Küçük yazı
      ekran.setCursor(2, 30); // Alt satır
      ekran.print(o1 ? F("O1 erken basti!") : F("O2 erken basti!")); // Kimin erken bastığını yaz
      ekran.display(); // Ekranda göster
      Serial.println(F("FAUL: Erken basildi!")); // Bilgisayara da yaz
      delay(1500); // 1.5 sn ekranda tut
      halkaRenk(0, 0, 0); // Halkayı kapat
      beklemeEkrani(); // Ana ekrana dön
      return; // Turu bitir
    } // faul if bloğu biter
  } // bekleme while döngüsü biter

  halkaRenk(0, 255, 0); // Yeşil ışık: ŞİMDİ BAS!
  digitalWrite(PIN_LED, HIGH); // Mavi LED'i yak
  tone(PIN_BUZZER, 1400, 90); // Tiz başla bip'i
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(8, 16); // Ortala
  ekran.print(F("BAS!!")); // "BAS!!" yaz
  ekran.display(); // Ekranda göster

  unsigned long tetikMs = millis(); // Kronometreyi başlat!
  int kazanan = 0; // 0 = henüz kimse basmadı
  while (kazanan == 0 && (millis() - tetikMs < 5000)) { // Maks 5 sn boyunca ilk basanı bekle
    if (digitalRead(PIN_OYUNCU1) == LOW) kazanan = 1; // 1. oyuncu bastı!
    else if (digitalRead(PIN_OYUNCU2) == LOW) kazanan = 2; // 2. oyuncu bastı!
  } // yarış while döngüsü biter
  unsigned long tepkiMs = millis() - tetikMs; // Geçen milisaniye = reaksiyon süresi!
  digitalWrite(PIN_LED, LOW); // Mavi LED'i söndür

  if (kazanan == 0) { // Kimse 5 sn'de basmadıysa...
    halkaRenk(0, 0, 180); // Mavi bekleme ışığı
    sonucGoster(F("ZAMAN ASIMI"), 5000, false); // Zaman aşımı göster
  } else { // Bir kazanan varsa...
    halkaRenk(kazanan == 1 ? 0 : 0, kazanan == 1 ? 255 : 100, kazanan == 1 ? 60 : 255); // O1=yeşil, O2=mavi
    tone(PIN_BUZZER, 880, 100); delay(110); // Kutlama 1. nota
    tone(PIN_BUZZER, 1175, 140); // Kutlama 2. nota
    bool rekor = (tepkiMs < enIyiMs); // Eski rekordan daha hızlı mı?
    if (rekor) { // Yeni rekorsa...
      enIyiMs = (uint16_t)tepkiMs; // ...rekoru güncelle
      rekorKaydet(enIyiMs); // ...EEPROM'a kalıcı yaz!
    } // rekor if bloğu biter
    Serial.print(F("Kazanan: O")); Serial.print(kazanan); // Kazananı yaz
    Serial.print(F(" | Sure: ")); Serial.print(tepkiMs); Serial.println(F(" ms")); // Süreyi yaz
    sonucGoster(kazanan == 1 ? F("O1 (YSL) KAZ!") : F("O2 (MVI) KAZ!"), tepkiMs, rekor); // Sonuç ekranı çiz
  } // kazanan if/else biter
  delay(800); // Sonucu okumak için kısa bekleme
} // turOyna() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_OYUNCU1, INPUT_PULLUP); // 1. oyuncu butonu giriş
  pinMode(PIN_OYUNCU2, INPUT_PULLUP); // 2. oyuncu butonu giriş
  pinMode(PIN_BASLA, INPUT_PULLUP); // Başlat butonu giriş
  pinMode(PIN_LED, OUTPUT); // Mavi LED çıkış
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış
  randomSeed(analogRead(A6)); // Sürpriz bekleme süreleri için rastgele tohum

  enIyiMs = rekorOku(); // Eski rekoru yükle
  halka.begin(); // Halkayı başlat
  halka.setBrightness(40); // Parlaklık 40/255
  halkaRenk(0, 0, 0); // Başta kapalı

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğu
  beklemeEkrani(); // İlk ekranı çiz

  Serial.println(F("Ekstra 02: Reaksiyon Oyunu hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (digitalRead(PIN_BASLA) == LOW) { // Sarı butona basıldıysa...
    delay(200); // Kısa bekleme
    turOyna(); // Yeni tur başlat!
  } // if bloğu biter
} // loop() biter
