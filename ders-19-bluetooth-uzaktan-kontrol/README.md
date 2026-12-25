# Ders 19 — Bluetooth Bulutcuk (HC-06) ile Telefonla Kablosuz Kontrol

[⬅️ Ders 18](../ders-18-role-ve-guvenli-anahtarlama/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 20 ➡️](../ders-20-final-akilli-ev-ve-sera-istasyonu/README.md)

## 🎯 Dersin Amacı
**HC-06 Bluetooth (UART 9600 baud)** üzerinden **metin tabanlı komut protokolü** tasarlamayı, sabit tamponla güvenli komut ayrıştırmayı (`String` sınıfından kaçınarak SRAM dostu C karakter dizisi!) ve akıllı telefonla **çift yönlü haberleşme** kurmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Bluetooth Bulutcuk (HC-06)**
- **Röle Bulutcuk**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Nokia 5110 LCD** (dahili, `D8–D12`), **Mavi LED (`D13`)**, **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
> **⚠️ Önce Kodu Yükleyin, Sonra Bluetooth Modülünü Takın!**
> `D0 (RX)` ve `D1 (TX)` pinleri USB–Seri dönüştürücü (`FT231X`) ile ortaktır.

| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Bluetooth Bulutcuk (HC-06)** | Üst sol özel 4'lü yuva | `D0 (RX), D1 (TX), 5V, GND` |
| **Röle Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 📱 Telefonla Bağlanma Adımları
1. Kod yüklendikten sonra **Bluetooth Bulutcuk**'u üst sol yuvaya takın (üzerindeki LED yanıp sönmeye başlar).
2. Android telefonunuzda **Bluetooth Ayarları → `HC-06`** eşleştirin (şifre: **`1234`** veya **`0000`**).
3. *Serial Bluetooth Terminal* uygulamasını açıp bağlanın (HC-06 LED'i sabit yanar).
4. Satır sonu ayarının **`CR+LF` veya `LF`** olduğundan emin olun ve aşağıdaki komutları gönderin:

| Komut | İşlev |
| --- | --- |
| `LED:1` / `LED:0` | Mavi LED'i aç / kapat |
| `ROLE:1` / `ROLE:0` | Röleyi aç / kapat |
| `LAMBA:180` | Sokak lambası parlaklığı (`0–255`) |
| `RENK:255,0,120` | Rengarenk halka RGB rengi |
| `SES` | Kısa melodi çal |
| `DURUM` | Tüm cihaz durumlarını geri gönder |
| `YARDIM` | Komut listesini yazdır |

## 💡 Neden `String` Yerine `char tampon[36]`?
ATmega328P'nin yalnızca **2 KB RAM**'i vardır. Arduino `String` nesneleri sürekli birleştirilip silindiğinde **bellek parçalanması (heap fragmentation)** yaparak uzun çalışan Bluetooth/IoT cihazlarını kilitleyebilir. Sabit boyutlu `char[]` tamponu bu riski sıfıra indirir!

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `Serial Bluetooth Terminal` uygulamasındaki makro tuşlarına `LED:1`, `LED:0`, `ROLE:1`, `ROLE:0` kısayollarını atayın.
2. **Orta:** Yeni bir `DISKO` komutu ekleyerek Rengarenk halkada 1 saniyelik renk geçişi oynatın.
3. **Zor:** **Port B (`A6`)**'ya bir **LM35** ekleyip `SICAKLIK` komutuyla oda sıcaklığını telefondan sorgulayın!

## 🔍 Kodun Adım Adım Açıklaması

- `char tampon[36]` + **`tamponTasti` koruması:** `String` kullanmadığı için SRAM parçalanmaz; aşırı uzun/bozuk paketler sonraki komutu bozmaz.
- `strtol()` ile `LAMBA:` değeri doğrulanır (`LAMBA:abc` reddedilir, `LAMBA:999` → `255` kırpılır!).
- `sscanf()` ile `RENK:R,G,B` ayrıştırılır ve `ekraniGuncelle()` tüm cihaz durumunu Nokia 5110'a yansıtır.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-19-bluetooth-uzaktan-kontrol.ino](ders-19-bluetooth-uzaktan-kontrol.ino)

```cpp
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
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `150` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `9` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `10` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `11` | `#include <Adafruit_NeoPixel.h>` | Rengarenk halka sürücüsü |
| `13` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `15` | `constexpr uint8_t PIN_ROLE   = 4;` | Röle pini (Port A = D4) |
| `16` | `constexpr uint8_t PIN_LAMBA  = 5;` | Sokak lambası pini (Port D = D5, PWM destekli) |
| `17` | `constexpr uint8_t PIN_HALKA  = 6;` | Rengarenk halka pini (Port E = D6) |
| `18` | `constexpr uint8_t PIN_LED    = 13;` | Mavi LED pini (13) |
| `19` | `constexpr uint8_t PIN_BUZZER = 2;` | Buzzer pini (2) |
| `21` | `constexpr bool ROLE_AKTIF_HIGH = true;` | Rölen ters çalışıyorsa false yap! |
| `23` | `Adafruit_NeoPixel halka(4, PIN_HALKA, NEO_GRB + NEO_KHZ800);` | 4 LED'li Rengarenk halkayı tanıt |
| `25` | `char tampon[36];` | Telefondan gelen harfleri biriktiren sabit kutu (String kullanmayız -> RAM güvenli!) |
| `26` | `uint8_t tamponIdx = 0;` | Kutuda şu an kaç harf birikti? |
| `27` | `bool tamponTasti = false;` | Çok uzun/bozuk mesaj gelirse işaretler ve sonraki komutu korur |
| `29` | `bool ledDurum = false;` | Mavi LED açık mı? |
| `30` | `bool roleDurum = false;` | Röle açık mı? |
| `31` | `uint8_t lambaPwm = 0;` | Sokak lambasının parlaklığı (0-255) |
| `32` | `uint8_t sonR = 0, sonG = 0, sonB = 0;` | Rengarenk halkanın son kırmızı, yeşil, mavi değerleri |
| `33` | `char sonKomut[16] = "HAZIR";` | Ekranda gösterilecek son alınan komut |
| `35` | `void ekraniGuncelle() {` | Tüm güncel durumu Nokia 5110 ekrana çizen fonksiyon |
| `36` | `ekran.clearDisplay();` | Ekranı temizle |
| `37` | `ekran.setTextSize(1);` | Küçük yazı |
| `38` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `39` | `ekran.print(F("BLUETOOTH HC06"));` | Başlık |
| `40` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `42` | `ekran.setCursor(0, 12);` | Komut satırı |
| `43` | `ekran.print(F("Son: "));` | Etiket |
| `44` | `ekran.println(sonKomut);` | En son gelen komut |
| `46` | `ekran.setCursor(0, 22);` | LED ve Röle satırı |
| `47` | `ekran.print(F("LED:"));` | LED etiketi |
| `48` | `ekran.print(ledDurum ? F("AC") : F("KP"));` | LED açık/kapalı |
| `49` | `ekran.print(F(" ROL:"));` | Röle etiketi |
| `50` | `ekran.print(roleDurum ? F("AC") : F("KP"));` | Röle açık/kapalı |
| `52` | `ekran.setCursor(0, 32);` | Lamba satırı |
| `53` | `ekran.print(F("Lamba PWM: "));` | Etiket |
| `54` | `ekran.println(lambaPwm);` | Parlaklık sayısı |
| `56` | `ekran.setCursor(0, 41);` | RGB satırı |
| `57` | `ekran.print(F("RGB:"));` | Etiket |
| `58` | `ekran.print(sonR); ekran.print(',');` | Kırmızı değeri |
| `59` | `ekran.print(sonG); ekran.print(',');` | Yeşil değeri |
| `60` | `ekran.print(sonB);` | Mavi değeri |
| `61` | `ekran.display();` | Ekranda göster |
| `62` | `}` | ekraniGuncelle() biter |
| `64` | `void halkaAyarla(uint8_t r, uint8_t g, uint8_t b) {` | Halkayı verilen RGB rengine boyar |
| `65` | `sonR = r; sonG = g; sonB = b;` | Son rengi ekranda göstermek için kaydet |
| `66` | `uint32_t renk = halka.Color(r, g, b);` | RGB sayılarından renk oluştur |
| `67` | `for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);` | 4 LED'e aynı rengi ver |
| `68` | `halka.show();` | Rengi halkaya gönder |
| `69` | `}` | halkaAyarla() biter |
| `71` | `void komutIsle(char* satir) {` | Telefondan gelen komutu okuyup gereğini yapan fonksiyon |
| `72` | `for (char* p = satir; *p; p++) {` | Tüm küçük harfleri büyük harfe çevir (led:1 = LED:1!) |
| `73` | `if (*p >= 'a' && *p <= 'z') *p = (char)(*p - 'a' + 'A');` | Küçük harfi büyüt |
| `74` | `}` | for döngüsü biter |
| `75` | `strncpy(sonKomut, satir, 15);` | Ekrana sığsın diye ilk 15 harfi kopyala |
| `76` | `sonKomut[15] = '\0';` | Metin sonu işaretini garantiye al |
| `78` | `if (strcmp(satir, "LED:1") == 0) {` | "LED:1" geldiyse... |
| `79` | `ledDurum = true;` | Durumu kaydet |
| `80` | `digitalWrite(PIN_LED, HIGH);` | Mavi LED'i aç |
| `81` | `Serial.println(F("OK LED ACIK"));` | Telefona onay yolla |
| `82` | `} else if (strcmp(satir, "LED:0") == 0) {` | "LED:0" geldiyse... |
| `83` | `ledDurum = false;` | Durumu kaydet |
| `84` | `digitalWrite(PIN_LED, LOW);` | Mavi LED'i kapat |
| `85` | `Serial.println(F("OK LED KAPALI"));` | Telefona onay yolla |
| `86` | `} else if (strcmp(satir, "ROLE:1") == 0) {` | "ROLE:1" geldiyse... |
| `87` | `roleDurum = true;` | Durumu kaydet |
| `88` | `digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? HIGH : LOW);` | Röleyi aç |
| `89` | `Serial.println(F("OK ROLE ACIK"));` | Telefona onay yolla |
| `90` | `} else if (strcmp(satir, "ROLE:0") == 0) {` | "ROLE:0" geldiyse... |
| `91` | `roleDurum = false;` | Durumu kaydet |
| `92` | `digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH);` | Röleyi kapat |
| `93` | `Serial.println(F("OK ROLE KAPALI"));` | Telefona onay yolla |
| `94` | `} else if (strncmp(satir, "LAMBA:", 6) == 0) {` | "LAMBA:" ile başlıyorsa... |
| `95` | `char* sonPtr = nullptr;` | Sayının nerede bittiğini görmek için işaretçi |
| `96` | `long val = strtol(satir + 6, &sonPtr, 10);` | Yazıyı tam sayıya çevir (ör. "180" -> 180) |
| `97` | `if (sonPtr == satir + 6 \|\| *sonPtr != '\0') {` | Sayı değilse (ör. "LAMBA:abc")... |
| `98` | `Serial.println(F("HATA: LAMBA:0..255 kullanin"));` | ...nazik hata mesajı gönder! |
| `99` | `} else {` | Geçerli bir sayıysa... |
| `100` | `lambaPwm = (uint8_t)constrain(val, 0L, 255L);` | 0-255 aralığına kırp |
| `101` | `analogWrite(PIN_LAMBA, lambaPwm);` | Lambanın parlaklığını ayarla |
| `102` | `Serial.print(F("OK LAMBA PWM="));` | Onay etiketi |
| `103` | `Serial.println(lambaPwm);` | Ayarlanan değeri telefona yaz |
| `104` | `}` | sayı doğrulama if/else biter |
| `105` | `} else if (strncmp(satir, "RENK:", 5) == 0) {` | "RENK:" ile başlıyorsa... |
| `106` | `int r = 0, g = 0, b = 0;` | Kırmızı, yeşil, mavi kutuları |
| `107` | `if (sscanf(satir + 5, "%d,%d,%d", &r, &g, &b) == 3) {` | Virgülle ayrılmış 3 sayı varsa... |
| `108` | `r = constrain(r, 0, 255);` | Kırmızıyı 0-255 aralığında tut |
| `109` | `g = constrain(g, 0, 255);` | Yeşili 0-255 aralığında tut |
| `110` | `b = constrain(b, 0, 255);` | Maviyi 0-255 aralığında tut |
| `111` | `halkaAyarla((uint8_t)r, (uint8_t)g, (uint8_t)b);` | Halkayı boya |
| `112` | `Serial.println(F("OK RENK AYARLANDI"));` | Onay yolla |
| `113` | `} else {` | Format yanlışsa... |
| `114` | `Serial.println(F("HATA: RENK:R,G,B kullanin"));` | ...doğru örneği hatırlat |
| `115` | `}` | sscanf if/else biter |
| `116` | `} else if (strcmp(satir, "SES") == 0) {` | "SES" geldiyse... |
| `117` | `tone(PIN_BUZZER, 523, 80); delay(100);` | Do5 |
| `118` | `tone(PIN_BUZZER, 659, 80); delay(100);` | Mi5 |
| `119` | `tone(PIN_BUZZER, 784, 120); delay(140);` | Sol5 |
| `120` | `noTone(PIN_BUZZER);` | Sesi kapat |
| `121` | `Serial.println(F("OK SES CALDI"));` | Onay yolla |
| `122` | `} else if (strcmp(satir, "DURUM") == 0) {` | "DURUM" geldiyse tüm bilgileri geri gönder |
| `123` | `Serial.print(F("DURUM \| LED=")); Serial.print(ledDurum);` | LED durumu |
| `124` | `Serial.print(F(" ROLE=")); Serial.print(roleDurum);` | Röle durumu |
| `125` | `Serial.print(F(" LAMBA=")); Serial.print(lambaPwm);` | Lamba parlaklığı |
| `126` | `Serial.print(F(" RGB="));` | RGB etiketi |
| `127` | `Serial.print(sonR); Serial.print(',');` | Kırmızı |
| `128` | `Serial.print(sonG); Serial.print(',');` | Yeşil |
| `129` | `Serial.println(sonB);` | Mavi ve alt satır |
| `130` | `} else if (strcmp(satir, "YARDIM") == 0) {` | "YARDIM" geldiyse komut listesini yaz |
| `131` | `Serial.println(F("LED:1/0 ROLE:1/0 LAMBA:0..255 RENK:R,G,B SES DURUM"));` | Kısa komut rehberi |
| `132` | `} else if (satir[0] != '\0') {` | Boş değil ama tanınmayan komutsa... |
| `133` | `Serial.print(F("BILINMEYEN: "));` | ...hata etiketi |
| `134` | `Serial.println(satir);` | ...gelen yazıyı geri göster |
| `135` | `}` | komut if/else zinciri biter |
| `137` | `ekraniGuncelle();` | Nokia 5110 ekranı her komuttan sonra güncelle |
| `138` | `}` | komutIsle() biter |
| `140` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `141` | `Serial.begin(9600);` | HC-06 Bluetooth modülü varsayılan hızı: 9600 baud |
| `143` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED çıkış |
| `144` | `pinMode(PIN_ROLE, OUTPUT);` | Röle çıkış |
| `145` | `digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH);` | Güvenlik: röle kapalı başlasın |
| `146` | `pinMode(PIN_LAMBA, OUTPUT);` | Sokak lambası çıkış |
| `147` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer çıkış |
| `149` | `halka.begin();` | Rengarenk halkayı başlat |
| `150` | `halka.setBrightness(40);` | Parlaklık 40/255 |
| `151` | `halkaAyarla(0, 80, 180);` | Bluetooth hazır mavisi yak |
| `153` | `ekran.begin();` | Ekranı başlat |
| `154` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `155` | `ekraniGuncelle();` | İlk ekranı çiz |
| `157` | `Serial.println(F("Bulut Board Bluetooth Hazir! YARDIM yazin."));` | Telefona/bilgisayara selam ver |
| `158` | `}` | setup() biter |
| `160` | `void loop() {` | Sürekli tekrar eder |
| `161` | `while (Serial.available() > 0) {` | Telefondan gelen yeni harfler varsa tek tek oku |
| `162` | `char c = (char)Serial.read();` | Sıradaki 1 harfi al |
| `163` | `if (c == '\r') continue;` | Satır başı karakterini yok say |
| `164` | `if (c == '\n') {` | Enter (satır sonu) geldiyse komut tamamlandı! |
| `165` | `if (tamponTasti) {` | Komut çok uzunsa... |
| `166` | `Serial.println(F("HATA: Komut cok uzun!"));` | ...uyarı gönder |
| `167` | `tamponTasti = false;` | Bayrağı sıfırla |
| `168` | `} else {` | Sağlam bir komutsa... |
| `169` | `tampon[tamponIdx] = '\0';` | ...metnin bittiğini işaretle |
| `170` | `komutIsle(tampon);` | ...komutu çalıştır! |
| `171` | `}` | if/else biter |
| `172` | `tamponIdx = 0;` | Yeni komut için kutuyu başa sar |
| `173` | `} else if (tamponIdx < sizeof(tampon) - 1) {` | Kutuda hala yer varsa... |
| `174` | `tampon[tamponIdx++] = c;` | ...harfi kutuya ekle ve sayacı artır |
| `175` | `} else {` | Kutu dolduysa... |
| `176` | `tamponTasti = true;` | ...Enter gelene kadar kalan harfleri güvenle çöpe at |
| `177` | `}` | harf if/else biter |
| `178` | `}` | while döngüsü biter |
| `179` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Bulut Board Bluetooth Hazir! YARDIM yazin.
OK LED ACIK
OK LAMBA PWM=180
DURUM | LED=1 ROLE=0 LAMBA=180 RGB=0,80,180
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- **Kod yüklerken Bluetooth modülünü mutlaka çıkarın!**
- Android uygulamasında satır sonu (`CR+LF` veya `LF`) aktif değilse komutlar işlenmez.

---

[⬅️ Ders 18](../ders-18-role-ve-guvenli-anahtarlama/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 20 ➡️](../ders-20-final-akilli-ev-ve-sera-istasyonu/README.md)
