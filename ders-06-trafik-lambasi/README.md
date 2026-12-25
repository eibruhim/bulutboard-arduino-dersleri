# Ders 06 — Trafik Lambası Bulutcuk ve Durum Makinesi

[⬅️ Ders 05](../ders-05-rgb-gozler-ve-rengarenk/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 07 ➡️](../ders-07-sokak-lambasi-ve-dokunmatik/README.md)

## 🎯 Dersin Amacı
Gerçek dünya mühendislik sistemlerinin temeli olan **Durum Makinesi (State Machine — `enum` + `switch`)** ve **`millis()` ile bloklamasız programlama** tekniğini **Trafik Lambası Bulutcuk** üzerinde öğrenmek.

## 🧩 Kullanılan Modüller
- **Trafik Lambası Bulutcuk** (3× adreslenebilir LED)
- **Yeşil Buton (`A0`)** — yaya geçidi butonu
- **Dahili Buzzer (`D2`)** — görme engelli yaya sesli uyarısı
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Trafik Lambası Bulutcuk** | **Port E (Mor)** | `D6` |
| Yaya Butonu | Dahili (Yeşil) | `A0` |
| Buzzer | Dahili | `D2` |

## 💡 Çalışma Mantığı
```text
   ┌─────────────────────────────────────┐
   ▼                                     │
KIRMIZI (5 sn) ──> KIRMIZI+SARI (1.5 sn) │
                         │               │
                         ▼               │
   SARI (2 sn) <── YESIL (5 sn / talep=2 sn)
```
- **Neden `delay(5000)` kullanmadık?** `delay(5000)` sırasında işlemci **tamamen uyur**; yaya tam o sırada butona bassa bile algılayamaz! `millis()` sayesinde buton her milisaniye anında yakalanır.

## ⚠️ Sık Yapılan Hatalar
- Trafik lambası sırası ters yanıyorsa (üst yeşil, alt kırmızı) LED indekslerini (`0` ↔ `2`) yer değiştirin.
- Yeşil ve kırmızı renkler yer değiştirmişse `NEO_GRB` yerine `NEO_RGB` deneyin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kırmızı bekleme süresini `8000` ms yapın.
2. **Orta:** **Mavi Buton (`A1`)**'a basıldığında gece modu açılsın ve yalnızca **Sarı lamba saniyede 1 kez yanıp sönsün**.
3. **Zor:** Kırmızıya geçerken son 2 saniyede sarı LED'i de yakıp söndürerek yayalara "acele et" uyarısı ekleyin.

## 🔍 Kodun Adım Adım Açıklaması

- `enum TrafikDurumu`: 4 trafik fazını (`KIRMIZI`, `KIRMIZI_SARI`, `YESIL`, `SARI`) okunaklı durum adlarına dönüştürür.
- **Debounce'lu yaya butonu (`A0`):** `25 ms` ark önleme ile yaya talebini kaçırmadan kaydeder ve `DURUM_YESIL` süresini `5 sn → 2 sn` kısaltır.
- Kırmızı fazda yaya talebi varsa son 1.5 saniyede buzzer bip hızını `600 ms → 200 ms` artırarak sesli uyarı verir.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-06-trafik-lambasi.ino](ders-06-trafik-lambasi.ino)

```cpp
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
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `101` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `#include <Adafruit_NeoPixel.h>` | Renkli 3'lü trafik lambası LED'lerini yöneten kütüphane |
| `10` | `constexpr uint8_t PIN_TRAFIK  = 6;` | Trafik Lambası Bulutcuk pini (Port E = 6) |
| `11` | `constexpr uint8_t ADET_LED    = 3;` | Üst=0 (Kırmızı), Orta=1 (Sarı), Alt=2 (Yeşil) -> 3 LED |
| `12` | `constexpr uint8_t PIN_BUZZER  = 2;` | Yaya sesli uyarısı için buzzer pini (2) |
| `13` | `constexpr uint8_t PIN_YAYA_BTN = A0;` | Yaya geçidi talebi için Yeşil buton (A0) |
| `15` | `Adafruit_NeoPixel trafik(ADET_LED, PIN_TRAFIK, NEO_GRB + NEO_KHZ800);` | 3'lü trafik lambasını tanıt |
| `17` | `enum TrafikDurumu {` | Trafik lambasının olabileceği 4 durum |
| `18` | `DURUM_KIRMIZI,` | Araçlar DURUR |
| `19` | `DURUM_KIRMIZI_SARI,` | Araçlar HAZIRLANIR |
| `20` | `DURUM_YESIL,` | Araçlar GEÇER |
| `21` | `DURUM_SARI` | Araçlar YAVAŞLAR |
| `22` | `};` | enum tanımı biter |
| `24` | `TrafikDurumu durum = DURUM_KIRMIZI;` | Başlangıçta kırmızı ışık yansın |
| `25` | `unsigned long durumBaslangicMs = 0;` | Bu durumun ne zaman başladığını tutan saat |
| `26` | `unsigned long sonBipMs = 0;` | En son yaya bip sesinin çaldığı an |
| `27` | `bool yayaTalebi = false;` | Bir yaya butona bastı mı? (başta hayır) |
| `29` | `bool yayaOncekiHam = false;` | Debounce: butonun bir önceki ham okuması |
| `30` | `bool yayaKararli = false;` | Debounce: butonun kararlı (titremesiz) durumu |
| `31` | `unsigned long yayaSonDegisimMs = 0;` | Debounce: en son değişim anı |
| `32` | `constexpr unsigned long DEBOUNCE_MS = 25;` | Düğme 25 ms sabit kalırsa basışı kabul et |
| `34` | `constexpr unsigned long SURE_KIRMIZI      = 5000;` | Kırmızı ışık süresi: 5 saniye |
| `35` | `constexpr unsigned long SURE_KIRMIZI_SARI = 1500;` | Kırmızı+Sarı süresi: 1.5 saniye |
| `36` | `constexpr unsigned long SURE_YESIL        = 5000;` | Normal yeşil ışık süresi: 5 saniye |
| `37` | `constexpr unsigned long SURE_SARI         = 2000;` | Sarı ışık süresi: 2 saniye |
| `39` | `void lambalariGuncelle(bool kirmizi, bool sari, bool yesil) {` | Hangi lambaların yanacağını ayarlayan fonksiyon |
| `40` | `trafik.setPixelColor(0, kirmizi ? trafik.Color(255, 0, 0)   : 0);` | Üst LED: açıksa kırmızı, kapalıysa 0 |
| `41` | `trafik.setPixelColor(1, sari    ? trafik.Color(255, 160, 0) : 0);` | Orta LED: açıksa sarı, kapalıysa 0 |
| `42` | `trafik.setPixelColor(2, yesil   ? trafik.Color(0, 255, 0)   : 0);` | Alt LED: açıksa yeşil, kapalıysa 0 |
| `43` | `trafik.show();` | Seçimleri lambaya gönder |
| `44` | `}` | lambalariGuncelle() biter |
| `46` | `void durumaGec(TrafikDurumu yeniDurum) {` | Yeni bir trafik durumuna geçen fonksiyon |
| `47` | `durum = yeniDurum;` | Yeni durumu kaydet |
| `48` | `durumBaslangicMs = millis();` | Bu durumun kronometresini başlat |
| `50` | `switch (durum) {` | Yeni duruma göre ışıkları yak ve bilgi yaz |
| `51` | `case DURUM_KIRMIZI:` | Kırmızıya geçildiyse |
| `52` | `lambalariGuncelle(true, false, false);` | Yalnızca kırmızıyı yak |
| `53` | `Serial.println(yayaTalebi ? F("DURUM: KIRMIZI (YAYA GECIYOR)") : F("DURUM: KIRMIZI"));` | Mesajı yaz |
| `54` | `break;` | çık |
| `55` | `case DURUM_KIRMIZI_SARI:` | Kırmızı+Sarıya geçildiyse |
| `56` | `lambalariGuncelle(true, true, false);` | Kırmızı ve sarıyı birlikte yak |
| `57` | `Serial.println(F("DURUM: KIRMIZI + SARI (HAZIRLAN)"));` | Mesajı yaz |
| `58` | `break;` | çık |
| `59` | `case DURUM_YESIL:` | Yeşile geçildiyse |
| `60` | `yayaTalebi = false;` | Yaya geçidi bitti, talebi sıfırla |
| `61` | `lambalariGuncelle(false, false, true);` | Yalnızca yeşili yak |
| `62` | `Serial.println(F("DURUM: YESIL (GEC)"));` | Mesajı yaz |
| `63` | `break;` | çık |
| `64` | `case DURUM_SARI:` | Sarıya geçildiyse |
| `65` | `lambalariGuncelle(false, true, false);` | Yalnızca sarıyı yak |
| `66` | `Serial.println(F("DURUM: SARI (YAVASLA)"));` | Mesajı yaz |
| `67` | `break;` | çık |
| `68` | `}` | switch bloğu biter |
| `69` | `}` | durumaGec() biter |
| `71` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `72` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `73` | `pinMode(PIN_YAYA_BTN, INPUT_PULLUP);` | Yaya butonunu iç yay dirençli giriş yap |
| `74` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `76` | `trafik.begin();` | Trafik lambasını başlat |
| `77` | `trafik.setBrightness(55);` | Parlaklığı 55/255 olarak ayarla |
| `78` | `durumaGec(DURUM_KIRMIZI);` | Kırmızı ışıkla güvenle başla |
| `80` | `Serial.println(F("Ders 06: Akilli Trafik Lambasi hazir!"));` | Açılış mesajı |
| `81` | `Serial.println(F("Yaya gecisi talebi icin YESIL butona (A0) basin."));` | Kullanım talimatı |
| `82` | `}` | setup() biter |
| `84` | `void loop() {` | Sürekli tekrar eder |
| `85` | `unsigned long simdi = millis();` | Kartın saatini oku |
| `86` | `unsigned long gecenSure = simdi - durumBaslangicMs;` | Bu ışıkta kaç ms geçtiğini bul |
| `88` | `bool hamBasili = (digitalRead(PIN_YAYA_BTN) == LOW);` | Yaya butonuna şu an basılıyor mu? |
| `89` | `if (hamBasili != yayaOncekiHam) {` | Buton durumu değiştiyse... |
| `90` | `yayaOncekiHam = hamBasili;` | ...önceki ham durumu güncelle |
| `91` | `yayaSonDegisimMs = simdi;` | ...debounce saatini sıfırla |
| `92` | `}` | if bloğu biter |
| `93` | `if ((simdi - yayaSonDegisimMs) >= DEBOUNCE_MS && hamBasili != yayaKararli) {` | 25 ms sabit kaldıysa... |
| `94` | `yayaKararli = hamBasili;` | ...yeni kararlı durumu kabul et |
| `95` | `if (yayaKararli && !yayaTalebi) {` | Gerçekten basıldıysa ve henüz talep yoksa... |
| `96` | `yayaTalebi = true;` | ...yaya talebini kaydet! |
| `97` | `tone(PIN_BUZZER, 1200, 80);` | ..."talebin alındı" kısa bip sesi çal |
| `98` | `Serial.println(F(">> Yaya talebi alindi!"));` | Bilgisayara da bildir |
| `99` | `}` | iç if bloğu biter |
| `100` | `}` | debounce if bloğu biter |
| `102` | `switch (durum) {` | Aktif ışık durumuna göre ne yapılacağına karar ver |
| `103` | `case DURUM_KIRMIZI:` | Kırmızı yanıyorsa |
| `104` | `if (yayaTalebi) {` | Yaya geçiyorsa görme engelliler için sesli sinyal ver |
| `105` | `unsigned long bipAralik = (gecenSure > SURE_KIRMIZI - 1500) ? 200 : 600;` | Son 1.5 sn'de hızlı bip! |
| `106` | `if (simdi - sonBipMs >= bipAralik) {` | Bip zamanı geldiyse... |
| `107` | `sonBipMs = simdi;` | ...saati güncelle |
| `108` | `tone(PIN_BUZZER, 900, 80);` | ...80 ms bip sesi çal |
| `109` | `}` | bip if bloğu biter |
| `110` | `}` | yaya if bloğu biter |
| `111` | `if (gecenSure >= SURE_KIRMIZI) durumaGec(DURUM_KIRMIZI_SARI);` | 5 sn dolduysa Kırmızı+Sarıya geç |
| `112` | `break;` | çık |
| `114` | `case DURUM_KIRMIZI_SARI:` | Kırmızı+Sarı yanıyorsa |
| `115` | `if (gecenSure >= SURE_KIRMIZI_SARI) durumaGec(DURUM_YESIL);` | 1.5 sn dolduysa Yeşile geç |
| `116` | `break;` | çık |
| `118` | `case DURUM_YESIL:` | Yeşil yanıyorsa |
| `119` | `if (gecenSure >= (yayaTalebi ? 2000UL : SURE_YESIL)) durumaGec(DURUM_SARI);` | Yaya bekliyorsa 2 sn, yoksa 5 sn sonra Sarıya geç |
| `120` | `break;` | çık |
| `122` | `case DURUM_SARI:` | Sarı yanıyorsa |
| `123` | `if (gecenSure >= SURE_SARI) durumaGec(DURUM_KIRMIZI);` | 2 sn dolduysa Kırmızıya dön |
| `124` | `break;` | çık |
| `125` | `}` | switch bloğu biter |
| `126` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 06: Akilli Trafik Lambasi hazir!
Yaya gecisi talebi icin YESIL butona (A0) basin.
DURUM: KIRMIZI
>> Yaya talebi alindi!
DURUM: KIRMIZI + SARI (HAZIRLAN)
DURUM: YESIL (GEC)
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Trafik lambası sırası ters yanıyorsa `lambalariGuncelle()` içinde indeks `0` ve `2`'yi yer değiştirin.
- Kırmızı/yeşil yer değiştirmişse `NEO_GRB` yerine `NEO_RGB` deneyin.

---

[⬅️ Ders 05](../ders-05-rgb-gozler-ve-rengarenk/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 07 ➡️](../ders-07-sokak-lambasi-ve-dokunmatik/README.md)
