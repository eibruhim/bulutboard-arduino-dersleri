# Ders 00 — İlk Bağlantı, Pin Doğrulama ve Donanım Testi

[🏠 Ana Sayfa](../README.md) | [Ders 01 ➡️](../ders-01-merhaba-led/README.md)

## 🎯 Dersin Amacı
İlk derse başlamadan önce Bulut Board'unuzun bilgisayarla doğru haberleştiğini, gerekli kütüphanelerin çalıştığını ve tüm dahili bileşenlerin sağlam olduğunu **tek bir test programıyla** doğrulamak.

## 🧩 Kullanılan Malzemeler
- Bulut Board ana kart (Bluetooth modülü **çıkarılmış** durumda!)
- USB kablo
- (İsteğe bağlı) Jumper kablo (Port A/E ikinci pin doğrulaması için)

## 🔌 Bağlantı ve Ayarlar
1. Bulut Board üzerindeki güç anahtarını **`AÇIK`** konumuna getirin.
2. **Bluetooth Bulutcuk takılıysa çıkarın** (`D0/D1` USB ile ortaktır).
3. Arduino IDE'de: **Araçlar → Kart → `Arduino Uno`** ve doğru **Port**u seçin.
4. `00-donanim-testi.ino` dosyasını açıp **Yükle** düğmesine basın.
5. **Araçlar → Seri Monitör**'ü açın ve hızı **`9600 baud`** yapın.

## 💡 Doğrulama Kontrol Listesi
- [ ] Açılışta buzzer'dan 3 notalı kısa melodi (`Do - Mi - Sol`) duyuldu mu?
- [ ] Robot gözleri (2× RGB LED) sırasıyla kırmızı/yeşil, ardından mavi/sarı yandı mı?
- [ ] Nokia 5110 ekranda `BULUT BOARD / Donanim Testi` yazısı göründü mü?
- [ ] `A0 (Yeşil)`, `A1 (Mavi)`, `A2 (Kırmızı)`, `A3 (Sarı)` butonlarına bastığınızda Seri Monitör'deki `BTN[A0-A3]` satırında ilgili bit `1 → 0` olarak değişti mi?
- [ ] Karanlık ortamda ekranın sol altındaki **`EKRAN IŞIĞI`** anahtarı arka ışığı açıyor mu?

### Port A ve Port E İkinci Pinini (D7) 30 Saniyede Doğrulama
Bir jumper kablonun bir ucunu `GND` pinine, diğer ucunu sırasıyla **Port A** ve **Port E** üzerindeki 4. dişi pine dokundurun. Seri Monitör'deki `D[3,4,5,6,7]` sütununda hangi basamağın `1 → 0` değiştiğini gözlemleyin ve gerekirse `ortak/bulutboard_pinler.h` dosyasını kendi kart revizyonunuza göre güncelleyin.

## ⚠️ Sık Yapılan Hatalar
- **Yükleme hatası (`stk500_recv`):** Bluetooth modülü takılı kalmış olabilir veya yanlış COM portu seçilidir.
- **Ekran boş:** Koddaki `ekran.setContrast(55);` değerini `45` veya `62` yapıp tekrar yükleyin.
- **Butonlar hep `0` okunuyor:** Bazı kart revizyonlarında harici pull-down direnci bulunabilir; bu durumda `INPUT_PULLUP` yerine `INPUT` kullanın ve basıldığında `HIGH (1)` okunduğunu doğrulayın.

## 🔍 Kodun Adım Adım Açıklaması

- `ekran.begin()` + `ekran.setContrast(55)`: Nokia 5110'u `(8, 9, 10, 12, 11)` sırasıyla başlatır.
- `tone(PIN_BUZZER, ...)`: Açılışta `Do5 - Mi5 - Sol5` kısa test melodisi çalar.
- `gozler.setBrightness(35)`: USB akımını zorlamadan robot gözlerini farklı renklerde yakar.
- `loop()`: Her `400 ms`'de bir `A0–A3` butonlarını, `A4–A7` analog değerlerini ve `D3–D7` dijital hatlarını hem LCD'ye hem Seri Monitör'e yazar.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [00-donanim-testi.ino](00-donanim-testi.ino)

```cpp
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
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `131` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Nokia 5110 ekrana yazı ve şekil çizmek için yardımcı kütüphane |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekranı çalıştıran sürücü kütüphane |
| `10` | `#include <Adafruit_NeoPixel.h>` | Renkli WS2812B (RGB) LED'leri yöneten kütüphane |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekranı tanıt: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_RGB_GOZ = 13;` | Robotun iki renkli gözünün bağlı olduğu pin numarası (13) |
| `15` | `constexpr uint8_t RGB_GOZ_ADET = 2;` | Robotun kaç tane renkli gözü var? 2 tane! |
| `16` | `Adafruit_NeoPixel gozler(RGB_GOZ_ADET, PIN_RGB_GOZ, NEO_GRB + NEO_KHZ800);` | 2 gözü NeoPixel şeridi olarak tanıt |
| `18` | `constexpr uint8_t PIN_BUZZER  = 2;` | Ses çıkaran buzzer'ın pin numarası (2) |
| `19` | `constexpr uint8_t PIN_BTN_YSL = A0;` | Yeşil butonun bağlı olduğu pin (A0) |
| `20` | `constexpr uint8_t PIN_BTN_MVI = A1;` | Mavi butonun bağlı olduğu pin (A1) |
| `21` | `constexpr uint8_t PIN_BTN_KRM = A2;` | Kırmızı butonun bağlı olduğu pin (A2) |
| `22` | `constexpr uint8_t PIN_BTN_SRI = A3;` | Sarı butonun bağlı olduğu pin (A3) |
| `24` | `constexpr uint8_t PIN_PORT_A1 = 4;` | Port A'nın (yeşil yuva) dijital test pini (4) |
| `25` | `constexpr uint8_t PIN_PORT_B1 = 3;` | Port B'nin (mavi yuva) dijital test pini (3) |
| `26` | `constexpr uint8_t PIN_PORT_D1 = 5;` | Port D'nin (sarı yuva) dijital test pini (5) |
| `27` | `constexpr uint8_t PIN_PORT_E1 = 6;` | Port E'nin (mor yuva) dijital test pini (6) |
| `28` | `constexpr uint8_t PIN_ADAY_D7 = 7;` | A ve E portlarında ikinci pin olabilen 7. pin (test için) |
| `30` | `unsigned long sonGuncelleme = 0;` | En son ne zaman ekrana yazdığımızı hatırlayan zaman kutusu |
| `31` | `constexpr unsigned long ARALIK_MS = 400;` | Her 400 milisaniyede bir (saniyede ~2.5 kez) yenile |
| `33` | `void setup() {` | Kart açıldığında yalnızca 1 kere çalışan hazırlık bölümü başlar |
| `34` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında konuşmayı (Seri Monitör) başlat |
| `35` | `delay(200);` | Bağlantının oturması için 200 milisaniye (0.2 sn) bekle |
| `37` | `Serial.println(F("========================================="));` | Seri Monitör'e süs çizgisi yaz |
| `38` | `Serial.println(F("  BULUT BOARD DONANIM TESTI BASLADI"));` | Testin başladığını haber ver |
| `39` | `Serial.println(F("========================================="));` | Altına bir süs çizgisi daha yaz |
| `40` | `Serial.println(F("Butonlara basin; degerlerin 1->0 veya 0->1"));` | Kullanıcıya ne yapacağını söyle |
| `41` | `Serial.println(F("degisip degismedigini kontrol edin."));` | Açıklama cümlesinin ikinci satırı |
| `43` | `pinMode(PIN_BTN_YSL, INPUT_PULLUP);` | Yeşil butonu iç yay dirençli giriş yap (boşta 1, basılı 0) |
| `44` | `pinMode(PIN_BTN_MVI, INPUT_PULLUP);` | Mavi butonu iç yay dirençli giriş yap |
| `45` | `pinMode(PIN_BTN_KRM, INPUT_PULLUP);` | Kırmızı butonu iç yay dirençli giriş yap |
| `46` | `pinMode(PIN_BTN_SRI, INPUT_PULLUP);` | Sarı butonu iç yay dirençli giriş yap |
| `48` | `pinMode(PIN_PORT_A1, INPUT_PULLUP);` | Port A (D4) pinini test etmek için giriş yap |
| `49` | `pinMode(PIN_PORT_B1, INPUT_PULLUP);` | Port B (D3) pinini test etmek için giriş yap |
| `50` | `pinMode(PIN_PORT_D1, INPUT_PULLUP);` | Port D (D5) pinini test etmek için giriş yap |
| `51` | `pinMode(PIN_PORT_E1, INPUT_PULLUP);` | Port E (D6) pinini test etmek için giriş yap |
| `52` | `pinMode(PIN_ADAY_D7, INPUT_PULLUP);` | D7 pinini test etmek için giriş yap |
| `54` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer pinini ses verebilmesi için çıkış yap |
| `55` | `tone(PIN_BUZZER, 523, 100);` | İnce Do notası (523 Hz) ile 100 ms bip çal |
| `56` | `delay(120);` | Bir sonraki notadan önce 120 ms bekle |
| `57` | `tone(PIN_BUZZER, 659, 100);` | Mi notası (659 Hz) ile 100 ms bip çal |
| `58` | `delay(120);` | Bir sonraki notadan önce 120 ms bekle |
| `59` | `tone(PIN_BUZZER, 784, 160);` | Sol notası (784 Hz) ile 160 ms bip çal |
| `60` | `delay(180);` | Nota bitene kadar 180 ms bekle |
| `61` | `noTone(PIN_BUZZER);` | Buzzer'ı tamamen sustur |
| `63` | `ekran.begin();` | Nokia 5110 ekranı uyandır ve başlat |
| `64` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla (soluksa artır, siyahsa azalt) |
| `65` | `ekran.clearDisplay();` | Ekrandaki eski her şeyi sil (temiz sayfa) |
| `66` | `ekran.setTextColor(BLACK);` | Yazı rengini siyah yap |
| `67` | `ekran.setTextSize(1);` | Yazı boyutunu küçük (normal) boyuta getir |
| `68` | `ekran.setCursor(4, 4);` | İmleci soldan 4, üstten 4 piksele götür |
| `69` | `ekran.println(F("BULUT BOARD"));` | Ekrana "BULUT BOARD" yaz |
| `70` | `ekran.setCursor(4, 16);` | İmleci bir alt satıra (soldan 4, üstten 16) al |
| `71` | `ekran.println(F("Donanim Testi"));` | Ekrana "Donanim Testi" yaz |
| `72` | `ekran.drawFastHLine(0, 28, 84, BLACK);` | 28. satıra baştan sona ince siyah çizgi çiz |
| `73` | `ekran.setCursor(4, 34);` | İmleci çizginin altına (soldan 4, üstten 34) al |
| `74` | `ekran.println(F("Hazir! (9600)"));` | Ekrana "Hazir! (9600)" yaz |
| `75` | `ekran.display();` | Hazırlanan tüm çizimleri ekrana gerçekten yansıt |
| `77` | `gozler.begin();` | Robot gözlerini başlat |
| `78` | `gozler.setBrightness(35);` | Gözleri yakmasın ve USB yorulmasın diye parlaklığı 35/255 yap |
| `79` | `gozler.setPixelColor(0, gozler.Color(255, 0, 0));` | Sol gözü kırmızı yap |
| `80` | `gozler.setPixelColor(1, gozler.Color(0, 255, 0));` | Sağ gözü yeşil yap |
| `81` | `gozler.show();` | Seçilen renkleri gözlere gönder |
| `82` | `delay(500);` | Yarım saniye (500 ms) bu renkleri izle |
| `84` | `gozler.setPixelColor(0, gozler.Color(0, 0, 255));` | Sol gözü mavi yap |
| `85` | `gozler.setPixelColor(1, gozler.Color(255, 180, 0));` | Sağ gözü sarı yap |
| `86` | `gozler.show();` | Yeni renkleri gözlere gönder |
| `87` | `delay(500);` | Yarım saniye daha izle |
| `89` | `gozler.clear();` | İki gözü de söndürmek için belleği temizle |
| `90` | `gozler.show();` | Söndürme emrini gözlere gönder |
| `91` | `}` | setup() hazırlık bölümü burada biter |
| `93` | `void loop() {` | Kart açık olduğu sürece durmadan tekrarlanan ana bölüm başlar |
| `94` | `if (millis() - sonGuncelleme < ARALIK_MS) {` | Henüz 400 ms geçmediyse... |
| `95` | `return;` | ...şimdilik bir şey yapma, hemen başa dön! |
| `96` | `}` | if bloğu biter |
| `97` | `sonGuncelleme = millis();` | Geçti! Şimdi son güncelleme saatini şu an olarak kaydet |
| `99` | `int bYsl = digitalRead(PIN_BTN_YSL);` | Yeşil butonu oku (0=basılı, 1=bırakılmış) |
| `100` | `int bMvi = digitalRead(PIN_BTN_MVI);` | Mavi butonu oku |
| `101` | `int bKrm = digitalRead(PIN_BTN_KRM);` | Kırmızı butonu oku |
| `102` | `int bSri = digitalRead(PIN_BTN_SRI);` | Sarı butonu oku |
| `104` | `int valA4 = analogRead(A4);` | A4 pininin analog değerini (0-1023) ölç |
| `105` | `int valA5 = analogRead(A5);` | A5 pininin analog değerini (0-1023) ölç |
| `106` | `int valA6 = analogRead(A6);` | A6 pininin analog değerini (0-1023) ölç |
| `107` | `int valA7 = analogRead(A7);` | A7 pininin analog değerini (0-1023) ölç |
| `109` | `int d3 = digitalRead(PIN_PORT_B1);` | Port B (D3) dijital durumunu oku |
| `110` | `int d4 = digitalRead(PIN_PORT_A1);` | Port A (D4) dijital durumunu oku |
| `111` | `int d5 = digitalRead(PIN_PORT_D1);` | Port D (D5) dijital durumunu oku |
| `112` | `int d6 = digitalRead(PIN_PORT_E1);` | Port E (D6) dijital durumunu oku |
| `113` | `int d7 = digitalRead(PIN_ADAY_D7);` | D7 dijital durumunu oku |
| `115` | `Serial.print(F("BTN[A0-A3]: "));` | Seri Monitör'e buton başlığını yaz |
| `116` | `Serial.print(bYsl); Serial.print(' ');` | Yeşil buton değerini ve bir boşluk yaz |
| `117` | `Serial.print(bMvi); Serial.print(' ');` | Mavi buton değerini ve bir boşluk yaz |
| `118` | `Serial.print(bKrm); Serial.print(' ');` | Kırmızı buton değerini ve bir boşluk yaz |
| `119` | `Serial.print(bSri);` | Sarı buton değerini yaz |
| `120` | `Serial.print(F(" \| ANA[A4..A7]: "));` | Analog değer başlığını yaz |
| `121` | `Serial.print(valA4); Serial.print(',');` | A4 değerini ve virgül yaz |
| `122` | `Serial.print(valA5); Serial.print(',');` | A5 değerini ve virgül yaz |
| `123` | `Serial.print(valA6); Serial.print(',');` | A6 değerini ve virgül yaz |
| `124` | `Serial.print(valA7);` | A7 değerini yaz |
| `125` | `Serial.print(F(" \| D[3,4,5,6,7]: "));` | Dijital port başlığını yaz |
| `126` | `Serial.print(d3); Serial.print(d4);` | D3 ve D4 değerlerini yaz |
| `127` | `Serial.print(d5); Serial.print(d6);` | D5 ve D6 değerlerini yaz |
| `128` | `Serial.println(d7);` | D7 değerini yazıp alt satıra geç |
| `130` | `if (bYsl == LOW \|\| bMvi == LOW \|\| bKrm == LOW \|\| bSri == LOW) {` | Herhangi bir butona basıldıysa... |
| `131` | `gozler.setPixelColor(0, gozler.Color(0, 200, 120));` | Sol gözü nane yeşili yak |
| `132` | `gozler.setPixelColor(1, gozler.Color(0, 200, 120));` | Sağ gözü nane yeşili yak |
| `133` | `gozler.show();` | Gözlerdeki rengi güncelle |
| `134` | `} else {` | Hiçbir butona basılmıyorsa... |
| `135` | `gozler.clear();` | Göz renklerini temizle |
| `136` | `gozler.show();` | Gözleri söndür |
| `137` | `}` | if/else bloğu biter |
| `139` | `ekran.clearDisplay();` | Ekranı temizle (yeni sayfa) |
| `140` | `ekran.setCursor(0, 0);` | En sol üst köşeye git |
| `141` | `ekran.print(F("BTN:"));` | Ekrana "BTN:" yaz |
| `142` | `ekran.print(bYsl); ekran.print(bMvi);` | Yeşil ve mavi buton durumunu yan yana yaz |
| `143` | `ekran.print(bKrm); ekran.print(bSri);` | Kırmızı ve sarı buton durumunu yan yana yaz |
| `145` | `ekran.setCursor(0, 10);` | 2. satır sol tarafa git |
| `146` | `ekran.print(F("A4:")); ekran.print(valA4);` | A4 analog değerini yaz |
| `147` | `ekran.setCursor(44, 10);` | 2. satır sağ tarafa git |
| `148` | `ekran.print(F("A5:")); ekran.print(valA5);` | A5 analog değerini yaz |
| `150` | `ekran.setCursor(0, 20);` | 3. satır sol tarafa git |
| `151` | `ekran.print(F("A6:")); ekran.print(valA6);` | A6 analog değerini yaz |
| `152` | `ekran.setCursor(44, 20);` | 3. satır sağ tarafa git |
| `153` | `ekran.print(F("A7:")); ekran.print(valA7);` | A7 analog değerini yaz |
| `155` | `ekran.drawFastHLine(0, 30, 84, BLACK);` | 30. satıra ayırıcı çizgi çiz |
| `156` | `ekran.setCursor(0, 34);` | Çizginin altına git |
| `157` | `ekran.print(F("D34567: "));` | Dijital pin etiketini yaz |
| `158` | `ekran.print(d3); ekran.print(d4);` | D3 ve D4 durumunu yaz |
| `159` | `ekran.print(d5); ekran.print(d6);` | D5 ve D6 durumunu yaz |
| `160` | `ekran.print(d7);` | D7 durumunu yaz |
| `161` | `ekran.display();` | Hazırlanan ekran görüntüsünü Nokia 5110'a gönder |
| `162` | `}` | loop() bölümü biter ve hemen tekrar başlar |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
=========================================
  BULUT BOARD DONANIM TESTI BASLADI
=========================================
BTN[A0-A3]: 1 1 1 1 | ANA[A4..A7]: 412,398,505,490 | D[3,4,5,6,7]: 11111
BTN[A0-A3]: 0 1 1 1 | ANA[A4..A7]: 410,395,501,488 | D[3,4,5,6,7]: 11111
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Ekran boşsa `setContrast(55)` değerini `45–65` aralığında değiştirin.
- Butona basmadığınız halde `0` görünüyorsa kartınızda harici pull-down olabilir (`INPUT_PULLUP` yerine `INPUT` deneyin).

---

[🏠 Ana Sayfa](../README.md) | [Ders 01 ➡️](../ders-01-merhaba-led/README.md)
