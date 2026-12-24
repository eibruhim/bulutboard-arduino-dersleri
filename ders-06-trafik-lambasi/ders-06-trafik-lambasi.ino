/**
 * Ders 06 — Trafik Lambası Bulutcuk ve Durum Makinesi (State Machine)
 *
 * Trafik Lambası Bulutcuk üzerindeki 3 adreslenebilir LED'i (Kırmızı, Sarı, Yeşil)
 * delay() KULLANMADAN bir durum makinesi (enum + millis()) ile yönetir.
 *
 * Özellikler:
 *  - Normal döngü: Kırmızı (5 sn) -> Kırmızı+Sarı (1.5 sn) -> Yeşil (5 sn) -> Sarı (2 sn)
 *  - Yaya geçidi butonu (Yeşil Buton A0): Herhangi bir anda basıldığında talep
 *    kaydedilir ve bir sonraki güvenli geçişte yaya geçişi için Kırmızı yanar,
 *    buzzer görme engelliler için düzenli bip sesi üretir!
 *
 * Bağlantı:
 *  - Trafik Lambası Bulutcuk -> Port E (Mor, D6)
 */

#include <Adafruit_NeoPixel.h>

constexpr uint8_t PIN_TRAFIK  = 6;  // Port E (Mor, D6)
constexpr uint8_t ADET_LED    = 3;  // 0=Kırmızı (üst), 1=Sarı (orta), 2=Yeşil (alt)
constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_YAYA_BTN = A0; // Yeşil buton

Adafruit_NeoPixel trafik(ADET_LED, PIN_TRAFIK, NEO_GRB + NEO_KHZ800);

enum TrafikDurumu {
  DURUM_KIRMIZI,
  DURUM_KIRMIZI_SARI,
  DURUM_YESIL,
  DURUM_SARI
};

TrafikDurumu durum = DURUM_KIRMIZI;
unsigned long durumBaslangicMs = 0;
unsigned long sonBipMs = 0;
bool yayaTalebi = false;

// Yaya butonu debounce değişkenleri
bool yayaOncekiHam = false;
bool yayaKararli = false;
unsigned long yayaSonDegisimMs = 0;
constexpr unsigned long DEBOUNCE_MS = 25;

// Süreler (milisaniye)
constexpr unsigned long SURE_KIRMIZI      = 5000;
constexpr unsigned long SURE_KIRMIZI_SARI = 1500;
constexpr unsigned long SURE_YESIL        = 5000;
constexpr unsigned long SURE_SARI         = 2000;

void lambalariGuncelle(bool kirmizi, bool sari, bool yesil) {
  trafik.setPixelColor(0, kirmizi ? trafik.Color(255, 0, 0)   : 0);
  trafik.setPixelColor(1, sari    ? trafik.Color(255, 160, 0) : 0);
  trafik.setPixelColor(2, yesil   ? trafik.Color(0, 255, 0)   : 0);
  trafik.show();
}

void durumaGec(TrafikDurumu yeniDurum) {
  durum = yeniDurum;
  durumBaslangicMs = millis();

  switch (durum) {
    case DURUM_KIRMIZI:
      lambalariGuncelle(true, false, false);
      Serial.println(yayaTalebi ? F("DURUM: KIRMIZI (YAYA GECIYOR)") : F("DURUM: KIRMIZI"));
      break;
    case DURUM_KIRMIZI_SARI:
      lambalariGuncelle(true, true, false);
      Serial.println(F("DURUM: KIRMIZI + SARI (HAZIRLAN)"));
      break;
    case DURUM_YESIL:
      yayaTalebi = false;
      lambalariGuncelle(false, false, true);
      Serial.println(F("DURUM: YESIL (GEC)"));
      break;
    case DURUM_SARI:
      lambalariGuncelle(false, true, false);
      Serial.println(F("DURUM: SARI (YAVASLA)"));
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(PIN_YAYA_BTN, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  trafik.begin();
  trafik.setBrightness(55);
  durumaGec(DURUM_KIRMIZI);

  Serial.println(F("Ders 06: Akilli Trafik Lambasi hazir!"));
  Serial.println(F("Yaya gecisi talebi icin YESIL butona (A0) basin."));
}

void loop() {
  unsigned long simdi = millis();
  unsigned long gecenSure = simdi - durumBaslangicMs;

  // Bloklamasız + debounce'lu yaya butonu kontrolü (her milisaniye dinlenir!)
  bool hamBasili = (digitalRead(PIN_YAYA_BTN) == LOW);
  if (hamBasili != yayaOncekiHam) {
    yayaOncekiHam = hamBasili;
    yayaSonDegisimMs = simdi;
  }
  if ((simdi - yayaSonDegisimMs) >= DEBOUNCE_MS && hamBasili != yayaKararli) {
    yayaKararli = hamBasili;
    if (yayaKararli && !yayaTalebi) {
      yayaTalebi = true;
      tone(PIN_BUZZER, 1200, 80); // Talep alındı onayı
      Serial.println(F(">> Yaya talebi alindi!"));
    }
  }

  // Durum makinesi geçişleri
  switch (durum) {
    case DURUM_KIRMIZI:
      // Yaya talebi varsa son 1.5 saniyede hızlı bip, öncesinde yavaş bip
      if (yayaTalebi) {
        unsigned long bipAralik = (gecenSure > SURE_KIRMIZI - 1500) ? 200 : 600;
        if (simdi - sonBipMs >= bipAralik) {
          sonBipMs = simdi;
          tone(PIN_BUZZER, 900, 80);
        }
      }
      if (gecenSure >= SURE_KIRMIZI) durumaGec(DURUM_KIRMIZI_SARI);
      break;

    case DURUM_KIRMIZI_SARI:
      if (gecenSure >= SURE_KIRMIZI_SARI) durumaGec(DURUM_YESIL);
      break;

    case DURUM_YESIL:
      // Yaya bekliyorsa araçlara yeşil süreyi 2 saniyeye indirerek güvenle kısalt
      if (gecenSure >= (yayaTalebi ? 2000UL : SURE_YESIL)) durumaGec(DURUM_SARI);
      break;

    case DURUM_SARI:
      if (gecenSure >= SURE_SARI) durumaGec(DURUM_KIRMIZI);
      break;
  }
}
