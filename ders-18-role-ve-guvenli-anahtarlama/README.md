# Ders 18 — Röle Bulutcuk ile Düşük Voltajlı Otomasyon ve Güvenlik

[⬅️ Ders 17](../ders-17-motor-servo-ve-fan/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 19 ➡️](../ders-19-bluetooth-uzaktan-kontrol/README.md)

## 🎯 Dersin Amacı
**Elektromekanik röle** çalışma prensibini (`COM` / `NO` kontakları), **aktif-HIGH / aktif-LOW** mantığını, **3 modlu otomasyonu** (manuel / ışığa duyarlı / zamanlayıcı) ve **elektrik güvenliği kurallarını** öğrenmek.

## 🧩 Kullanılan Modüller
- **Röle Bulutcuk** (5 V tek kanallı röle)
- **Işık Bulutcuk (`LDR`)**
- **Dokunmatik Bulutcuk**
- **Nokia 5110 LCD** (dahili, `D8–D12`), **Sarı Buton (`A3`)**, **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Röle Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Işık Bulutcuk (LDR)** | **Port B (Mavi)** | `A6` |
| **Dokunmatik Bulutcuk** | **Port D (Sarı)** | `D5` |

### Düşük Voltajlı Örnek Yük Bağlantısı (Pilli LED / 5 V Zil)
```text
   (+) ───────[ YÜK (5V-12V) ]─────── [NO] Röle Klemensi [COM] ─────── (─)
```
> **🚨 HAYATİ GÜVENLİK UYARISI:**
> Bu eğitim setindeki tüm projeler **düşük voltajlı DC (5 V – 12 V)** içindir.
> **220 V AC priz / şebeke elektriğini yetkili gözetimi olmadan kesinlikle bağlamayın!**

## 💡 Çalışma Mantığı
- Röle, küçük bir Arduino sinyaliyle (`5 V / ~20 mA`) içindeki elektromıknatısı enerjilendirir ve mekanik bir anahtarı ("tık!" sesiyle) kapatarak daha güçlü bir devreyi izole şekilde açar.
- Röle modülünüz ters çalışıyorsa koddaki `ROLE_AKTIF_HIGH` değerini `false` yapın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `ZAMANLI_SURE_MS` değerini `30000` (30 saniye) yaparak merdiven otomatiği yapın.
2. **Orta:** **Röle** açıkken `D13` mavi LED sürekli yansın, kapalıyken saniyede 1 kez göz kırpsın.
3. **Zor:** Aynı güvenlik mantığını **Toprak Nem** sensörüyle birleştirip kuru toprakta 5 saniyelik sulama darbesi veren akıllı pompa kontrolcüsü yapın!

## 🔍 Kodun Adım Adım Açıklaması

- `roleYaz(acik)`: Durum değişmedikçe tekrar yazmaz; açılış/kapanışta farklı frekansta kısa bip üretir ve `acilmaMs`'yi günceller.
- `ZAMANLI` mod: Dokunmatik tetiklendikten **10 saniye** sonra röleyi emniyet amaçlı otomatik kapatır.
- `OTOMATIK` mod: LDR histerezisi (`380 / 520`) ile karanlıkta kararlı anahtarlama yapar.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-18-role-ve-guvenli-anahtarlama.ino](ders-18-role-ve-guvenli-anahtarlama.ino)

```cpp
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
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `98` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `9` | `#include <Adafruit_GFX.h>` | Grafik çizim kütüphanesi |
| `10` | `#include <Adafruit_PCD8544.h>` | Nokia 5110 ekran sürücüsü |
| `12` | `Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);` | Ekran pin sırası: CLK=8, DIN=9, DC=10, CE=12, RST=11 |
| `14` | `constexpr uint8_t PIN_ROLE       = 4;` | Röle Bulutcuk pini (Port A = D4) |
| `15` | `constexpr uint8_t PIN_LDR        = A6;` | Işık sensörü (LDR) pini (Port B = A6) |
| `16` | `constexpr uint8_t PIN_DOKUNMATIK = 5;` | Dokunmatik Bulutcuk pini (Port D = D5) |
| `17` | `constexpr uint8_t PIN_MOD_BTN    = A3;` | Sarı buton: mod seçimi |
| `18` | `constexpr uint8_t PIN_BUZZER     = 2;` | Onay sesi için buzzer (2) |
| `20` | `constexpr bool ROLE_AKTIF_HIGH = true;` | Rölen ters çalışıyorsa bunu false yap! |
| `22` | `constexpr int LDR_KARANLIK = 380;` | Bu değerin altı karanlık (otomatik aç) |
| `23` | `constexpr int LDR_AYDINLIK = 520;` | Bu değerin üstü aydınlık (otomatik kapat) |
| `24` | `constexpr unsigned long ZAMANLI_SURE_MS = 10000UL;` | Zamanlı modda 10 saniye sonra kendi kapanır |
| `26` | `enum RoleModu { MOD_MANUEL, MOD_OTOMATIK, MOD_ZAMANLI };` | 3 çalışma modu |
| `27` | `RoleModu aktifMod = MOD_MANUEL;` | Manuel modla başla |
| `29` | `bool roleAcik = false;` | Röle şu an açık mı? (başta kapalı) |
| `30` | `bool oncekiDokunma = false;` | Önceki dokunma durumu (tek dokunuş algılama) |
| `31` | `unsigned long acilmaMs = 0;` | Rölenin en son açıldığı an |
| `32` | `unsigned long sonModBtnMs = 0;` | Mod butonu ark önleme zamanı |
| `34` | `void roleYaz(bool acik) {` | Röleyi güvenle açıp kapatan fonksiyon |
| `35` | `if (acik == roleAcik) return;` | Zaten aynı durumdaysa boşuna tekrar tıklatma |
| `36` | `roleAcik = acik;` | Yeni durumu kaydet |
| `37` | `bool seviye = ROLE_AKTIF_HIGH ? acik : !acik;` | Aktif-HIGH/LOW ayarına göre sinyal üret |
| `38` | `digitalWrite(PIN_ROLE, seviye ? HIGH : LOW);` | Röleye elektrik sinyalini gönder |
| `39` | `if (acik) {` | Açıldıysa... |
| `40` | `acilmaMs = millis();` | ...zamanlayıcı için açılış anını kaydet |
| `41` | `tone(PIN_BUZZER, 900, 60);` | ...ince onay bip'i çal |
| `42` | `} else {` | Kapandıysa... |
| `43` | `tone(PIN_BUZZER, 500, 60);` | ...kalın kapanış bip'i çal |
| `44` | `}` | if/else biter |
| `45` | `Serial.println(acik ? F(">> ROLE: CEKTI (ACIK)") : F(">> ROLE: BIRAKTI (KAPALI)"));` | Bilgisayara bildir |
| `46` | `}` | roleYaz() biter |
| `48` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `49` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `50` | `pinMode(PIN_ROLE, OUTPUT);` | Röle pinini çıkış yap |
| `51` | `digitalWrite(PIN_ROLE, ROLE_AKTIF_HIGH ? LOW : HIGH);` | Güvenlik: kart açılınca röle KAPALI başlasın! |
| `53` | `pinMode(PIN_DOKUNMATIK, INPUT);` | Dokunmatik sensörü giriş yap |
| `54` | `pinMode(PIN_MOD_BTN, INPUT_PULLUP);` | Sarı butonu giriş yap |
| `55` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `57` | `ekran.begin();` | Ekranı başlat |
| `58` | `ekran.setContrast(55);` | Ekran koyuluğunu ayarla |
| `60` | `Serial.println(F("Ders 18: Role Otomasyon ve Guvenlik hazir!"));` | Açılış mesajı |
| `61` | `Serial.println(F("DIKKAT: Yalnizca dusuk voltajli DC yuk baglayin!"));` | Güvenlik hatırlatması |
| `62` | `}` | setup() biter |
| `64` | `void loop() {` | Sürekli tekrar eder |
| `65` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `67` | `if (digitalRead(PIN_MOD_BTN) == LOW && (simdi - sonModBtnMs >= 300)) {` | Sarı butona basıldıysa... |
| `68` | `sonModBtnMs = simdi;` | Zamanı güncelle |
| `69` | `aktifMod = (RoleModu)((aktifMod + 1) % 3);` | 0 -> 1 -> 2 -> 0 mod döngüsü |
| `70` | `tone(PIN_BUZZER, 1200, 40);` | Kısa mod değişim sesi |
| `71` | `}` | mod buton if bloğu biter |
| `73` | `bool dokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH);` | Dokunmatik sensöre şu an dokunuluyor mu? |
| `74` | `bool dokunmaTetik = (dokunma && !oncekiDokunma);` | Sadece ilk dokunuş anında true! |
| `75` | `oncekiDokunma = dokunma;` | Bir sonraki tur için sakla |
| `77` | `int isik = analogRead(PIN_LDR);` | Ortam ışığını oku (0-1023) |
| `78` | `const char* modAdi = "MANUEL";` | Ekranda görünecek mod adı |
| `80` | `switch (aktifMod) {` | Seçili moda göre röleyi yönet |
| `81` | `case MOD_MANUEL:` | Elle dokunarak aç/kapa |
| `82` | `modAdi = "MANUEL";` | Başlık |
| `83` | `if (dokunmaTetik) roleYaz(!roleAcik);` | Dokunulduysa röleyi tersine çevir |
| `84` | `break;` | çık |
| `86` | `case MOD_OTOMATIK:` | Işığa göre kendi aç/kapa |
| `87` | `modAdi = "OTOMATIK";` | Başlık |
| `88` | `if (!roleAcik && isik < LDR_KARANLIK)      roleYaz(true);` | Karanlıksa aç |
| `89` | `else if (roleAcik && isik > LDR_AYDINLIK)  roleYaz(false);` | Aydınlıksa kapat |
| `90` | `break;` | çık |
| `92` | `case MOD_ZAMANLI:` | 10 saniyelik merdiven otomatiği |
| `93` | `modAdi = "ZAMANLI";` | Başlık |
| `94` | `if (dokunmaTetik) roleYaz(true);` | Dokununca 10 sn başlat |
| `95` | `if (roleAcik && (simdi - acilmaMs >= ZAMANLI_SURE_MS)) {` | 10 sn dolduysa... |
| `96` | `roleYaz(false);` | ...güvenlik için otomatik kapat! |
| `97` | `}` | süre if bloğu biter |
| `98` | `break;` | çık |
| `99` | `}` | switch bloğu biter |
| `101` | `ekran.clearDisplay();` | Ekranı temizle |
| `102` | `ekran.setTextSize(1);` | Küçük yazı |
| `103` | `ekran.setCursor(0, 0);` | Sol üst köşe |
| `104` | `ekran.print(F("ROLE: "));` | Başlık etiketi |
| `105` | `ekran.print(modAdi);` | Mod adını yaz |
| `106` | `ekran.drawFastHLine(0, 9, 84, BLACK);` | Ayırıcı çizgi |
| `108` | `ekran.setTextSize(2);` | Büyük yazı |
| `109` | `ekran.setCursor(10, 14);` | Orta konum |
| `110` | `ekran.print(roleAcik ? F("ACIK") : F("KAPALI"));` | Röle durumunu büyük yaz |
| `111` | `ekran.setTextSize(1);` | Küçük yazı |
| `113` | `ekran.setCursor(0, 32);` | Işık satırı |
| `114` | `ekran.print(F("Isik ADC: "));` | Etiket |
| `115` | `ekran.print(isik);` | Işık sayısını yaz |
| `117` | `ekran.setCursor(0, 40);` | En alt satır |
| `118` | `if (aktifMod == MOD_ZAMANLI && roleAcik) {` | Zamanlı modda çalışıyorsa kalan süreyi göster |
| `119` | `unsigned long kalan = (ZAMANLI_SURE_MS - (simdi - acilmaMs)) / 1000UL;` | Kalan saniyeyi hesapla |
| `120` | `ekran.print(F("Kalan: "));` | Etiket |
| `121` | `ekran.print(kalan);` | Kalan saniye |
| `122` | `ekran.print(F(" sn"));` | Birim |
| `123` | `} else {` | Diğer durumlarda ipucu göster |
| `124` | `ekran.print(F("SARI: MOD DEG"));` | Mod değiştirme ipucu |
| `125` | `}` | if/else biter |
| `126` | `ekran.display();` | Çizimleri ekrana gönder |
| `128` | `delay(80);` | 80 ms bekle |
| `129` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 18: Role Otomasyon ve Guvenlik hazir!
DIKKAT: Yalnizca dusuk voltajli DC yuk baglayin!
>> ROLE: CEKTI (ACIK)
>> ROLE: BIRAKTI (KAPALI)
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Röleniz ters çalışıyorsa `ROLE_AKTIF_HIGH = false` yapın.
- **220 V AC şebeke elektriğini kesinlikle bağlamayın!**

---

[⬅️ Ders 17](../ders-17-motor-servo-ve-fan/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 19 ➡️](../ders-19-bluetooth-uzaktan-kontrol/README.md)
