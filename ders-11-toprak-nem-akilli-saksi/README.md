# Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi

[⬅️ Ders 10](../ders-10-sicaklik-lm35-termometre/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 12 ➡️](../ders-12-sivi-algilayici-su-seviye/README.md)

## 🎯 Dersin Amacı
**Toprak Nem sensörü** kalibrasyonunu (`KURU_DEGER` / `ISLAK_DEGER`), yüzde dönüşümünü, **elektroliz / korozyon koruma** bilincini ve Nokia 5110 ekranda **dinamik yüz ifadesi arayüzü** tasarlamayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Toprak Nem Bulutcuk**
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Dahili Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Toprak Nem Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Kuru toprak elektriği çok az iletir → yüksek direnç → yüksek analog okuma (`~980`).
- Islak toprak iyonlar sayesinde elektriği daha iyi iletir → düşük analog okuma (`~320`).
- `map(ham, 980, 320, 0, 100)` ile ters ölçekli okuma doğrudan **`%0–%100`** nem oranına çevrilir.

> **⚠️ Elektroliz ve Korozyon Uyarısı:** Sensörün iki açık metal bacağı sürekli ıslak toprakta gerilim altında kalırsa oksitlenir. Deneyden sonra probları peçeteyle kurulayın; kalıcı saksı projelerinde toprağa **yalnızca metal uçları** batırın (üstteki elektronik bileşenleri kuru tutun!).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kendi saksı toprağınız için havadaki ve sulu bardaktaki gerçek değerleri Seri Monitör'den okuyup `KURU_DEGER` ve `ISLAK_DEGER` sabitlerini kalibre edin.
2. **Orta:** Kuru/İyi/Islak eşiklerini (`30`, `65`) kaktüs (`15–40`) veya fesleğen (`45–75`) gibi farklı bitkilere göre butonla seçilebilir yapın!
3. **Zor:** Ders 18'e gelince `Sokak Lambası` yerine **Röle Bulutcuk** bağlayıp mini su pompasıyla otomatik sulama yapın (Final projesinde hazır!).

## 🔍 Kodun Adım Adım Açıklaması

- `nemOkuYuzde(&hamDeger)`: Hem kalibrasyon için ham ADC'yi hem de yüzdeyi tek fonksiyonda **işaretçi (pointer)** ile döndürür.
- `yuzde < 30` durumunda `SULA!` mesajı, üzgün yüz, kırmızı halka, yanıp sönen lamba ve seyrek (4 sn'de bir) buzzer uyarısı devreye girer.
- `yuzde` arttıkça alt kısımdaki çubuk grafik genişler.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-11-toprak-nem-akilli-saksi.ino](ders-11-toprak-nem-akilli-saksi.ino)

```cpp
/**
 * Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi
 *
 * Bitkinin toprağı kuru mu, mutlu mu, yoksa çok mu ıslak?
 * Ekranda gülen/üzgün yüz çizer ve kuruyunca haber verir!
 */

#include <Adafruit_GFX.h> // Ekrana şekil ve yazı çizen kütüphane
#include <Adafruit_PCD8544.h> // Nokia 5110 ekran sürücüsü
#include <Adafruit_NeoPixel.h> // Rengarenk halka sürücüsü

Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11); // Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11

constexpr uint8_t PIN_TOPRAK      = A6; // Toprak nem sensörü pini (Port B = A6)
constexpr uint8_t PIN_SOKAK_LAMBA = 5; // Uyarı için Sokak Lambası pini (Port D = D5)
constexpr uint8_t PIN_RENGARENK   = 6; // Rengarenk halka pini (Port E = D6)
constexpr uint8_t PIN_BUZZER      = 2; // Susuzluk uyarısı için buzzer (2)

Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800); // 4 LED'li halkayı tanıt

constexpr int KURU_DEGER  = 980; // Tam kuru (havada) sensör sayısı — gerekirse kalibre et!
constexpr int ISLAK_DEGER = 320; // Tam ıslak topraktaki sensör sayısı — gerekirse kalibre et!

unsigned long sonUyariMs = 0; // Son bip uyarısının zamanını tutar

int nemOkuYuzde(int* hamOut) { // Hem ham ADC'yi hem de %0-100 nemi döndüren fonksiyon
  long toplam = 0; // 10 ölçüm toplamı
  for (int i = 0; i < 10; i++) { // 10 kere ölçüm al
    toplam += analogRead(PIN_TOPRAK); // Okumayı toplama ekle
    delay(4); // Ölçümler arası 4 ms bekle
  } // for döngüsü biter
  int ham = (int)(toplam / 10); // Ortalamayı bul
  *hamOut = ham; // Ham sayıyı çağıran yerin kutusuna yaz
  return constrain(map(ham, KURU_DEGER, ISLAK_DEGER, 0, 100), 0, 100); // %0-100 nem olarak sınırla ve döndür
} // nemOkuYuzde() biter

void yuzCiz(int cx, int cy, int ruhHali) { // Ekranda gülen, düz veya üzgün yüz çizen fonksiyon
  ekran.drawCircle(cx, cy, 11, BLACK); // Yüzün yuvarlak çevresini çiz
  ekran.fillCircle(cx - 4, cy - 3, 1, BLACK); // Sol gözü çiz
  ekran.fillCircle(cx + 4, cy - 3, 1, BLACK); // Sağ gözü çiz

  if (ruhHali == 1) { // Mutluysa...
    ekran.drawLine(cx - 4, cy + 3, cx - 2, cy + 5, BLACK); // Gülücük sol çizgi
    ekran.drawLine(cx - 2, cy + 5, cx + 2, cy + 5, BLACK); // Gülücük alt çizgi
    ekran.drawLine(cx + 2, cy + 5, cx + 4, cy + 3, BLACK); // Gülücük sağ çizgi
  } else if (ruhHali == 0) { // Nötr (çok ıslak) ise...
    ekran.drawFastHLine(cx - 4, cy + 4, 9, BLACK); // Düz çizgi ağız çiz
  } else { // Susamış / üzgünse...
    ekran.drawLine(cx - 4, cy + 6, cx - 2, cy + 4, BLACK); // Üzgün sol çizgi
    ekran.drawLine(cx - 2, cy + 4, cx + 2, cy + 4, BLACK); // Üzgün üst çizgi
    ekran.drawLine(cx + 2, cy + 4, cx + 4, cy + 6, BLACK); // Üzgün sağ çizgi
  } // if/else bloğu biter
} // yuzCiz() biter

void halkaRenk(uint8_t r, uint8_t g, uint8_t b) { // Halkanın 4 LED'ini aynı renge boyayan fonksiyon
  uint32_t renk = halka.Color(r, g, b); // RGB sayılarından renk oluştur
  for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk); // 4 LED'e ata
  halka.show(); // Rengi halkaya gönder
} // halkaRenk() biter

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambasını çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  ekran.begin(); // Nokia 5110 ekranı başlat
  ekran.setContrast(55); // Ekran koyuluğunu ayarla

  halka.begin(); // Rengarenk halkayı başlat
  halka.setBrightness(35); // Parlaklığı 35/255 yap

  Serial.println(F("Ders 11: Akilli Bitki Takip Sistemi hazir!")); // Açılış mesajı
} // setup() biter

void loop() { // Sürekli tekrar eder
  int hamDeger = 0; // Ham sensör sayısını saklayacak kutu
  int nemYuzde = nemOkuYuzde(&hamDeger); // Nemi yüzde olarak ve ham sayıyı kutuya al

  int ruhHali = 1; // Yüz ifadesi (1=mutlu, 0=ıslak, -1=susamış)
  const char* mesaj = "IYI"; // Ekranda yazacak kısa mesaj

  if (nemYuzde < 30) { // Toprak %30'un altında kuruysa...
    ruhHali = -1; // Üzgün yüz seç
    mesaj = "SULA!"; // "SULA!" uyarısı seç
    halkaRenk(255, 0, 0); // Halkayı kırmızı yak
    digitalWrite(PIN_SOKAK_LAMBA, ((millis() / 500) % 2 == 0) ? HIGH : LOW); // Lambayı yarım saniyede bir yakıp söndür
    if (millis() - sonUyariMs >= 4000) { // Her 4 saniyede bir kısa bip çal
      sonUyariMs = millis(); // Son uyarı zamanını güncelle
      tone(PIN_BUZZER, 700, 100); // 700 Hz kısa hatırlatma sesi
    } // bip zaman if bloğu biter
  } else if (nemYuzde <= 65) { // %30 - %65 arası ideal nemse...
    ruhHali = 1; // Mutlu yüz seç!
    mesaj = "MUTLU"; // "MUTLU" yaz
    halkaRenk(0, 220, 40); // Halkayı yeşil yak
    digitalWrite(PIN_SOKAK_LAMBA, LOW); // Uyarı lambasını kapat
  } else { // %65 üstü çok ıslaksa...
    ruhHali = 0; // Düz yüz seç
    mesaj = "ISLAK"; // "ISLAK" yaz
    halkaRenk(0, 100, 255); // Halkayı mavi yak
    digitalWrite(PIN_SOKAK_LAMBA, LOW); // Uyarı lambasını kapat
  } // nem karar bloğu biter

  ekran.clearDisplay(); // Ekranı temizle
  ekran.setTextSize(1); // Küçük yazı boyutu
  ekran.setCursor(0, 0); // Sol üst köşe
  ekran.print(F("AKILLI SAKSI")); // Başlığı yaz
  ekran.drawFastHLine(0, 9, 84, BLACK); // Ayırıcı çizgi çiz

  yuzCiz(15, 25, ruhHali); // Sol tarafta bitkinin yüzünü çiz

  ekran.setTextSize(2); // Büyük yazı boyutu
  ekran.setCursor(32, 14); // Sağ üst kısma geç
  ekran.print(nemYuzde); // Nem yüzdesini büyükçe yaz
  ekran.setTextSize(1); // Küçük boyuta dön
  ekran.print(F("%")); // Yüzde işaretini ekle

  ekran.setCursor(34, 31); // Yüzdenin altına in
  ekran.print(mesaj); // Kısa durum mesajını yaz

  int barW = map(nemYuzde, 0, 100, 0, 80); // Nem yüzdesini alt çubuk genişliğine çevir
  ekran.drawRect(0, 41, 84, 7, BLACK); // Alt çubuk çerçevesini çiz
  ekran.fillRect(2, 43, barW, 3, BLACK); // Nem kadar içini doldur
  ekran.display(); // Çizimleri ekrana gönder

  Serial.print(F("Ham=")); // Ham değer etiketi
  Serial.print(hamDeger); // Ham sensör sayısı
  Serial.print(F(" | Nem=%")); // Nem etiketi
  Serial.print(nemYuzde); // Hesaplanan yüzde
  Serial.print(F(" | Durum=")); // Durum etiketi
  Serial.println(mesaj); // Durumu yazıp alt satıra geç

  delay(500); // Yarım saniye bekle
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `103` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Ekrana şekil ve yazı çizen kütüphane |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <Adafruit_NeoPixel.h>` | Rengarenk halka sürücüsü |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_TOPRAK      = A6;` | Toprak nem sensörü pini (Port B = A6) |
| `15` | `constexpr uint8_t PIN_SOKAK_LAMBA = 5;` | Uyarı için Sokak Lambası pini (Port D = D5) |
| `16` | `constexpr uint8_t PIN_RENGARENK   = 6;` | Rengarenk halka pini (Port E = D6) |
| `17` | `constexpr uint8_t PIN_BUZZER      = 2;` | Susuzluk uyarısı için buzzer (2) |
| `19` | `Adafruit_NeoPixel halka(4, PIN_RENGARENK, NEO_GRB + NEO_KHZ800);` | 4 LED'li halkayı tanıt |
| `21` | `constexpr int KURU_DEGER  = 980;` | Tam kuru (havada) sensör sayısı — gerekirse kalibre et! |
| `22` | `constexpr int ISLAK_DEGER = 320;` | Tam ıslak topraktaki sensör sayısı — gerekirse kalibre et! |
| `24` | `unsigned long sonUyariMs = 0;` | Son bip uyarısının zamanını tutar |
| `26` | `int nemOkuYuzde(int* hamOut) {` | Hem ham ADC'yi hem de %0-100 nemi döndüren fonksiyon |
| `27` | `long toplam = 0;` | 10 ölçüm toplamı |
| `28` | `for (int i = 0; i < 10; i++) {` | 10 kere ölçüm al |
| `29` | `toplam += analogRead(PIN_TOPRAK);` | Okumayı toplama ekle |
| `30` | `delay(4);` | Ölçümler arası 4 ms bekle |
| `31` | `}` | for döngüsü biter |
| `32` | `int ham = (int)(toplam / 10);` | Ortalamayı bul |
| `33` | `*hamOut = ham;` | Ham sayıyı çağıran yerin kutusuna yaz |
| `34` | `return constrain(map(ham, KURU_DEGER, ISLAK_DEGER, 0, 100), 0, 100);` | %0-100 nem olarak sınırla ve döndür |
| `35` | `}` | nemOkuYuzde() biter |
| `37` | `void yuzCiz(int cx, int cy, int ruhHali) {` | Ekranda gülen, düz veya üzgün yüz çizen fonksiyon |
| `38` | `ekran.drawCircle(cx, cy, 11, BLACK);` | Yüzün yuvarlak çevresini çiz |
| `39` | `ekran.fillCircle(cx - 4, cy - 3, 1, BLACK);` | Sol gözü çiz |
| `40` | `ekran.fillCircle(cx + 4, cy - 3, 1, BLACK);` | Sağ gözü çiz |
| `42` | `if (ruhHali == 1) {` | Mutluysa... |
| `43` | `ekran.drawLine(cx - 4, cy + 3, cx - 2, cy + 5, BLACK);` | Gülücük sol çizgi |
| `44` | `ekran.drawLine(cx - 2, cy + 5, cx + 2, cy + 5, BLACK);` | Gülücük alt çizgi |
| `45` | `ekran.drawLine(cx + 2, cy + 5, cx + 4, cy + 3, BLACK);` | Gülücük sağ çizgi |
| `46` | `} else if (ruhHali == 0) {` | Nötr (çok ıslak) ise... |
| `47` | `ekran.drawFastHLine(cx - 4, cy + 4, 9, BLACK);` | Düz çizgi ağız çiz |
| `48` | `} else {` | Susamış / üzgünse... |
| `49` | `ekran.drawLine(cx - 4, cy + 6, cx - 2, cy + 4, BLACK);` | Üzgün sol çizgi |
| `50` | `ekran.drawLine(cx - 2, cy + 4, cx + 2, cy + 4, BLACK);` | Üzgün üst çizgi |
| `51` | `ekran.drawLine(cx + 2, cy + 4, cx + 4, cy + 6, BLACK);` | Üzgün sağ çizgi |
| `52` | `}` | if/else bloğu biter |
| `53` | `}` | yuzCiz() biter |
| `55` | `void halkaRenk(uint8_t r, uint8_t g, uint8_t b) {` | Halkanın 4 LED'ini aynı renge boyayan fonksiyon |
| `56` | `uint32_t renk = halka.Color(r, g, b);` | RGB sayılarından renk oluştur |
| `57` | `for (uint8_t i = 0; i < 4; i++) halka.setPixelColor(i, renk);` | 4 LED'e ata |
| `58` | `halka.show();` | Rengi halkaya gönder |
| `59` | `}` | halkaRenk() biter |
| `61` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `62` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `63` | `pinMode(PIN_SOKAK_LAMBA, OUTPUT);` | Sokak lambasını çıkış yap |
| `64` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `66` | `ekran.begin();` | Nokia 5110 ekranı başlat |
| `67` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `69` | `halka.begin();` | Rengarenk halkayı başlat |
| `70` | `halka.setBrightness(35);` | Parlaklığı 35/255 yap |
| `72` | `Serial.println(F("Ders 11: Akilli Bitki Takip Sistemi hazir!"));` | Açılış mesajı |
| `73` | `}` | setup() biter |
| `75` | `void loop() {` | Sürekli tekrar eder |
| `76` | `int hamDeger = 0;` | Ham sensör sayısını saklayacak kutu |
| `77` | `int nemYuzde = nemOkuYuzde(&hamDeger);` | Nemi yüzde olarak ve ham sayıyı kutuya al |
| `79` | `int ruhHali = 1;` | Yüz ifadesi (1=mutlu, 0=ıslak, -1=susamış) |
| `80` | `const char* mesaj = "IYI";` | Ekranda yazacak kısa mesaj |
| `82` | `if (nemYuzde < 30) {` | Toprak %30'un altında kuruysa... |
| `83` | `ruhHali = -1;` | Üzgün yüz seç |
| `84` | `mesaj = "SULA!";` | "SULA!" uyarısı seç |
| `85` | `halkaRenk(255, 0, 0);` | Halkayı kırmızı yak |
| `86` | `digitalWrite(PIN_SOKAK_LAMBA, ((millis() / 500) % 2 == 0) ? HIGH : LOW);` | Lambayı yarım saniyede bir yakıp söndür |
| `87` | `if (millis() - sonUyariMs >= 4000) {` | Her 4 saniyede bir kısa bip çal |
| `88` | `sonUyariMs = millis();` | Son uyarı zamanını güncelle |
| `89` | `tone(PIN_BUZZER, 700, 100);` | 700 Hz kısa hatırlatma sesi |
| `90` | `}` | bip zaman if bloğu biter |
| `91` | `} else if (nemYuzde <= 65) {` | %30 - %65 arası ideal nemse... |
| `92` | `ruhHali = 1;` | Mutlu yüz seç! |
| `93` | `mesaj = "MUTLU";` | "MUTLU" yaz |
| `94` | `halkaRenk(0, 220, 40);` | Halkayı yeşil yak |
| `95` | `digitalWrite(PIN_SOKAK_LAMBA, LOW);` | Uyarı lambasını kapat |
| `96` | `} else {` | %65 üstü çok ıslaksa... |
| `97` | `ruhHali = 0;` | Düz yüz seç |
| `98` | `mesaj = "ISLAK";` | "ISLAK" yaz |
| `99` | `halkaRenk(0, 100, 255);` | Halkayı mavi yak |
| `100` | `digitalWrite(PIN_SOKAK_LAMBA, LOW);` | Uyarı lambasını kapat |
| `101` | `}` | nem karar bloğu biter |
| `103` | `ekran.clearDisplay();` | Ekranı temizle |
| `104` | `ekran.setTextSize(1);` | Küçük yazı boyutu |
| `105` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `106` | `ekran.print(F("AKILLI SAKSI"));` | Başlığı yaz |
| `107` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi çiz |
| `109` | `yuzCiz(15, 25, ruhHali);` | Sol tarafta bitkinin yüzünü çiz |
| `111` | `ekran.setTextSize(2);` | Büyük yazı boyutu |
| `112` | `ekran.setCursor(32, 14);` | Sağ üst kısma geç |
| `113` | `ekran.print(nemYuzde);` | Nem yüzdesini büyükçe yaz |
| `114` | `ekran.setTextSize(1);` | Küçük boyuta dön |
| `115` | `ekran.print(F("%"));` | Yüzde işaretini ekle |
| `117` | `ekran.setCursor(34, 31);` | Yüzdenin altına in |
| `118` | `ekran.print(mesaj);` | Kısa durum mesajını yaz |
| `120` | `int barW = map(nemYuzde, 0, 100, 0, 80);` | Nem yüzdesini alt çubuk genişliğine çevir |
| `121` | `ekran.drawRect(0, 41, 84, 7, BLACK);` | Alt çubuk çerçevesini çiz |
| `122` | `ekran.fillRect(2, 43, barW, 3, BLACK);` | Nem kadar içini doldur |
| `123` | `ekran.display();` | Çizimleri ekrana gönder |
| `125` | `Serial.print(F("Ham="));` | Ham değer etiketi |
| `126` | `Serial.print(hamDeger);` | Ham sensör sayısı |
| `127` | `Serial.print(F(" \| Nem=%"));` | Nem etiketi |
| `128` | `Serial.print(nemYuzde);` | Hesaplanan yüzde |
| `129` | `Serial.print(F(" \| Durum="));` | Durum etiketi |
| `130` | `Serial.println(mesaj);` | Durumu yazıp alt satıra geç |
| `132` | `delay(500);` | Yarım saniye bekle |
| `133` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 11: Akilli Bitki Takip Sistemi hazir!
Ham=980 | Nem=%0 | Durum=SULA!
Ham=540 | Nem=%66 | Durum=ISLAK
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Farklı toprak türlerinde `KURU_DEGER` ve `ISLAK_DEGER` değişir; saksınız için mutlaka kalibre edin.
- Elektroliz nedeniyle sensörü deney sonrası kurulayın ve elektronik üst kısmı ıslatmayın!

---

[⬅️ Ders 10](../ders-10-sicaklik-lm35-termometre/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 12 ➡️](../ders-12-sivi-algilayici-su-seviye/README.md)
