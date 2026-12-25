/**
 * Ders 19 — Bluetooth Bulutcuk (HC-06) ile Telefonla Kablosuz Kontrol
 *
 * Telefondaki Bluetooth uygulamasından yazı yazarak LED'i, röleyi,
 * sokak lambasını, Rengarenk halkayı ve buzzer'ı kablosuz yönetir!
 * NOT: Kodu yüklerken Bluetooth modülünü çıkarmayı unutma!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Rengarenk halka sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_ROLE   = 4; // Röle pini (Port A = D4)
constexpr uint8_t PIN_LAMBA  = 5; // Sokak lambası pini (Port D = D5, PWM destekli)
constexpr uint8_t PIN_HALKA  = 6; // Rengarenk halka pini (Port E = D6)
constexpr uint8_t PIN_LED    = 13; // Mavi LED pini (13)
constexpr uint8_t PIN_BUZZER = 2; // Buzzer pini (2)

constexpr bool ROLE_AKTIF_HIGH = true; // Rölen ters çalışıyorsa false yap!

Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800); // 4 LED'li Rengarenk halkayı tanıt

char tampon[36]; // Telefondan gelen harfleri biriktiren sabit kutu (String kullanmayız -> RAM güvenli!)
uint8_t tamponIdx = 0; // Kutuda şu an kaç harf birikti?
bool tamponTasti = false; // Çok uzun/bozuk mesaj gelirse işaretler ve sonraki komutu korur

bool ledDurum = false; // Mavi LED açık mı?
bool roleDurum = false; // Röle açık mı?
uint8_t lambaPwm = 0; // Sokak lambasının parlaklığı (0-255)
uint8_t sonR = 0, sonG = 0, sonB = 0; // Rengarenk halkanın son kırmızı, yeşil, mavi değerleri
char sonKomut[16] = "HAZIR"; // Ekranda gösterilecek son alınan komut

void ekraniGuncelle() { // Tüm güncel durumu Nokia 5110 ekrana çizen fonksiyon
  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("BLUETOOTH HC06")); // Başlık
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi

  ekran.setCursor(0, 12); // Komut satırı
  ekran.print(F("Son: ")); // Etiket
  ekran.println(sonKomut); // En son gelen komut

  ekran.setCursor(0, 22); // LED ve Röle satırı
  ekran.print(F("LED:")); // LED etiketi
  ekran.print(ledDurum ? F("AC") : F("KP")); // LED açık/kapalı
  ekran.print(F(" ROL:")); // Röle etiketi
  ekran.print(roleDurum ? F("AC") : F("KP")); // Röle açık/kapalı

  ekran.setCursor(0, 32); // Lamba satırı
  ekran.print(F("Lamba PWM: ")); // Etiket
  ekran.println(lambaPwm); // Parlaklık sayısı

  ekran.setCursor(0, 41); // RGB satırı
  ekran.print(F("RGB:")); // Etiket
  ekran.print(sonR); ekran.print(','); // Kırmızı değeri
  ekran.print(sonG); ekran.print(','); // Yeşil değeri
  ekran.print(sonB); // Mavi değeri
  ekran.display(); // Ekranda göster
} // ekraniGuncelle() biter

void halkaAyarla(uint8_t r, uint8_t g, uint8_t b) { // Halkayı verilen RGB rengine boyar
  sonR = r; sonG = g; sonB = b; // Son rengi ekranda göstermek için kaydet
  uint32_t renk = halka.Color(r, g, b); // RGB sayılarından renk oluştur
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk); // 4 LED'e aynı rengi ver
  halka.show(); // Rengi halkaya gönder
} // halkaAyarla() biter

void komutIsle(char* satir) { // Telefondan gelen komutu okuyup gereğini yapan fonksiyon
  for (char* p = satir; *p; p++) { // Tüm küçük harfleri büyük harfe çevir (led:1 = LED:1!)
    if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A'); // Küçük harfi büyüt
  } // for döngüsü biter
  strncpy(sonKomut, satir, 15); // Ekrana sığsın diye ilk 15 harfi kopyala
  sonKomut[15] = '\0'; // Metin sonu işaretini garantiye al

  if (strcmp(satir, "LED:1") == 0) { // "LED:1" geldiyse...
    ledDurum = true; // Durumu kaydet
    digitalWrite(PIN_LED, HIGH); // Mavi LED'i aç
    Serial.println(F("OK LED ACIK")); // Telefona onay yolla
  } else if (strcmp(satir, "LED:0") == 0) { // "LED:0" geldiyse...
    ledDurum = false; // Durumu kaydet
    digitalWrite(PIN_LED, LOW); // Mavi LED'i kapat
    Serial.println(F("OK LED KAPALI")); // Telefona onay yolla
  } else if (strcmp(satir, "ROLE:1") == 0) { // "ROLE:1" geldiyse...
    roleDurum = true; // Durumu kaydet
    digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? HIGH : LOW); // Röleyi aç
    Serial.println(F("OK ROLE ACIK")); // Telefona onay yolla
  } else if (strcmp(satir, "ROLE:0") == 0) { // "ROLE:0" geldiyse...
    roleDurum = false; // Durumu kaydet
    digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH); // Röleyi kapat
    Serial.println(F("OK ROLE KAPALI")); // Telefona onay yolla
  } else if (strncmp(satir, "LAMBA:", 6) == 0) { // "LAMBA:" ile başlıyorsa...
    char* sonPtr = nullptr; // Sayının nerede bittiğini görmek için işaretçi
    long val = strtol(satir + 6, &sonPtr, 10); // Yazıyı tam sayıya çevir (ör. "180" -> 180)
    if (sonPtr == satir + 6 || *sonPtr != '\0') { // Sayı değilse (ör. "LAMBA:abc")...
      Serial.println(F("HATA: LAMBA:0..255 kullanin")); // ...nazik hata mesajı gönder!
    } else { // Geçerli bir sayıysa...
      lambaPwm = (uint8_t)constrain(val, 0L, 255L); // 0-255 aralığına kırp
      analogWrite(PIN_LAMBA, lambaPwm); // Lambanın parlaklığını ayarla
      Serial.print(F("OK LAMBA PWM=")); // Onay etiketi
      Serial.println(lambaPwm); // Ayarlanan değeri telefona yaz
    } // sayı doğrulama if/else biter
  } else if (strncmp(satir, "RENK:", 5) == 0) { // "RENK:" ile başlıyorsa...
    int r = 0, g = 0, b = 0; // Kırmızı, yeşil, mavi kutuları
    if (sscanf(satir + 5, "%d,%d,%d", &r, &g, &b) == 3) { // Virgülle ayrılmış 3 sayı varsa...
      r = constrain(r, 0, 255); // Kırmızıyı 0-255 aralığında tut
      g = constrain(g, 0, 255); // Yeşili 0-255 aralığında tut
      b = constrain(b, 0, 255); // Maviyi 0-255 aralığında tut
      halkaAyarla((uint8_t)r, (uint8_t)g, (uint8_t)b); // Halkayı boya
      Serial.println(F("OK RENK AYARLANDI")); // Onay yolla
    } else { // Format yanlışsa...
      Serial.println(F("HATA: RENK:R,G,B kullanin")); // ...doğru örneği hatırlat
    } // sscanf if/else biter
  } else if (strcmp(satir, "SES") == 0) { // "SES" geldiyse...
    tone(PIN_BUZZER, 523, 80); delay(100); // Do5
    tone(PIN_BUZZER, 659, 80); delay(100); // Mi5
    tone(PIN_BUZZER, 784, 120); delay(140); // Sol5
    noTone(PIN_BUZZER); // Sesi kapat
    Serial.println(F("OK SES CALDI")); // Onay yolla
  } else if (strcmp(satir, "DURUM") == 0) { // "DURUM" geldiyse tüm bilgileri geri gönder
    Serial.print(F("DURUM | LED=")); Serial.print(ledDurum); // LED durumu
    Serial.print(F(" ROLE=")); Serial.print(roleDurum); // Röle durumu
    Serial.print(F(" LAMBA=")); Serial.print(lambaPwm); // Lamba parlaklığı
    Serial.print(F(" RGB=")); // RGB etiketi
    Serial.print(sonR); Serial.print(','); // Kırmızı
    Serial.print(sonG); Serial.print(','); // Yeşil
    Serial.println(sonB); // Mavi ve alt satır
  } else if (strcmp(satir, "YARDIM") == 0) { // "YARDIM" geldiyse komut listesini yaz
    Serial.println(F("LED:1/0 ROLE:1/0 LAMBA:0..255 RENK:R,G,B SES DURUM")); // Kısa komut rehberi
  } else if (satir[0] != '\0') { // Boş değil ama tanınmayan komutsa...
    Serial.print(F("BILINMEYEN: ")); // ...hata etiketi
    Serial.println(satir); // ...gelen yazıyı geri göster
  } // komut if/else zinciri biter

  ekraniGuncelle(); // Nokia 5110 ekranı her komuttan sonra güncelle
} // komutIsle() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // HC-06 Bluetooth modülü varsayılan hızı: 9600 baud

  pinMode(PIN_LED, OUTPUT); // Mavi LED çıkış
  pinMode(PIN_ROLE, OUTPUT); // Röle çıkış
  digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH); // Güvenlik: röle kapalı başlasın
  pinMode(PIN_LAMBA, OUTPUT); // Sokak lambası çıkış
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer çıkış

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(40); // Parlaklık 40/255
  halkaAyarla(0, 80, 180); // Bluetooth hazır mavisi yak

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla
  ekraniGuncelle(); // İlk ekranı çiz

  Serial.println(F("Bulut Board Bluetooth Hazir! YARDIM yazin.")); // Telefona/bilgisayara selam ver
} // setup() biter

void loop() { // Sürekli tekrar eder
  while (Serial.available() > 0) { // Telefondan gelen yeni harfler varsa tek tek oku
    char c = (char)Serial.read(); // Sıradaki 1 harfi al
    if (c == '\r') continue; // Satır başı karakterini yok say
    if (c == '\n') { // Enter (satır sonu) geldiyse komut tamamlandı!
      if (tamponTasti) { // Komut çok uzunsa...
        Serial.println(F("HATA: Komut cok uzun!")); // ...uyarı gönder
        tamponTasti = false; // Bayrağı sıfırla
      } else { // Sağlam bir komutsa...
        tampon[tamponIdx] = '\0'; // ...metnin bittiğini işaretle
        komutIsle(tampon); // ...komutu çalıştır!
      } // if/else biter
      tamponIdx = 0; // Yeni komut için kutuyu başa sar
    } else if (tamponIdx < sizeof(tampon) - 1) { // Kutuda hala yer varsa...
      tampon[tamponIdx++] = c; // ...harfi kutuya ekle ve sayacı artır
    } else { // Kutu dolduysa...
      tamponTasti = true; // ...Enter gelene kadar kalan harfleri güvenle çöpe at
    } // harf if/else biter
  } // while döngüsü biter
} // loop() biter
