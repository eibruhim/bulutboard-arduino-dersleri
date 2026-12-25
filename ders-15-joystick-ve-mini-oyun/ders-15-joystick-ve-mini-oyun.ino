/**
 * Ders 15 — Joystick Bulutcuk ile 5110 Ekranda Mini Oyun Konsolu ("Yıldız Yakala")
 *
 * Joystick ile uzay gemini sağa-sola ve yukarı-aşağı sür, düşen yıldızları topla,
 * göktaşlarından kaç ve EEPROM belleğe kalıcı rekor kır!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <EEPROM.h> // Elektrik gitse bile silinmeyen rekor defteri (EEPROM) kütüphanesi

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_JOY_X   = A5; // Joystick sağ-sol (X) pini — Port C: X-A5
constexpr uint8_t PIN_JOY_Y   = A4; // Joystick yukarı-aşağı (Y) pini — Port C: Y-A4
constexpr uint8_t PIN_BUZZER  = 2; // Oyun ses efektleri için buzzer (2)
constexpr uint8_t PIN_LED     = 13; // Yıldız yakalayınca yanıp sönen Mavi LED (13)
constexpr uint8_t PIN_BTN_BAS = A0; // Yeşil buton: başlat ve tekrar oyna

constexpr int EEPROM_IMZA_ADRES = 0; // EEPROM'da imza işareti saklanan 0. kutu
constexpr int EEPROM_SKOR_ADRES = 1; // EEPROM'da rekor skorun saklandığı 1. kutu
constexpr uint8_t EEPROM_IMZA   = 0xB7; // "Bu kutuda gerçekten bizim rekorumuz var!" işareti

constexpr int DEADZONE = 90; // Joystick ortadayken küçük kaymaları yok sayan dinlenme alanı
int merkezX = 512; // Açılışta ölçülecek X merkez sayısı
int merkezY = 512; // Açılışta ölçülecek Y merkez sayısı

enum OyunDurumu { DURUM_BASLA, DURUM_OYNA, DURUM_BITTI }; // Oyunun 3 ekranı
OyunDurumu durum = DURUM_BASLA; // Başta başlangıç ekranıyla açıl

int oyuncuX = 40; // Uzay gemisinin sol-sağ başlangıç yeri
int oyuncuY = 38; // Uzay gemisinin yukarı-aşağı başlangıç yeri
int yildizX = 20, yildizY = 12; // İlk yıldızın konumu
int tasX = 60, tasY = 10; // İlk göktaşının konumu

int skor = 0; // O anki puanımız
int enYuksek = 0; // Şu ana kadar kırılmış en yüksek rekor
int can = 3; // Kalan can hakkımız (3 can)
unsigned long sonKareMs = 0; // Son oyun karesinin çizildiği an

int yuksekSkorOku() { // EEPROM'dan kayıtlı rekoru okuyan fonksiyon
  if (EEPROM.read(EEPROM_IMZA_ADRES) != EEPROM_IMZA) { // İlk kez açılıyorsa (imza yoksa)...
    return 0; // ...sahte 255 yerine 0 döndür!
  } // if bloğu biter
  return EEPROM.read(EEPROM_SKOR_ADRES); // Kayıtlı gerçek rekoru döndür
} // yuksekSkorOku() biter

void yuksekSkorKaydet(int yeniSkor) { // Yeni rekoru EEPROM'a kaydeden fonksiyon
  if (yeniSkor > 255) yeniSkor = 255; // 1 baytlık kutuya en fazla 255 sığar
  EEPROM.update(EEPROM_IMZA_ADRES, EEPROM_IMZA); // İmza farklıysa yaz (hafıza ömrünü korur!)
  EEPROM.update(EEPROM_SKOR_ADRES, (uint8_t)yeniSkor); // Yeni rekor farklıysa yaz
} // yuksekSkorKaydet() biter

void oyunuSifirla() { // Yeni oyuna başlarken her şeyi başa alan fonksiyon
  oyuncuX = 40; // Gemiyi ortaya koy
  oyuncuY = 38; // Gemiyi alt kısma koy
  yildizX = random(6, 78); // Yıldızı rastgele bir sütundan bırak
  yildizY = 11; // Yıldızı üstten başlat
  tasX    = random(6, 78); // Göktaşını rastgele bir sütundan bırak
  tasY    = -6; // Göktaşı biraz gecikmeli ekrana girsin
  skor    = 0; // Puanı sıfırla
  can     = 3; // Canları 3 yap
  durum   = DURUM_OYNA; // Oyun ekranına geç
  tone(PIN_BUZZER, 660, 80); // Başlangıç bip sesi çal
} // oyunuSifirla() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap
  pinMode(PIN_LED, OUTPUT); // Mavi LED'i çıkış yap
  pinMode(PIN_BTN_BAS, INPUT_PULLUP); // Yeşil butonu giriş yap
  randomSeed(analogRead(A6)); // Boşta duran A6'dan rastgele sayı tohumu al (her oyunda farklı olsun!)

  long sx = 0, sy = 0; // Merkez kalibrasyonu toplam kutuları
  for (int i = 0; i < 8; i++) { // 8 kere joystick'in durduğu orta yeri ölç
    sx += analogRead(PIN_JOY_X); // X değerini ekle
    sy += analogRead(PIN_JOY_Y); // Y değerini ekle
    delay(10); // 10 ms bekle
  } // for döngüsü biter
  merkezX = (int)(sx / 8); // Ortalama X merkezini kaydet
  merkezY = (int)(sy / 8); // Ortalama Y merkezini kaydet

  enYuksek = yuksekSkorOku(); // Eski rekoru EEPROM'dan yükle

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla
  Serial.println(F("Ders 15: Yildiz Yakala Oyunu hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  unsigned long simdi = millis(); // Kartın saatini oku

  if (durum == DURUM_BASLA) { // Başlangıç ekranındaysak...
    if (digitalRead(PIN_BTN_BAS) == LOW) { // Yeşil butona basıldıysa...
      delay(150); // Kısa bekleme
      oyunuSifirla(); // Oyunu başlat!
    } // if bloğu biter
    if (simdi - sonKareMs >= 100) { // Ekranı 100 ms'de bir güncelle
      sonKareMs = simdi; // Zamanı güncelle
      ekran.clearDisplay(); // Ekranı temizle
      ekran.setTextColor(BLACK); // Siyah yazı
      ekran.setTextSize(1); // Küçük yazı
      ekran.setCursor(4, 3); // Üst başlık konumu
      ekran.println(F("YILDIZ YAKALA")); // Oyunun adını yaz
      ekran.drawFastHLine(0, 12, 84, BLACK); // Başlık çizgisi
      ekran.setCursor(4, 18); // Orta satır
      ekran.print(F("Rekor: ")); // Rekor etiketi
      ekran.println(enYuksek); // Kayıtlı en yüksek skoru göster
      ekran.setCursor(4, 32); // Alt satır
      ekran.println(F("YESIL: BASLA")); // Nasıl başlanacağını yaz
      ekran.display(); // Ekranda göster
    } // çizim if bloğu biter
    return; // Oyun başlamadığı için geri kalanına geçme
  } // DURUM_BASLA biter

  if (durum == DURUM_BITTI) { // Oyun bittiyse...
    if (digitalRead(PIN_BTN_BAS) == LOW) { // Yeşil butona basıldıysa...
      delay(150); // Kısa bekleme
      oyunuSifirla(); // Yeni oyun başlat!
    } // if bloğu biter
    if (simdi - sonKareMs >= 120) { // Ekranı 120 ms'de bir çiz
      sonKareMs = simdi; // Zamanı güncelle
      ekran.clearDisplay(); // Ekranı temizle
      ekran.setCursor(12, 4); // Başlık konumu
      ekran.println(F("OYUN BITTI")); // Oyun sonu yazısı
      ekran.drawFastHLine(0, 14, 84, BLACK); // Ayırıcı çizgi
      ekran.setCursor(6, 18); // Skor satırı
      ekran.print(F("Skor: ")); // Etiket
      ekran.println(skor); // Bu oyundaki puan
      ekran.setCursor(6, 28); // Rekor satırı
      ekran.print(F("Rekor: ")); // Etiket
      ekran.println(enYuksek); // En yüksek puan
      ekran.setCursor(4, 39); // Alt satır
      ekran.println(F("YESIL: TEKRAR")); // Yeniden oynama ipucu
      ekran.display(); // Ekranda göster
    } // çizim if bloğu biter
    return; // Geri kalanına geçme
  } // DURUM_BITTI biter

  if (simdi - sonKareMs < 50) return; // Oyunu sabit hızda (~20 kare/sn) tutmak için 50 ms bekle
  sonKareMs = simdi; // Yeni kare zamanını kaydet

  int dx = analogRead(PIN_JOY_X) - merkezX; // Joystick'in merkezden sağa/sola sapması
  int dy = analogRead(PIN_JOY_Y) - merkezY; // Joystick'in merkezden yukarı/aşağı sapması

  if (abs(dx) > DEADZONE) { // Ölü bölgeden fazla itildiyse...
    oyuncuX += (dx > 0) ? 3 : -3; // ...gemiyi sağa (+3) veya sola (-3) kaydır
  } // X hareket if bloğu biter
  if (abs(dy) > DEADZONE) { // Ölü bölgeden fazla itildiyse...
    oyuncuY += (dy > 0) ? 2 : -2; // ...gemiyi aşağı (+2) veya yukarı (-2) kaydır
  } // Y hareket if bloğu biter

  oyuncuX = constrain(oyuncuX, 2, 74); // Gemi ekranın sağından/solundan dışarı çıkmasın
  oyuncuY = constrain(oyuncuY, 12, 42); // Gemi başlık çizgisinden veya alttan dışarı çıkmasın

  int hiz = 1 + (skor / 8); // Her 8 puanda nesneler biraz daha hızlansın!
  if (hiz > 4) hiz = 4; // Hız en fazla 4 olsun (oynanabilir kalsın)
  yildizY += hiz; // Yıldızı aşağı indir
  tasY    += hiz + 1; // Göktaşı yıldızdan biraz daha hızlı düşsün

  if (abs(yildizX - (oyuncuX + 4)) < 7 && abs(yildizY - (oyuncuY + 2)) < 6) { // Gemi yıldıza değdiyse...
    skor++; // ...1 puan kazan!
    tone(PIN_BUZZER, 1250, 50); // Neşeli yakalama sesi çal
    digitalWrite(PIN_LED, HIGH); // Mavi LED'i yak
    yildizX = random(6, 78); // Yeni yıldızı rastgele yerden bırak
    yildizY = 10; // Üstten başlat
  } else { // Yakalamadıysa...
    digitalWrite(PIN_LED, LOW); // Mavi LED'i söndür
  } // yıldız if/else biter

  if (abs(tasX - (oyuncuX + 4)) < 6 && abs(tasY - (oyuncuY + 2)) < 6) { // Göktaşı gemiye çarptıysa...
    can--; // ...1 can kaybet!
    tone(PIN_BUZZER, 220, 180); // Kalın çarpma sesi çal
    tasX = random(6, 78); // Göktaşını yeni rastgele yere ışınla
    tasY = 10; // Üstten başlat
    if (can <= 0) { // Canlar bittiyse...
      if (skor > enYuksek) { // Rekor kırıldıysa...
        enYuksek = skor; // ...yeni rekoru güncelle
        yuksekSkorKaydet(enYuksek); // ...EEPROM defterine kalıcı yaz!
      } // rekor if bloğu biter
      durum = DURUM_BITTI; // Oyun bitti ekranına geç
      return; // Bu turu sonlandır
    } // can bitti if bloğu biter
  } // göktaşı if bloğu biter

  if (yildizY > 47) { yildizX = random(6, 78); yildizY = 10; } // Aşağı düşen yıldızı yukarı al
  if (tasY > 47)    { tasX    = random(6, 78); tasY    = 10; } // Aşağı düşen göktaşını yukarı al

  ekran.clearDisplay(); // Yeni kare için ekranı temizle
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("S:")); // Skor etiketi
  ekran.print(skor); // Güncel puan
  ekran.setCursor(52, 0); // Sağ üst köşe
  ekran.print(F("C:")); // Can etiketi
  ekran.print(can); // Kalan can
  ekran.drawFastHLine(0, 9, 84, BLACK); // Skor şeridi altına çizgi

  ekran.drawCircle(yildizX, yildizY, 2, BLACK); // Yıldızı küçük boş halka olarak çiz
  ekran.fillRect(tasX - 2, tasY - 2, 5, 5, BLACK); // Göktaşını dolu kare olarak çiz
  ekran.fillRect(oyuncuX, oyuncuY, 9, 4, BLACK); // Uzay gemisinin gövdesini çiz
  ekran.drawPixel(oyuncuX + 4, oyuncuY - 1, BLACK); // Uzay gemisinin burnunu çiz

  ekran.display(); // Hazırlanan oyun karesini ekranda göster
} // loop() biter
