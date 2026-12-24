/**
 * Ders 15 — Joystick Bulutcuk ile 5110 Ekranda Mini Oyun Konsolu ("Yıldız Yakala")
 *
 * Joystick Bulutcuk YALNIZCA Port C (Kırmızı) üzerine takılır:
 *   - X ekseni: A5
 *   - Y ekseni: A4
 *
 * Oyun kuralları:
 *  - Joystick ile oyuncu gemisini kontrol ederek düşen yıldızları yakalayın (+1 puan)
 *  - Göktaşlarından (dolu kareler) kaçın! Çarparsanız 1 can kaybedersiniz.
 *  - 3 can bitince oyun sona erer; en yüksek skor ATmega328P EEPROM belleğine
 *    kalıcı olarak kaydedilir (elektrik kesilse bile silinmez!).
 *  - Yeniden başlatmak için Yeşil butona (A0) basın.
 *
 * Bağlantı:
 *  - Joystick Bulutcuk -> Port C (Kırmızı: X=A5, Y=A4)
 */

#include <Adafruit_GFX.h>
#include <Adafruit_PCD8544.h>
#include <EEPROM.h>

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);

constexpr uint8_t PIN_JOY_X   = A5; // Joystick etiketi: "X-A5"
constexpr uint8_t PIN_JOY_Y   = A4; // Joystick etiketi: "Y-A4"
constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_LED     = 13;
constexpr uint8_t PIN_BTN_BAS = A0; // Yeşil buton: başlat / yeniden başlat

// EEPROM adresleri
constexpr int EEPROM_IMZA_ADRES = 0;
constexpr int EEPROM_SKOR_ADRES = 1;
constexpr uint8_t EEPROM_IMZA   = 0xB7; // İlk açılışta geçersiz 0xFF'yi ayırt eder

// Ölü bölge (deadzone) — merkez etrafında titremeyi önler
constexpr int DEADZONE = 90;
int merkezX = 512;
int merkezY = 512;

// Oyun durumu
enum OyunDurumu { DURUM_BASLA, DURUM_OYNA, DURUM_BITTI };
OyunDurumu durum = DURUM_BASLA;

int oyuncuX = 40;
int oyuncuY = 38;
int yildizX = 20, yildizY = 12;
int tasX = 60, tasY = 10;

int skor = 0;
int enYuksek = 0;
int can = 3;
unsigned long sonKareMs = 0;

int yuksekSkorOku() {
  if (EEPROM.read(EEPROM_IMZA_ADRES) != EEPROM_IMZA) {
    return 0;
  }
  return EEPROM.read(EEPROM_SKOR_ADRES);
}

void yuksekSkorKaydet(int yeniSkor) {
  if (yeniSkor > 255) yeniSkor = 255;
  // EEPROM.update yalnızca değer değiştiyse yazar -> bellek ömrünü uzatır!
  EEPROM.update(EEPROM_IMZA_ADRES, EEPROM_IMZA);
  EEPROM.update(EEPROM_SKOR_ADRES, (uint8_t)yeniSkor);
}

void oyunuSifirla() {
  oyuncuX = 40;
  oyuncuY = 38;
  yildizX = random(6, 78);
  yildizY = 11;
  tasX    = random(6, 78);
  tasY    = -6;
  skor    = 0;
  can     = 3;
  durum   = DURUM_OYNA;
  tone(PIN_BUZZER, 660, 80);
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BTN_BAS, INPUT_PULLUP);
  randomSeed(analogRead(A6));

  // Açılışta joystick merkez kalibrasyonu
  long sx = 0, sy = 0;
  for (int i = 0; i < 8; i++) {
    sx += analogRead(PIN_JOY_X);
    sy += analogRead(PIN_JOY_Y);
    delay(10);
  }
  merkezX = (int)(sx / 8);
  merkezY = (int)(sy / 8);

  enYuksek = yuksekSkorOku();

  ekran.begin();
  ekran.setContrast(55);
  Serial.println(F("Ders 15: Yildiz Yakala Oyunu hazir!"));
}

void loop() {
  unsigned long simdi = millis();

  if (durum == DURUM_BASLA) {
    if (digitalRead(PIN_BTN_BAS) == LOW) {
      delay(150);
      oyunuSifirla();
    }
    if (simdi - sonKareMs >= 100) {
      sonKareMs = simdi;
      ekran.clearDisplay();
      ekran.setTextColor(BLACK);
      ekran.setTextSize(1);
      ekran.setCursor(4, 3);
      ekran.println(F("YILDIZ YAKALA"));
      ekran.drawFastHLine(0, 12, 84, BLACK);
      ekran.setCursor(4, 18);
      ekran.print(F("Rekor: "));
      ekran.println(enYuksek);
      ekran.setCursor(4, 32);
      ekran.println(F("YESIL: BASLA"));
      ekran.display();
    }
    return;
  }

  if (durum == DURUM_BITTI) {
    if (digitalRead(PIN_BTN_BAS) == LOW) {
      delay(150);
      oyunuSifirla();
    }
    if (simdi - sonKareMs >= 120) {
      sonKareMs = simdi;
      ekran.clearDisplay();
      ekran.setCursor(12, 4);
      ekran.println(F("OYUN BITTI"));
      ekran.drawFastHLine(0, 14, 84, BLACK);
      ekran.setCursor(6, 18);
      ekran.print(F("Skor: "));
      ekran.println(skor);
      ekran.setCursor(6, 28);
      ekran.print(F("Rekor: "));
      ekran.println(enYuksek);
      ekran.setCursor(4, 39);
      ekran.println(F("YESIL: TEKRAR"));
      ekran.display();
    }
    return;
  }

  // Sabit FPS oyun döngüsü (~20 FPS = 50 ms)
  if (simdi - sonKareMs < 50) return;
  sonKareMs = simdi;

  // Joystick okuma + ölü bölge (deadzone)
  int dx = analogRead(PIN_JOY_X) - merkezX;
  int dy = analogRead(PIN_JOY_Y) - merkezY;

  if (abs(dx) > DEADZONE) {
    oyuncuX += (dx > 0) ? 3 : -3;
  }
  if (abs(dy) > DEADZONE) {
    oyuncuY += (dy > 0) ? 2 : -2;
  }

  oyuncuX = constrain(oyuncuX, 2, 74);
  oyuncuY = constrain(oyuncuY, 12, 42);

  // Nesneleri aşağı indir (skor arttıkça hızlanır!)
  int hiz = 1 + (skor / 8);
  if (hiz > 4) hiz = 4;
  yildizY += hiz;
  tasY    += hiz + 1;

  // Yıldız yakalama kontrolü
  if (abs(yildizX - (oyuncuX + 4)) < 7 && abs(yildizY - (oyuncuY + 2)) < 6) {
    skor++;
    tone(PIN_BUZZER, 1250, 50);
    digitalWrite(PIN_LED, HIGH);
    yildizX = random(6, 78);
    yildizY = 10;
  } else {
    digitalWrite(PIN_LED, LOW);
  }

  // Göktaşı çarpışma kontrolü
  if (abs(tasX - (oyuncuX + 4)) < 6 && abs(tasY - (oyuncuY + 2)) < 6) {
    can--;
    tone(PIN_BUZZER, 220, 180);
    tasX = random(6, 78);
    tasY = 10;
    if (can <= 0) {
      if (skor > enYuksek) {
        enYuksek = skor;
        yuksekSkorKaydet(enYuksek);
      }
      durum = DURUM_BITTI;
      return;
    }
  }

  if (yildizY > 47) { yildizX = random(6, 78); yildizY = 10; }
  if (tasY > 47)    { tasX    = random(6, 78); tasY    = 10; }

  // Çizim
  ekran.clearDisplay();
  ekran.setCursor(0, 0);
  ekran.print(F("S:"));
  ekran.print(skor);
  ekran.setCursor(52, 0);
  ekran.print(F("C:"));
  ekran.print(can);
  ekran.drawFastHLine(0, 9, 84, BLACK);

  // Yıldız (küçük artı/daire)
  ekran.drawCircle(yildizX, yildizY, 2, BLACK);
  // Göktaşı (dolu kare)
  ekran.fillRect(tasX - 2, tasY - 2, 5, 5, BLACK);
  // Oyuncu gemisi (yatay çubuk + burun)
  ekran.fillRect(oyuncuX, oyuncuY, 9, 4, BLACK);
  ekran.drawPixel(oyuncuX + 4, oyuncuY - 1, BLACK);

  ekran.display();
}
