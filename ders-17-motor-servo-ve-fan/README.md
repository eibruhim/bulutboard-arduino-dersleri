# Ders 17 — Motor Bulutcuk: SG90 Mini Servo ve 5V Mini Fan Kontrolü

[⬅️ Ders 16](../ders-16-mesafe-park-sensoru/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 18 ➡️](../ders-18-role-ve-guvenli-anahtarlama/README.md)

## 🎯 Dersin Amacı
**Motor Bulutcuk** üzerindeki **SG90 Mini Servo Motor** (`Servo.h`, `Timer1`) ve **5V Mini Fan** (PWM hız kontrolü) çıkışlarını tek projede öğrenmek ve sensör verisiyle otomatik aktüatör kontrolü yapmak.

## 🧩 Kullanılan Modüller
- **Motor Bulutcuk**
- **SG90 Mini Servo Motor** (3-pin çıkış)
- **5V Mini Fan** (2-pin beyaz JST çıkış)
- **Potansiyometre Bulutcuk (`POT`)**
- **Sıcaklık Bulutcuk (`LM35`)**
- **Nokia 5110 LCD** (dahili, `D8–D12`) ve **Sarı Buton (`A3`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Motor Bulutcuk** (SG90 Servo / 5V Fan) | **Port E (Mor)** | `D6~` (PWM / Servo) |
| **POT Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sıcaklık Bulutcuk (LM35)** | **Port D (Sarı)** | `A7` |

**SG90 Kablo Sırası (Motor Bulutcuk PCB baskısı):**
- **Kahverengi** → `GND`
- **Kırmızı** → `5V`
- **Sarı / Turuncu** → `SİNYAL`

## 💡 Önemli Teknik Notlar
1. **Neden `detach()` çağırıyoruz?** `Servo.h` bir pine bağlandığında (`attach`) o pin üzerinde `Timer1` kesmesiyle 50 Hz darbe üretir. Fan moduna geçince **`detach()`** ile `D6` pinini serbest bırakıp `analogWrite()` PWM'e döneriz!
2. **Kalkış Torku (Fan PWM 110):** DC fanlar düşük PWM'de (`< 90`) dönmeyip sadece vızıldar. Bu yüzden fan çalışırken minimum `110/255` uyguladık.
3. **Güç Uyarısı:** Fan ve servo yüksek ani akım çekebilir; hareket sırasında kart resetlenirse **harici 9 V adaptör/pil beslemesi** bağlayın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `FAN_BASLANGIC_C` eşiğini odanızın sıcaklığına göre ayarlayın (elinizi LM35'e tutunca fan çalışsın!).
2. **Orta:** Yeşil (`A0`) ve Mavi (`A1`) butonlarla servoyu anında `0°` (KAPALI) ve `90°` (AÇIK) konumuna getiren **bariyer tuşları** ekleyin.
3. **Zor:** Ders 16'daki `Mesafe Bulutcuk` ile birleştirip araç yaklaşınca açılan, 3 saniye sonra kapanan **otomatik garaj kapısı** yapın!

## 🔍 Kodun Adım Adım Açıklaması

- `moduUygula(yeniFanModu)`: Fan moduna geçerken `bariyerServo.detach()` ile `Timer1`'i serbest bırakır, servo moduna geçerken `analogWrite(PIN_MOTOR, 0)` ile PWM'i kapatır.
- **Histerezisli fan kontrolü:** `>= 27.0 °C`'de kalkış torku için minimum `PWM 110` ile açılır, `<= 25.0 °C`'de durur (titreme yok!).

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-17-motor-servo-ve-fan.ino](ders-17-motor-servo-ve-fan.ino)

```cpp
/**
 * Ders 17 — Motor Bulutcuk: SG90 Mini Servo Motor ve 5V Mini Fan Kontrolü
 *
 * Sarı butonla (A3) iki mod arasında geçiş yapılır:
 *  - SERVO MODU: Potansiyometre ile 0°-180° açı kontrolü (bariyer gibi!)
 *  - FAN MODU  : LM35 sıcaklık 27°C'yi geçince fan kendiliğinden döner!
 */

#include <Adafruit_GFX.h> // Grafik çizim kütüphanesi
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Servo.h> // SG90 servo motoru açıyla döndüren kütüphane

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11
Servo bariyerServo; // SG90 servo motor nesnesi

constexpr uint8_t PIN_MOTOR   = 6; // Motor Bulutcuk pini (Port E = D6)
constexpr uint8_t PIN_POT     = A6; // Potansiyometre pini (Port B = A6)
constexpr uint8_t PIN_LM35    = A7; // LM35 sıcaklık sensörü pini (Port D = A7)
constexpr uint8_t PIN_MOD_BTN = A3; // Sarı buton: Servo <-> Fan geçişi

constexpr float FAN_DURMA_C     = 25.0f; // Fan 25°C altına inince durur (titremeyi önleyen alt çizgi!)
constexpr float FAN_BASLANGIC_C = 27.0f; // Fan 27°C üstüne çıkınca çalışır
constexpr float FAN_TAM_HIZ_C   = 35.0f; // 35°C ve üstünde tam hız döner

bool fanModu = false; // Başlangıçta SERVO modu açık olsun
bool fanCalisiyor = false; // Fan şu an çalışıyor mu? (histerezis hafızası)
unsigned long sonBtnMs = 0; // Buton ark önleme zamanlayıcısı

float sicaklikOkuC() { // 16 ölçümün ortalamasıyla °C sıcaklık okuyan fonksiyon
  long toplam = 0; // Toplam kutusu
  (void)analogRead(PIN_LM35); // İlk okumayı at (kanal oturması için)
  for (int i = 0; i < 16; i++) { // 16 kere ölçüm al
    toplam += analogRead(PIN_LM35); // Toplama ekle
    delay(2); // 2 ms bekle
  } // for döngüsü biter
  return ((toplam / 16.0f) * 5000.0f / 1024.0f) / 10.0f; // Ortalama ADC'yi °C'ye çevir ve döndür
} // sicaklikOkuC() biter

void moduUygula(bool yeniFanModu) { // Servo ile Fan modu arasında güvenli geçiş yapan fonksiyon
  fanModu = yeniFanModu; // Yeni modu kaydet
  if (fanModu) { // Fan moduna geçiliyorsa...
    if (bariyerServo.attached()) { // Servo hala D6'ya bağlıysa...
      bariyerServo.detach(); // ...servoyu pinden ayır (PWM çalışabilsin!)
    } // if bloğu biter
    pinMode(PIN_MOTOR, OUTPUT); // D6'yı normal çıkış yap
    analogWrite(PIN_MOTOR, 0); // Fanı kapalı başlat
    Serial.println(F(">> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)")); // Bilgi yaz
  } else { // Servo moduna geçiliyorsa...
    analogWrite(PIN_MOTOR, 0); // Önce PWM çıkışını kapat
    bariyerServo.attach(PIN_MOTOR); // Servoyu D6'ya bağla
    bariyerServo.write(90); // Servoyu güvenli orta açıya (90°) al
    Serial.println(F(">> MOD: SG90 SERVO (POT -> Aci)")); // Bilgi yaz
  } // if/else biter
} // moduUygula() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_MOD_BTN, INPUT_PULLUP); // Sarı butonu giriş yap

  ekran.begin(); // Ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  moduUygula(false); // SERVO moduyla başla
  Serial.println(F("Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!")); // Açılış mesajı
  Serial.println(F("SARI buton (A3) ile SERVO <-> FAN gecisi yapin.")); // Talimat yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  if (digitalRead(PIN_MOD_BTN) == LOW && (millis() - sonBtnMs >= 300)) { // Sarı butona basıldıysa...
    sonBtnMs = millis(); // Zamanı kaydet
    moduUygula(!fanModu); // Diğer moda geç!
  } // mod buton if bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı
  ekran.setCursor(0, 0); // Sol üst köşe

  if (!fanModu) { // --- SERVO MODU ---
    int pot = analogRead(PIN_POT); // Potansiyometreyi oku (0-1023)
    int aci = map(pot, 0, 1023, 0, 180); // 0-1023'ü 0°-180° açıya çevir
    bariyerServo.write(aci); // Servoyu bu açıya döndür!

    ekran.print(F("SERVO MODU")); // Başlık
    ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
    ekran.setTextSize(2); // Büyük yazı
    ekran.setCursor(16, 14); // Orta konum
    ekran.print(aci); // Açıyı büyük yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.print(F(" der")); // Derece kısaltması

    int barW = map(aci, 0, 180, 0, 80); // Açıyı çubuk genişliğine çevir
    ekran.drawRect(0, 32, 84, 6, BLACK); // Boş çubuk çerçevesi
    ekran.fillRect(2, 34, barW, 2, BLACK); // Açı kadar doldur
    ekran.setCursor(0, 40); // Alt satır
    ekran.print(F("SARI: FAN MOD")); // Mod değiştirme ipucu

    Serial.print(F("POT=")); Serial.print(pot); // Bilgisayara POT yaz
    Serial.print(F(" | Aci=")); Serial.println(aci); // Açıyı yazıp alt satıra geç
  } else { // --- FAN MODU ---
    float c = sicaklikOkuC(); // LM35'ten sıcaklığı oku
    int fanPwm = 0; // Başta fan kapalı olsun

    if (!fanCalisiyor && c >= FAN_BASLANGIC_C) { // Kapalıyken 27°C'yi geçtiyse...
      fanCalisiyor = true; // ...fanı AÇ!
    } else if (fanCalisiyor && c <= FAN_DURMA_C) { // Açıkken 25°C altına indiyse...
      fanCalisiyor = false; // ...fanı KAPAT!
    } // histerezis bloğu biter

    if (fanCalisiyor) { // Fan çalışmalıysa...
      fanPwm = constrain( // ...hızı sıcaklığa göre 110 (kalkış torku) - 255 arasında ayarla
        map((int)(c * 10), (int)(FAN_DURMA_C * 10), (int)(FAN_TAM_HIZ_C * 10), 110, 255), // 25°C..35°C -> 110..255
        110, 255 // Alt ve üst güvenlik sınırı
      ); // constrain çağrısı biter
    } // fan hız if bloğu biter
    analogWrite(PIN_MOTOR, fanPwm); // Hesaplanan hızı fana gönder
    int hizYuzde = (fanPwm == 0) ? 0 : map(fanPwm, 0, 255, 0, 100); // Hızı %0-100 olarak hesapla

    ekran.print(F("AKILLI FAN")); // Başlık
    ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi
    ekran.setTextSize(2); // Büyük yazı
    ekran.setCursor(6, 13); // Orta konum
    ekran.print(c, 1); // Sıcaklığı 1 basamaklı yaz
    ekran.setTextSize(1); // Küçük yazı
    ekran.print(F("C")); // Derece simgesi

    ekran.setCursor(0, 31); // Fan hız satırı
    ekran.print(F("Fan: %")); // Etiket
    ekran.print(hizYuzde); // Yüzde hız
    ekran.print(fanPwm > 0 ? F(" ACIK") : F(" DURDU")); // Açık/durdu bilgisi

    ekran.setCursor(0, 40); // Alt satır
    ekran.print(F("SARI: SERVO")); // Mod değiştirme ipucu

    Serial.print(F("Sicaklik=")); Serial.print(c, 1); // Bilgisayara sıcaklık yaz
    Serial.print(F("C | Fan PWM=")); Serial.println(fanPwm); // Fan hızını yazıp alt satıra geç
  } // mod if/else biter

  ekran.display(); // Çizimleri ekrana gönder
  delay(80); // 80 ms bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `110` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `9` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `10` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `11` | `#include <Servo.h>` | SG90 servo motoru açıyla döndüren kütüphane |
| `13` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `Servo bariyerServo;` | SG90 servo motor nesnesi |
| `16` | `constexpr uint8_t PIN_MOTOR   = 6;` | Motor Bulutcuk pini (Port E = D6) |
| `17` | `constexpr uint8_t PIN_POT     = A6;` | Potansiyometre pini (Port B = A6) |
| `18` | `constexpr uint8_t PIN_LM35    = A7;` | LM35 sıcaklık sensörü pini (Port D = A7) |
| `19` | `constexpr uint8_t PIN_MOD_BTN = A3;` | Sarı buton: Servo <-> Fan geçişi |
| `21` | `constexpr float FAN_DURMA_C     = 25.0f;` | Fan 25°C altına inince durur (titremeyi önleyen alt çizgi!) |
| `22` | `constexpr float FAN_BASLANGIC_C = 27.0f;` | Fan 27°C üstüne çıkınca çalışır |
| `23` | `constexpr float FAN_TAM_HIZ_C   = 35.0f;` | 35°C ve üstünde tam hız döner |
| `25` | `bool fanModu = false;` | Başlangıçta SERVO modu açık olsun |
| `26` | `bool fanCalisiyor = false;` | Fan şu an çalışıyor mu? (histerezis hafızası) |
| `27` | `unsigned long sonBtnMs = 0;` | Buton ark önleme zamanlayıcısı |
| `29` | `float sicaklikOkuC() {` | 16 ölçümün ortalamasıyla °C sıcaklık okuyan fonksiyon |
| `30` | `long toplam = 0;` | Toplam kutusu |
| `31` | `(void)analogRead(PIN_LM35);` | İlk okumayı at (kanal oturması için) |
| `32` | `for (int i = 0; i < 16; i++) {` | 16 kere ölçüm al |
| `33` | `toplam += analogRead(PIN_LM35);` | Toplama ekle |
| `34` | `delay(2);` | 2 ms bekle |
| `35` | `}` | for döngüsü biter |
| `36` | `return ((toplam / 16.0f) * 5000.0f / 1024.0f) / 10.0f;` | Ortalama ADC'yi °C'ye çevir ve döndür |
| `37` | `}` | sicaklikOkuC() biter |
| `39` | `void moduUygula(bool yeniFanModu) {` | Servo ile Fan modu arasında güvenli geçiş yapan fonksiyon |
| `40` | `fanModu = yeniFanModu;` | Yeni modu kaydet |
| `41` | `if (fanModu) {` | Fan moduna geçiliyorsa... |
| `42` | `if (bariyerServo.attached()) {` | Servo hala D6'ya bağlıysa... |
| `43` | `bariyerServo.detach();` | ...servoyu pinden ayır (PWM çalışabilsin!) |
| `44` | `}` | if bloğu biter |
| `45` | `pinMode(PIN_MOTOR, OUTPUT);` | D6'yı normal çıkış yap |
| `46` | `analogWrite(PIN_MOTOR, 0);` | Fanı kapalı başlat |
| `47` | `Serial.println(F(">> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)"));` | Bilgi yaz |
| `48` | `} else {` | Servo moduna geçiliyorsa... |
| `49` | `analogWrite(PIN_MOTOR, 0);` | Önce PWM çıkışını kapat |
| `50` | `bariyerServo.attach(PIN_MOTOR);` | Servoyu D6'ya bağla |
| `51` | `bariyerServo.write(90);` | Servoyu güvenli orta açıya (90°) al |
| `52` | `Serial.println(F(">> MOD: SG90 SERVO (POT -> Aci)"));` | Bilgi yaz |
| `53` | `}` | if/else biter |
| `54` | `}` | moduUygula() biter |
| `56` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `57` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `58` | `pinMode(PIN_MOD_BTN, INPUT_PULLUP);` | Sarı butonu giriş yap |
| `60` | `ekran.begin();` | Ekranı başlat |
| `61` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `63` | `moduUygula(false);` | SERVO moduyla başla |
| `64` | `Serial.println(F("Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!"));` | Açılış mesajı |
| `65` | `Serial.println(F("SARI buton (A3) ile SERVO <-> FAN gecisi yapin."));` | Talimat yaz |
| `66` | `}` | setup() biter |
| `68` | `void loop() {` | Sürekli tekrar eder |
| `69` | `if (digitalRead(PIN_MOD_BTN) == LOW && (millis() - sonBtnMs >= 300)) {` | Sarı butona basıldıysa... |
| `70` | `sonBtnMs = millis();` | Zamanı kaydet |
| `71` | `moduUygula(!fanModu);` | Diğer moda geç! |
| `72` | `}` | mod buton if bloğu biter |
| `74` | `ekran.clearDisplay();` | Ekranı temizle |
| `75` | `ekran.setTextSize(1);` | Küçük yazı |
| `76` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `78` | `if (!fanModu) {` | --- SERVO MODU --- |
| `79` | `int pot = analogRead(PIN_POT);` | Potansiyometreyi oku (0-1023) |
| `80` | `int aci = map(pot, 0, 1023, 0, 180);` | 0-1023'ü 0°-180° açıya çevir |
| `81` | `bariyerServo.write(aci);` | Servoyu bu açıya döndür! |
| `83` | `ekran.print(F("SERVO MODU"));` | Başlık |
| `84` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `85` | `ekran.setTextSize(2);` | Büyük yazı |
| `86` | `ekran.setCursor(16, 14);` | Orta konum |
| `87` | `ekran.print(aci);` | Açıyı büyük yaz |
| `88` | `ekran.setTextSize(1);` | Küçük yazı |
| `89` | `ekran.print(F(" der"));` | Derece kısaltması |
| `91` | `int barW = map(aci, 0, 180, 0, 80);` | Açıyı çubuk genişliğine çevir |
| `92` | `ekran.drawRect(0, 32, 84, 6, BLACK);` | Boş çubuk çerçevesi |
| `93` | `ekran.fillRect(2, 34, barW, 2, BLACK);` | Açı kadar doldur |
| `94` | `ekran.setCursor(0, 40);` | Alt satır |
| `95` | `ekran.print(F("SARI: FAN MOD"));` | Mod değiştirme ipucu |
| `97` | `Serial.print(F("POT=")); Serial.print(pot);` | Bilgisayara POT yaz |
| `98` | `Serial.print(F(" \| Aci=")); Serial.println(aci);` | Açıyı yazıp alt satıra geç |
| `99` | `} else {` | --- FAN MODU --- |
| `100` | `float c = sicaklikOkuC();` | LM35'ten sıcaklığı oku |
| `101` | `int fanPwm = 0;` | Başta fan kapalı olsun |
| `103` | `if (!fanCalisiyor && c >= FAN_BASLANGIC_C) {` | Kapalıyken 27°C'yi geçtiyse... |
| `104` | `fanCalisiyor = true;` | ...fanı AÇ! |
| `105` | `} else if (fanCalisiyor && c <= FAN_DURMA_C) {` | Açıkken 25°C altına indiyse... |
| `106` | `fanCalisiyor = false;` | ...fanı KAPAT! |
| `107` | `}` | histerezis bloğu biter |
| `109` | `if (fanCalisiyor) {` | Fan çalışmalıysa... |
| `110` | `fanPwm = constrain(` | ...hızı sıcaklığa göre 110 (kalkış torku) - 255 arasında ayarla |
| `111` | `map((int)(c * 10), (int)(FAN_DURMA_C * 10), (int)(FAN_TAM_HIZ_C * 10), 110, 255),` | 25°C..35°C -> 110..255 |
| `112` | `110, 255` | Alt ve üst güvenlik sınırı |
| `113` | `);` | constrain çağrısı biter |
| `114` | `}` | fan hız if bloğu biter |
| `115` | `analogWrite(PIN_MOTOR, fanPwm);` | Hesaplanan hızı fana gönder |
| `116` | `int hizYuzde = (fanPwm == 0) ? 0 : map(fanPwm, 0, 255, 0, 100);` | Hızı %0-100 olarak hesapla |
| `118` | `ekran.print(F("AKILLI FAN"));` | Başlık |
| `119` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `120` | `ekran.setTextSize(2);` | Büyük yazı |
| `121` | `ekran.setCursor(6, 13);` | Orta konum |
| `122` | `ekran.print(c, 1);` | Sıcaklığı 1 basamaklı yaz |
| `123` | `ekran.setTextSize(1);` | Küçük yazı |
| `124` | `ekran.print(F("C"));` | Derece simgesi |
| `126` | `ekran.setCursor(0, 31);` | Fan hız satırı |
| `127` | `ekran.print(F("Fan: %"));` | Etiket |
| `128` | `ekran.print(hizYuzde);` | Yüzde hız |
| `129` | `ekran.print(fanPwm > 0 ? F(" ACIK") : F(" DURDU"));` | Açık/durdu bilgisi |
| `131` | `ekran.setCursor(0, 40);` | Alt satır |
| `132` | `ekran.print(F("SARI: SERVO"));` | Mod değiştirme ipucu |
| `134` | `Serial.print(F("Sicaklik=")); Serial.print(c, 1);` | Bilgisayara sıcaklık yaz |
| `135` | `Serial.print(F("C \| Fan PWM=")); Serial.println(fanPwm);` | Fan hızını yazıp alt satıra geç |
| `136` | `}` | mod if/else biter |
| `138` | `ekran.display();` | Çizimleri ekrana gönder |
| `139` | `delay(80);` | 80 ms bekle |
| `140` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 17: Motor Bulutcuk (Servo & 5V Fan) hazir!
SARI buton (A3) ile SERVO <-> FAN gecisi yapin.
>> MOD: SG90 SERVO (POT -> Aci)
POT=512 | Aci=90
>> MOD: AKILLI SOGUTMA FANI (LM35 -> Fan)
Sicaklik=28.4C | Fan PWM=171
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- SG90 kablosunu ters takmayın (**Kahverengi = GND**, **Kırmızı = 5V**, **Sarı = SİNYAL**).
- Servo hareket ederken kart resetlenirse harici **9 V adaptör / pil** kullanın.

---

[⬅️ Ders 16](../ders-16-mesafe-park-sensoru/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 18 ➡️](../ders-18-role-ve-guvenli-anahtarlama/README.md)
