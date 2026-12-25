/**
 * Ders 18 — Röle Bulutcuk ile Düşük Voltajlı Otomasyon ve Güvenlik
 *
 * Küçük bir sinyalle pilli/düşük voltajlı bir cihazı "tık!" sesiyle
 * 3 farklı modda açıp kapatır (Sarı buton A3 ile mod değişir).
 * DİKKAT: 220V prize asla bağlama! Yalnızca 5V-12V DC pilli yükler içindir.
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_ROLE       = 4; // Röle Bulutcuk pini (Port A = D4)
constexpr uint8_t PIN_LDR        = A6; // Işık sensörü (LDR) pini (Port B = A6)
constexpr uint8_t PIN_DOKUNMATIK = 5; // Dokunmatik Bulutcuk pini (Port D = D5)
constexpr uint8_t PIN_MOD_BTN    = A3; // Sarı buton: mod seçimi
constexpr uint8_t PIN_BUZZER     = 2; // Onay sesi için buzzer (2)

constexpr bool ROLE_AKTIF_HIGH = true; // Rölen ters çalışıyorsa bunu false yap!

constexpr int LDR_KARANLIK = 380; // Bu değerin altı karanlık (otomatik aç)
constexpr int LDR_AYDINLIK = 520; // Bu değerin üstü aydınlık (otomatik kapat)
constexpr unsigned long ZAMANLI_SURE_MS = 10000UL; // Zamanlı modda 10 saniye sonra kendi kapanır

enum RoleModu { MOD_MANUEL, MOD_OTOMATIK, MOD_ZAMANLI }; // 3 çalışma modu
RoleModu aktifMod = MOD_MANUEL; // Manuel modla başla

bool roleAcik = false; // Röle şu an açık mı? (başta kapalı)
bool oncekiDokunma = false; // Önceki dokunma durumu (tek dokunuş algılama)
unsigned long acilmaMs = 0; // Rölenin en son açıldığı an
unsigned long sonModBtnMs = 0; // Mod butonu ark önleme zamanı

void roleYaz(bool acik) { // Röleyi güvenle açıp kapatan fonksiyon
  if (acik == roleAcik) return; // Zaten aynı durumdaysa boşuna tekrar tıklatma
  roleAcik = acik; // Yeni durumu kaydet
  bool seviye = ROLE_AKTIF_HIGH ? acik : !acik; // Aktif-HIGH/LOW ayarına göre sinyal üret
  digitalWrite(PIN_ROLE, seviye ? HIGH : LOW); // Röleye elektrik sinyalini gönder
  if (acik) { // Açıldıysa...
    acilmaMs = millis(); // ...zamanlayıcı için açılış anını kaydet
    tone(PIN_BUZZER, 900, 60); // ...ince onay bip'i çal
  } else { // Kapandıysa...
    tone(PIN_BUZZER, 500, 60); // ...kalın kapanış bip'i çal
  } // if/else biter
  Serial.println(acik ? F(">> ROLE: CEKTI (ACIK)") : F(">> ROLE: BIRAKTI (KAPALI)")); // Bilgisayara bildir
} // roleYaz() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_ROLE, OUTPUT); // Röle pinini çıkış yap
  digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH); // Güvenlik: kart açılınca röle KAPALI başlasın!

  pinMode(PIN_DOKUNMATIK, INPUT); // Dokunmatik sensörü giriş yap
  pinMode(PIN_MOD_BTN, INPUT_PULLUP); // Sarı butonu giriş yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  Serial.println(F("Ders 18: Role Otomasyon ve Guvenlik hazir!")); // Açılış mesajı
  Serial.println(F("DIKKAT: Yalnizca dusuk voltajli DC yuk baglayin!")); // Güvenlik hatırlatması
} // setup() biter

void loop() { // Sürekli tekrar eder
  unsigned long simdi = millis(); // Kartın saatini oku

  if (digitalRead(PIN_MOD_BTN) == LOW && (simdi - sonModBtnMs >= 300)) { // Sarı butona basıldıysa...
    sonModBtnMs = simdi; // Zamanı güncelle
    aktifMod = (RoleModu)((aktifMod + 1) % 3); // 0 -> 1 -> 2 -> 0 mod döngüsü
    tone(PIN_BUZZER, 1200, 40); // Kısa mod değişim sesi
  } // mod buton if bloğu biter

  bool dokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH); // Dokunmatik sensöre şu an dokunuluyor mu?
  bool dokunmaTetik = (dokunma && !oncekiDokunma); // Sadece ilk dokunuş anında true!
  oncekiDokunma = dokunma; // Bir sonraki tur için sakla

  int isik = analogRead(PIN_LDR); // Ortam ışığını oku (0-1023)
  const char* modAdi = "MANUEL"; // Ekranda görünecek mod adı

  switch (aktifMod) { // Seçili moda göre röleyi yönet
    case MOD_MANUEL: // Elle dokunarak aç/kapa
      modAdi = "MANUEL"; // Başlık
      if (dokunmaTetik) roleYaz(!roleAcik); // Dokunulduysa röleyi tersine çevir
      break; // çık

    case MOD_OTOMATIK: // Işığa göre kendi aç/kapa
      modAdi = "OTOMATIK"; // Başlık
      if (!roleAcik && isik < LDR_KARANLIK)      roleYaz(true); // Karanlıksa aç
      else if (roleAcik && isik > LDR_AYDINLIK)  roleYaz(false); // Aydınlıksa kapat
      break; // çık

    case MOD_ZAMANLI: // 10 saniyelik merdiven otomatiği
      modAdi = "ZAMANLI"; // Başlık
      if (dokunmaTetik) roleYaz(true); // Dokununca 10 sn başlat
      if (roleAcik && (simdi - acilmaMs >= ZAMANLI_SURE_MS)) { // 10 sn dolduysa...
        roleYaz(false); // ...güvenlik için otomatik kapat!
      } // süre if bloğu biter
      break; // çık
  } // switch bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("ROLE: ")); // Başlık etiketi
  ekran.print(modAdi); // Mod adını yaz
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

  ekran.setTextSize(2); // Büyük yazı
  ekran.setCursor(10, 14); // Orta konum
  ekran.print(roleAcik ? F("ACIK") : F("KAPALI")); // Röle durumunu büyük yaz
  ekran.setTextSize(1); // Küçük yazı

  ekran.setCursor(0, 32); // Işık satırı
  ekran.print(F("Isik ADC: ")); // Etiket
  ekran.print(isik); // Işık sayısını yaz

  ekran.setCursor(0, 40); // En alt satır
  if (aktifMod == MOD_ZAMANLI && roleAcik) { // Zamanlı modda çalışıyorsa kalan süreyi göster
    unsigned long kalan = (ZAMANLI_SURE_MS - (simdi - acilmaMs)) / 1000UL; // Kalan saniyeyi hesapla
    ekran.print(F("Kalan: ")); // Etiket
    ekran.print(kalan); // Kalan saniye
    ekran.print(F(" sn")); // Birim
  } else { // Diğer durumlarda ipucu göster
    ekran.print(F("SARI: MOD DEG")); // Mod değiştirme ipucu
  } // if/else biter
  ekran.display(); // Çizimleri ekrana gönder

  delay(80); // 80 ms bekle
} // loop() biter
