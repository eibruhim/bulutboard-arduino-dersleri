# Ders 15 — Joystick Bulutcuk ile Mini Oyun Konsolu ("Yıldız Yakala")

[⬅️ Ders 14](../ders-14-nokia-5110-grafik-ekran/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 16 ➡️](../ders-16-mesafe-park-sensoru/README.md)

## 🎯 Dersin Amacı
**Çift eksenli analog joystick** okumayı, **otomatik merkez kalibrasyonu ve ölü bölge (deadzone)** uygulamayı, `millis()` tabanlı **sabit FPS oyun döngüsü** yazmayı ve **EEPROM** ile kalıcı rekor saklamayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Joystick Bulutcuk** (2 eksenli analog)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Yeşil Buton (`A0`)** — başlat / tekrar oyna
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
> **Joystick Bulutcuk yalnızca Port C (Kırmızı) üzerinde çalışır!**

| Modül | Port | Arduino Pinleri |
| --- | --- | --- |
| **Joystick Bulutcuk** | **Port C (Kırmızı)** | **`X = A5`**, **`Y = A4`** |
| Başlat Butonu | Dahili (Yeşil) | `A0` |

## 💡 Önemli Teknik Kavramlar
- **Ölü Bölge (Deadzone):** Joystick bırakıldığında yay mekanizması tam `512` yerine `505–520` arasında durabilir. `abs(dx) > 90` filtresi sayesinde geminiz kendi kendine kaymaz!
- **EEPROM İmzası (`0xB7`):** Yeni bir ATmega328P'nin EEPROM hücreleri `0xFF` (`255`) doludur. `EEPROM_IMZA` kontrolü sayesinde ilk açılışta sahte "Rekor: 255" hatası oluşmaz!

## ⚠️ Sık Yapılan Hatalar
- Joystick sağ/sol veya yukarı/aşağı ters gidiyorsa ilgili satırdaki `+` ve `-` işaretlerini yer değiştirin (`oyuncuX += (dx > 0) ? -3 : 3;`).
- `EEPROM.write()` yerine her karede yazma yapmayın (EEPROM yaklaşık 100.000 yazma ömrüne sahiptir; biz yalnızca oyun bitip rekor kırılınca yazıyoruz!).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Başlangıç can sayısını `5` yapın ve her `10` puanda bir can kazandırın.
2. **Orta:** **Mavi Buton (`A1`)**'a basıldığında oyunu duraklatma (`DURAKLAT`) özelliği ekleyin.
3. **Zor:** Aynı donanımla iki oyunculu klasik **Pong** oyunu tasarlayın (Oyuncu 1 = Joystick, Oyuncu 2 = Yeşil/Mavi butonlar!).

## 🔍 Kodun Adım Adım Açıklaması

- `setup()` içinde 8 örnekle joystick'in gerçek merkez (`merkezX`, `merkezY`) değeri otomatik ölçülür.
- `DEADZONE = 90`: Bırakılan joystick'teki ufak sapmaların gemiyi kaydırmasını önler.
- `EEPROM.update()`: Rekor kırıldığında **yalnızca değişen baytları** yazarak EEPROM ömrünü korur.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-15-joystick-ve-mini-oyun.ino](ders-15-joystick-ve-mini-oyun.ino)

```cpp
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
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `169` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `9` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `10` | `#include <EEPROM.h>` | Elektrik gitse bile silinmeyen rekor defteri (EEPROM) kütüphanesi |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_JOY_X   = A5;` | Joystick sağ-sol (X) pini — Port C: X-A5 |
| `15` | `constexpr uint8_t PIN_JOY_Y   = A4;` | Joystick yukarı-aşağı (Y) pini — Port C: Y-A4 |
| `16` | `constexpr uint8_t PIN_BUZZER  = 2;` | Oyun ses efektleri için buzzer (2) |
| `17` | `constexpr uint8_t PIN_LED     = 13;` | Yıldız yakalayınca yanıp sönen Mavi LED (13) |
| `18` | `constexpr uint8_t PIN_BTN_BAS = A0;` | Yeşil buton: başlat ve tekrar oyna |
| `20` | `constexpr int EEPROM_IMZA_ADRES = 0;` | EEPROM'da imza işareti saklanan 0. kutu |
| `21` | `constexpr int EEPROM_SKOR_ADRES = 1;` | EEPROM'da rekor skorun saklandığı 1. kutu |
| `22` | `constexpr uint8_t EEPROM_IMZA   = 0xB7;` | "Bu kutuda gerçekten bizim rekorumuz var!" işareti |
| `24` | `constexpr int DEADZONE = 90;` | Joystick ortadayken küçük kaymaları yok sayan dinlenme alanı |
| `25` | `int merkezX = 512;` | Açılışta ölçülecek X merkez sayısı |
| `26` | `int merkezY = 512;` | Açılışta ölçülecek Y merkez sayısı |
| `28` | `enum OyunDurumu { DURUM_BASLA, DURUM_OYNA, DURUM_BITTI };` | Oyunun 3 ekranı |
| `29` | `OyunDurumu durum = DURUM_BASLA;` | Başta başlangıç ekranıyla açıl |
| `31` | `int oyuncuX = 40;` | Uzay gemisinin sol-sağ başlangıç yeri |
| `32` | `int oyuncuY = 38;` | Uzay gemisinin yukarı-aşağı başlangıç yeri |
| `33` | `int yildizX = 20, yildizY = 12;` | İlk yıldızın konumu |
| `34` | `int tasX = 60, tasY = 10;` | İlk göktaşının konumu |
| `36` | `int skor = 0;` | O anki puanımız |
| `37` | `int enYuksek = 0;` | Şu ana kadar kırılmış en yüksek rekor |
| `38` | `int can = 3;` | Kalan can hakkımız (3 can) |
| `39` | `unsigned long sonKareMs = 0;` | Son oyun karesinin çizildiği an |
| `41` | `int yuksekSkorOku() {` | EEPROM'dan kayıtlı rekoru okuyan fonksiyon |
| `42` | `if (EEPROM.read(EEPROM_IMZA_ADRES) != EEPROM_IMZA) {` | İlk kez açılıyorsa (imza yoksa)... |
| `43` | `return 0;` | ...sahte 255 yerine 0 döndür! |
| `44` | `}` | if bloğu biter |
| `45` | `return EEPROM.read(EEPROM_SKOR_ADRES);` | Kayıtlı gerçek rekoru döndür |
| `46` | `}` | yuksekSkorOku() biter |
| `48` | `void yuksekSkorKaydet(int yeniSkor) {` | Yeni rekoru EEPROM'a kaydeden fonksiyon |
| `49` | `if (yeniSkor > 255) yeniSkor = 255;` | 1 baytlık kutuya en fazla 255 sığar |
| `50` | `EEPROM.update(EEPROM_IMZA_ADRES, EEPROM_IMZA);` | İmza farklıysa yaz (hafıza ömrünü korur!) |
| `51` | `EEPROM.update(EEPROM_SKOR_ADRES, (uint8_t)yeniSkor);` | Yeni rekor farklıysa yaz |
| `52` | `}` | yuksekSkorKaydet() biter |
| `54` | `void oyunuSifirla() {` | Yeni oyuna başlarken her şeyi başa alan fonksiyon |
| `55` | `oyuncuX = 40;` | Gemiyi ortaya koy |
| `56` | `oyuncuY = 38;` | Gemiyi alt kısma koy |
| `57` | `yildizX = random(6, 78);` | Yıldızı rastgele bir sütundan bırak |
| `58` | `yildizY = 11;` | Yıldızı üstten başlat |
| `59` | `tasX    = random(6, 78);` | Göktaşını rastgele bir sütundan bırak |
| `60` | `tasY    = -6;` | Göktaşı biraz gecikmeli ekrana girsin |
| `61` | `skor    = 0;` | Puanı sıfırla |
| `62` | `can     = 3;` | Canları 3 yap |
| `63` | `durum   = DURUM_OYNA;` | Oyun ekranına geç |
| `64` | `tone(PIN_BUZZER, 660, 80);` | Başlangıç bip sesi çal |
| `65` | `}` | oyunuSifirla() biter |
| `67` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `68` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `69` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `70` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED'i çıkış yap |
| `71` | `pinMode(PIN_BTN_BAS, INPUT_PULLUP);` | Yeşil butonu giriş yap |
| `72` | `randomSeed(analogRead(A6));` | Boşta duran A6'dan rastgele sayı tohumu al (her oyunda farklı olsun!) |
| `74` | `long sx = 0, sy = 0;` | Merkez kalibrasyonu toplam kutuları |
| `75` | `for (int i = 0; i < 8; i++) {` | 8 kere joystick'in durduğu orta yeri ölç |
| `76` | `sx += analogRead(PIN_JOY_X);` | X değerini ekle |
| `77` | `sy += analogRead(PIN_JOY_Y);` | Y değerini ekle |
| `78` | `delay(10);` | 10 ms bekle |
| `79` | `}` | for döngüsü biter |
| `80` | `merkezX = (int)(sx / 8);` | Ortalama X merkezini kaydet |
| `81` | `merkezY = (int)(sy / 8);` | Ortalama Y merkezini kaydet |
| `83` | `enYuksek = yuksekSkorOku();` | Eski rekoru EEPROM'dan yükle |
| `85` | `ekran.begin();` | Ekranı başlat |
| `86` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `87` | `Serial.println(F("Ders 15: Yildiz Yakala Oyunu hazir!"));` | Açılış mesajı |
| `88` | `}` | setup() biter |
| `90` | `void loop() {` | Sürekli tekrar eder |
| `91` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `93` | `if (durum == DURUM_BASLA) {` | Başlangıç ekranındaysak... |
| `94` | `if (digitalRead(PIN_BTN_BAS) == LOW) {` | Yeşil butona basıldıysa... |
| `95` | `delay(150);` | Kısa bekleme |
| `96` | `oyunuSifirla();` | Oyunu başlat! |
| `97` | `}` | if bloğu biter |
| `98` | `if (simdi - sonKareMs >= 100) {` | Ekranı 100 ms'de bir güncelle |
| `99` | `sonKareMs = simdi;` | Zamanı güncelle |
| `100` | `ekran.clearDisplay();` | Ekranı temizle |
| `101` | `ekran.setTextColor(BLACK);` | Siyah yazı |
| `102` | `ekran.setTextSize(1);` | Küçük yazı |
| `103` | `ekran.setCursor(4, 3);` | Üst başlık konumu |
| `104` | `ekran.println(F("YILDIZ YAKALA"));` | Oyunun adını yaz |
| `105` | `ekran.drawFastHLine(0, 12, 84, BLACK);` | Başlık çizgisi |
| `106` | `ekran.setCursor(4, 18);` | Orta satır |
| `107` | `ekran.print(F("Rekor: "));` | Rekor etiketi |
| `108` | `ekran.println(enYuksek);` | Kayıtlı en yüksek skoru göster |
| `109` | `ekran.setCursor(4, 32);` | Alt satır |
| `110` | `ekran.println(F("YESIL: BASLA"));` | Nasıl başlanacağını yaz |
| `111` | `ekran.display();` | Ekranda göster |
| `112` | `}` | çizim if bloğu biter |
| `113` | `return;` | Oyun başlamadığı için geri kalanına geçme |
| `114` | `}` | DURUM_BASLA biter |
| `116` | `if (durum == DURUM_BITTI) {` | Oyun bittiyse... |
| `117` | `if (digitalRead(PIN_BTN_BAS) == LOW) {` | Yeşil butona basıldıysa... |
| `118` | `delay(150);` | Kısa bekleme |
| `119` | `oyunuSifirla();` | Yeni oyun başlat! |
| `120` | `}` | if bloğu biter |
| `121` | `if (simdi - sonKareMs >= 120) {` | Ekranı 120 ms'de bir çiz |
| `122` | `sonKareMs = simdi;` | Zamanı güncelle |
| `123` | `ekran.clearDisplay();` | Ekranı temizle |
| `124` | `ekran.setCursor(12, 4);` | Başlık konumu |
| `125` | `ekran.println(F("OYUN BITTI"));` | Oyun sonu yazısı |
| `126` | `ekran.drawFastHLine(0, 14, 84, BLACK);` | Ayırıcı çizgi |
| `127` | `ekran.setCursor(6, 18);` | Skor satırı |
| `128` | `ekran.print(F("Skor: "));` | Etiket |
| `129` | `ekran.println(skor);` | Bu oyundaki puan |
| `130` | `ekran.setCursor(6, 28);` | Rekor satırı |
| `131` | `ekran.print(F("Rekor: "));` | Etiket |
| `132` | `ekran.println(enYuksek);` | En yüksek puan |
| `133` | `ekran.setCursor(4, 39);` | Alt satır |
| `134` | `ekran.println(F("YESIL: TEKRAR"));` | Yeniden oynama ipucu |
| `135` | `ekran.display();` | Ekranda göster |
| `136` | `}` | çizim if bloğu biter |
| `137` | `return;` | Geri kalanına geçme |
| `138` | `}` | DURUM_BITTI biter |
| `140` | `if (simdi - sonKareMs < 50) return;` | Oyunu sabit hızda (~20 kare/sn) tutmak için 50 ms bekle |
| `141` | `sonKareMs = simdi;` | Yeni kare zamanını kaydet |
| `143` | `int dx = analogRead(PIN_JOY_X) - merkezX;` | Joystick'in merkezden sağa/sola sapması |
| `144` | `int dy = analogRead(PIN_JOY_Y) - merkezY;` | Joystick'in merkezden yukarı/aşağı sapması |
| `146` | `if (abs(dx) > DEADZONE) {` | Ölü bölgeden fazla itildiyse... |
| `147` | `oyuncuX += (dx > 0) ? 3 : -3;` | ...gemiyi sağa (+3) veya sola (-3) kaydır |
| `148` | `}` | X hareket if bloğu biter |
| `149` | `if (abs(dy) > DEADZONE) {` | Ölü bölgeden fazla itildiyse... |
| `150` | `oyuncuY += (dy > 0) ? 2 : -2;` | ...gemiyi aşağı (+2) veya yukarı (-2) kaydır |
| `151` | `}` | Y hareket if bloğu biter |
| `153` | `oyuncuX = constrain(oyuncuX, 2, 74);` | Gemi ekranın sağından/solundan dışarı çıkmasın |
| `154` | `oyuncuY = constrain(oyuncuY, 12, 42);` | Gemi başlık çizgisinden veya alttan dışarı çıkmasın |
| `156` | `int hiz = 1 + (skor / 8);` | Her 8 puanda nesneler biraz daha hızlansın! |
| `157` | `if (hiz > 4) hiz = 4;` | Hız en fazla 4 olsun (oynanabilir kalsın) |
| `158` | `yildizY += hiz;` | Yıldızı aşağı indir |
| `159` | `tasY    += hiz + 1;` | Göktaşı yıldızdan biraz daha hızlı düşsün |
| `161` | `if (abs(yildizX - (oyuncuX + 4)) < 7 && abs(yildizY - (oyuncuY + 2)) < 6) {` | Gemi yıldıza değdiyse... |
| `162` | `skor++;` | ...1 puan kazan! |
| `163` | `tone(PIN_BUZZER, 1250, 50);` | Neşeli yakalama sesi çal |
| `164` | `digitalWrite(PIN_LED, HIGH);` | Mavi LED'i yak |
| `165` | `yildizX = random(6, 78);` | Yeni yıldızı rastgele yerden bırak |
| `166` | `yildizY = 10;` | Üstten başlat |
| `167` | `} else {` | Yakalamadıysa... |
| `168` | `digitalWrite(PIN_LED, LOW);` | Mavi LED'i söndür |
| `169` | `}` | yıldız if/else biter |
| `171` | `if (abs(tasX - (oyuncuX + 4)) < 6 && abs(tasY - (oyuncuY + 2)) < 6) {` | Göktaşı gemiye çarptıysa... |
| `172` | `can--;` | ...1 can kaybet! |
| `173` | `tone(PIN_BUZZER, 220, 180);` | Kalın çarpma sesi çal |
| `174` | `tasX = random(6, 78);` | Göktaşını yeni rastgele yere ışınla |
| `175` | `tasY = 10;` | Üstten başlat |
| `176` | `if (can <= 0) {` | Canlar bittiyse... |
| `177` | `if (skor > enYuksek) {` | Rekor kırıldıysa... |
| `178` | `enYuksek = skor;` | ...yeni rekoru güncelle |
| `179` | `yuksekSkorKaydet(enYuksek);` | ...EEPROM defterine kalıcı yaz! |
| `180` | `}` | rekor if bloğu biter |
| `181` | `durum = DURUM_BITTI;` | Oyun bitti ekranına geç |
| `182` | `return;` | Bu turu sonlandır |
| `183` | `}` | can bitti if bloğu biter |
| `184` | `}` | göktaşı if bloğu biter |
| `186` | `if (yildizY > 47) { yildizX = random(6, 78); yildizY = 10; }` | Aşağı düşen yıldızı yukarı al |
| `187` | `if (tasY > 47)    { tasX    = random(6, 78); tasY    = 10; }` | Aşağı düşen göktaşını yukarı al |
| `189` | `ekran.clearDisplay();` | Yeni kare için ekranı temizle |
| `190` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `191` | `ekran.print(F("S:"));` | Skor etiketi |
| `192` | `ekran.print(skor);` | Güncel puan |
| `193` | `ekran.setCursor(52, 0);` | Sağ üst köşe |
| `194` | `ekran.print(F("C:"));` | Can etiketi |
| `195` | `ekran.print(can);` | Kalan can |
| `196` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Skor şeridi altına çizgi |
| `198` | `ekran.drawCircle(yildizX, yildizY, 2, BLACK);` | Yıldızı küçük boş halka olarak çiz |
| `199` | `ekran.fillRect(tasX - 2, tasY - 2, 5, 5, BLACK);` | Göktaşını dolu kare olarak çiz |
| `200` | `ekran.fillRect(oyuncuX, oyuncuY, 9, 4, BLACK);` | Uzay gemisinin gövdesini çiz |
| `201` | `ekran.drawPixel(oyuncuX + 4, oyuncuY - 1, BLACK);` | Uzay gemisinin burnunu çiz |
| `203` | `ekran.display();` | Hazırlanan oyun karesini ekranda göster |
| `204` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 15: Yildiz Yakala Oyunu hazir!
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Eksen ters gidiyorsa `dx` veya `dy` işaretini çevirin.
- Başlangıçta **Joystick'e dokunmayın** (ilk 80 ms merkez kalibrasyonu yapılır!).

---

[⬅️ Ders 14](../ders-14-nokia-5110-grafik-ekran/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 16 ➡️](../ders-16-mesafe-park-sensoru/README.md)
