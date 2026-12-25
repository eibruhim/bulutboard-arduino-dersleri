/**
 * Ders 06 — Trafik Lambası Bulutcuk ve Durum Makinesi (State Machine)
 *
 * delay() kullanmadan gerçek bir akıllı trafik ışığı çalıştırır.
 * Yeşil buton (A0) yaya geçidi düğmesidir: basınca sesli geçiş açılır!
 */

#include <Adafruit_NeoPixel.h> // Renkli 3'lü trafik lambası LED'lerini yöneten kütüphane

constexpr uint8_t PIN_TRAFIK  = 6; // Trafik Lambası Bulutcuk pini (Port E = 6)
constexpr uint8_t ADET_LED    = 3; // Üst=0 (Kırmızı), Orta=1 (Sarı), Alt=2 (Yeşil) -> 3 LED
constexpr uint8_t PIN_BUZZER  = 2; // Yaya sesli uyarısı için buzzer pini (2)
constexpr uint8_t PIN_YAYA_BTN = A0; // Yaya geçidi talebi için Yeşil buton (A0)

Adafruit_NeoPixel trafik(ADET_LED, PIN_TRAFIK, NEO_GRB + NEO_KHZ800); // 3'lü trafik lambasını tanıt

enum TrafikDurumu { // Trafik lambasının olabileceği 4 durum
  DURUM_KIRMIZI, // Araçlar DURUR
  DURUM_KIRMIZI_SARI, // Araçlar HAZIRLANIR
  DURUM_YESIL, // Araçlar GEÇER
  DURUM_SARI // Araçlar YAVAŞLAR
}; // enum tanımı biter

TrafikDurumu durum = DURUM_KIRMIZI; // Başlangıçta kırmızı ışık yansın
unsigned long durumBaslangicMs = 0; // Bu durumun ne zaman başladığını tutan saat
unsigned long sonBipMs = 0; // En son yaya bip sesinin çaldığı an
bool yayaTalebi = false; // Bir yaya butona bastı mı? (başta hayır)

bool yayaOncekiHam = false; // Debounce: butonun bir önceki ham okuması
bool yayaKararli = false; // Debounce: butonun kararlı (titremesiz) durumu
unsigned long yayaSonDegisimMs = 0; // Debounce: en son değişim anı
constexpr unsigned long DEBOUNCE_MS = 25; // Düğme 25 ms sabit kalırsa basışı kabul et

constexpr unsigned long SURE_KIRMIZI      = 5000; // Kırmızı ışık süresi: 5 saniye
constexpr unsigned long SURE_KIRMIZI_SARI = 1500; // Kırmızı+Sarı süresi: 1.5 saniye
constexpr unsigned long SURE_YESIL        = 5000; // Normal yeşil ışık süresi: 5 saniye
constexpr unsigned long SURE_SARI         = 2000; // Sarı ışık süresi: 2 saniye

void lambalariGuncelle(bool kirmizi, bool sari, bool yesil) { // Hangi lambaların yanacağını ayarlayan fonksiyon
  trafik.setPixelColor(0, kirmizi ? trafik.Color(255, 0, 0)   : 0); // Üst LED: açıksa kırmızı, kapalıysa 0
  trafik.setPixelColor(1, sari    ? trafik.Color(255, 160, 0) : 0); // Orta LED: açıksa sarı, kapalıysa 0
  trafik.setPixelColor(2, yesil   ? trafik.Color(0, 255, 0)   : 0); // Alt LED: açıksa yeşil, kapalıysa 0
  trafik.show(); // Seçimleri lambaya gönder
} // lambalariGuncelle() biter

void durumaGec(TrafikDurumu yeniDurum) { // Yeni bir trafik durumuna geçen fonksiyon
  durum = yeniDurum; // Yeni durumu kaydet
  durumBaslangicMs = millis(); // Bu durumun kronometresini başlat

  switch (durum) { // Yeni duruma göre ışıkları yak ve bilgi yaz
    case DURUM_KIRMIZI: // Kırmızıya geçildiyse
      lambalariGuncelle(true, false, false); // Yalnızca kırmızıyı yak
      Serial.println(yayaTalebi ? F("DURUM: KIRMIZI (YAYA GECIYOR)") : F("DURUM: KIRMIZI")); // Mesajı yaz
      break; // çık
    case DURUM_KIRMIZI_SARI: // Kırmızı+Sarıya geçildiyse
      lambalariGuncelle(true, true, false); // Kırmızı ve sarıyı birlikte yak
      Serial.println(F("DURUM: KIRMIZI + SARI (HAZIRLAN)")); // Mesajı yaz
      break; // çık
    case DURUM_YESIL: // Yeşile geçildiyse
      yayaTalebi = false; // Yaya geçidi bitti, talebi sıfırla
      lambalariGuncelle(false, false, true); // Yalnızca yeşili yak
      Serial.println(F("DURUM: YESIL (GEC)")); // Mesajı yaz
      break; // çık
    case DURUM_SARI: // Sarıya geçildiyse
      lambalariGuncelle(false, true, false); // Yalnızca sarıyı yak
      Serial.println(F("DURUM: SARI (YAVASLA)")); // Mesajı yaz
      break; // çık
  } // switch bloğu biter
} // durumaGec() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_YAYA_BTN, INPUT_PULLUP); // Yaya butonunu iç yay dirençli giriş yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  trafik.begin(); // Trafik lambasını başlat
  trafik.setBrightness(55); // Parlaklığı 55/255 olarak ayarla
  durumaGec(DURUM_KIRMIZI); // Kırmızı ışıkla güvenle başla

  Serial.println(F("Ders 06: Akilli Trafik Lambasi hazir!")); // Açılış mesajı
  Serial.println(F("Yaya gecisi talebi icin YESIL butona (A0) basin.")); // Kullanım talimatı
} // setup() biter

void loop() { // Sürekli tekrar eder
  unsigned long simdi = millis(); // Kartın saatini oku
  unsigned long gecenSure = simdi - durumBaslangicMs; // Bu ışıkta kaç ms geçtiğini bul

  bool hamBasili = (digitalRead(PIN_YAYA_BTN) == LOW); // Yaya butonuna şu an basılıyor mu?
  if (hamBasili != yayaOncekiHam) { // Buton durumu değiştiyse...
    yayaOncekiHam = hamBasili; // ...önceki ham durumu güncelle
    yayaSonDegisimMs = simdi; // ...debounce saatini sıfırla
  } // if bloğu biter
  if ((simdi - yayaSonDegisimMs) >= DEBOUNCE_MS && hamBasili != yayaKararli) { // 25 ms sabit kaldıysa...
    yayaKararli = hamBasili; // ...yeni kararlı durumu kabul et
    if (yayaKararli && !yayaTalebi) { // Gerçekten basıldıysa ve henüz talep yoksa...
      yayaTalebi = true; // ...yaya talebini kaydet!
      tone(PIN_BUZZER, 1200, 80); // ..."talebin alındı" kısa bip sesi çal
      Serial.println(F(">> Yaya talebi alindi!")); // Bilgisayara da bildir
    } // iç if bloğu biter
  } // debounce if bloğu biter

  switch (durum) { // Aktif ışık durumuna göre ne yapılacağına karar ver
    case DURUM_KIRMIZI: // Kırmızı yanıyorsa
      if (yayaTalebi) { // Yaya geçiyorsa görme engelliler için sesli sinyal ver
        unsigned long bipAralik = (gecenSure > SURE_KIRMIZI - 1500) ? 200 : 600; // Son 1.5 sn'de hızlı bip!
        if (simdi - sonBipMs >= bipAralik) { // Bip zamanı geldiyse...
          sonBipMs = simdi; // ...saati güncelle
          tone(PIN_BUZZER, 900, 80); // ...80 ms bip sesi çal
        } // bip if bloğu biter
      } // yaya if bloğu biter
      if (gecenSure >= SURE_KIRMIZI) durumaGec(DURUM_KIRMIZI_SARI); // 5 sn dolduysa Kırmızı+Sarıya geç
      break; // çık

    case DURUM_KIRMIZI_SARI: // Kırmızı+Sarı yanıyorsa
      if (gecenSure >= SURE_KIRMIZI_SARI) durumaGec(DURUM_YESIL); // 1.5 sn dolduysa Yeşile geç
      break; // çık

    case DURUM_YESIL: // Yeşil yanıyorsa
      if (gecenSure >= (yayaTalebi ? 2000UL : SURE_YESIL)) durumaGec(DURUM_SARI); // Yaya bekliyorsa 2 sn, yoksa 5 sn sonra Sarıya geç
      break; // çık

    case DURUM_SARI: // Sarı yanıyorsa
      if (gecenSure >= SURE_SARI) durumaGec(DURUM_KIRMIZI); // 2 sn dolduysa Kırmızıya dön
      break; // çık
  } // switch bloğu biter
} // loop() biter
