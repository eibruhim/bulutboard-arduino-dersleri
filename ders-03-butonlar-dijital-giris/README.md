# Ders 03 — 4 Yön Butonu ile Dijital Giriş ve Mini Piyano

[⬅️ Ders 02](../ders-02-buzzer-melodi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 04 ➡️](../ders-04-makey-dokunmatik-piyano/README.md)

## 🎯 Dersin Amacı
`INPUT_PULLUP`, `digitalRead()`, `if / else` karar yapıları, **dizi (array)** ile çoklu buton yönetimi ve mekanik butonlarda hayati önem taşıyan **ark önleme (debounce)** tekniğini öğrenmek.

## 🧩 Kullanılan Modüller
- **4× Dahili Buton** (`A0` Yeşil, `A3` Sarı, `A2` Kırmızı, `A1` Mavi)
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**

## 🔌 Bağlantı Tablosu
Harici bağlantı gerekmez!

| Buton | Arduino Pini | Nota |
| --- | --- | --- |
| 🟢 Yeşil | `A0` | `DO4` (262 Hz) |
| 🟡 Sarı | `A3` | `RE4` (294 Hz) |
| 🔴 Kırmızı | `A2` | `MI4` (330 Hz) |
| 🔵 Mavi | `A1` | `SOL4` (392 Hz) |

## 💡 Çalışma Mantığı
1. **Neden `INPUT_PULLUP`?** Boşta duran bir giriş pini anten gibi elektriksel gürültü toplar ve rastgele `0`/`1` döner. `INPUT_PULLUP`, işlemcinin içindeki ~20–50 kΩ direnci **5 V**'a bağlayarak pini güvenle `HIGH` tutar; butona basınca pin `GND`'ye bağlanır ve `LOW` olur.
2. **Neden Debounce (25 ms)?** Mekanik bir butona bir kez bastığınızda metal kontaklar birkaç milisaniye içinde 5–20 kez titreşir. `millis()` tabanlı debounce olmadan tek basış 10 kez sayılabilir!

## ⚠️ Sık Yapılan Hatalar
- `INPUT_PULLUP` kullanırken "basılı = `HIGH`" sanmak (tam tersidir: basılı = `LOW`).
- Debounce için `delay(200)` kullanmak (diğer tuşlara hızlı geçişi hantallaştırır; `millis()` çok daha iyidir).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Notaları `FA4 (349), SOL4 (392), LA4 (440), DO5 (523)` yaparak farklı bir gam elde edin.
2. **Orta:** İki tuşa **aynı anda** basıldığında (ör. Yeşil + Mavi) özel bir `SI4 (494 Hz)` notası çaldırın.
3. **Zor:** Basılan son 4 tuşun sırasını kontrol eden basit bir **"Şifreli Kilit"** (`Yeşil - Kırmızı - Mavi - Sarı` girilince başarı melodisi çalsın!) yapın.

## 🔍 Kodun Adım Adım Açıklaması

- `BTN_PINLER[4]` / `NOTALAR[4]`: 4 butonu tek bir `for` döngüsüyle yönetmeyi sağlar.
- `DEBOUNCE_MS = 25`: Ham buton okuması değiştikten sonra **25 ms** kararlı kalmasını bekleyerek mekanik arkı eler.
- `toplamBasma`: Gerçek basış sayısını (arklardan arındırılmış!) Seri Monitör'e yazar.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-03-butonlar-dijital-giris.ino](ders-03-butonlar-dijital-giris.ino)

```cpp
/**
 * Ders 03 — 4 Yön Butonu ile Dijital Giriş, Debounce ve Mini Piyano
 *
 * Renkli 4 butona basınca Do, Re, Mi, Sol notalarını çalar
 * ve titrek düğme arkını (debounce) temizleyerek gerçek basış sayısını sayar.
 */

constexpr uint8_t PIN_BUZZER  = 2; // Buzzer'ın bağlı olduğu pin (2)
constexpr uint8_t PIN_LED     = 13; // Mavi LED'in bağlı olduğu pin (13)

constexpr uint8_t BTN_PINLER[4]  = {A0, A3, A2, A1}; // 4 butonun pinleri: Yeşil, Sarı, Kırmızı, Mavi
constexpr uint16_t NOTALAR[4]    = {262, 294, 330, 392}; // Her butona düşen nota: Do, Re, Mi, Sol
const char* const BTN_ISIM[4]    = {"YESIL (DO)", "SARI (RE)", "KIRMIZI (MI)", "MAVI (SOL)"}; // Ekranda yazacak isimler

constexpr bool BASILI_SEVIYE = LOW; // INPUT_PULLUP kullandığımız için butona basınca pin LOW (0) olur

bool sonDurum[4]              = {false, false, false, false}; // Her butonun bir önceki anlık okuması
bool kararliDurum[4]          = {false, false, false, false}; // Titremesi temizlenmiş gerçek (kararlı) durumu
unsigned long sonDegisimMs[4] = {0, 0, 0, 0}; // Her butonun en son ne zaman değiştiğini tutan saatler
constexpr unsigned long DEBOUNCE_MS = 25; // Düğme 25 ms sabit kalırsa "gerçekten basıldı" say

unsigned long toplamBasma = 0; // Toplam kaç kez butona basıldığını sayan kutu

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_LED, OUTPUT); // Mavi LED'i çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  for (int i = 0; i < 4; i++) { // 0, 1, 2, 3 -> 4 buton için tek tek dön
    pinMode(BTN_PINLER[i], INPUT_PULLUP); // Her butonu iç yay dirençli giriş olarak ayarla
  } // for döngüsü biter

  Serial.println(F("Ders 03: 4 Butonlu Mini Piyano hazir!")); // Açılış mesajını yaz
  Serial.println(F("Yesil=DO, Sari=RE, Kirmizi=MI, Mavi=SOL")); // Hangi rengin hangi nota olduğunu göster
} // setup() biter

void loop() { // Sürekli tekrar eder
  int calanIndeks = -1; // Şu an hiçbir tuş çalmıyorsa -1 olarak tut
  unsigned long simdi = millis(); // Kartın kol saatinden şu anki milisaniyeyi oku

  for (int i = 0; i < 4; i++) { // 4 butonun hepsini sırayla kontrol et
    bool anlikBasili = (digitalRead(BTN_PINLER[i]) == BASILI_SEVIYE); // Bu buton şu an basılı mı? (true/false)

    if (anlikBasili != sonDurum[i]) { // Butonun okuması bir öncekinden farklıysa (titredi veya basıldı)...
      sonDegisimMs[i] = simdi; // ...kronometreyi sıfırla (25 ms yeniden başlasın)
      sonDurum[i] = anlikBasili; // ...yeni anlık durumu hafızaya yaz
    } // if bloğu biter

    if ((simdi - sonDegisimMs[i]) >= DEBOUNCE_MS && anlikBasili != kararliDurum[i]) { // 25 ms sabit kaldıysa ve durum gerçekten değiştiyse...
      kararliDurum[i] = anlikBasili; // ...yeni kararlı durumu kabul et!

      if (kararliDurum[i]) { // Eğer bu değişim "bırakma" değil "basma" ise...
        toplamBasma++; // ...toplam basış sayısını 1 artır
        Serial.print(F("Basildi: ")); // "Basildi: " yaz
        Serial.print(BTN_ISIM[i]); // Hangi renk butona basıldığını yaz
        Serial.print(F(" | Toplam: ")); // " | Toplam: " yaz
        Serial.println(toplamBasma); // Güncel sayacı yazıp alt satıra geç
      } // iç if bloğu biter
    } // debounce if bloğu biter

    if (kararliDurum[i]) { // Eğer bu buton şu an basılı tutuluyorsa...
      calanIndeks = i; // ...çalacak notanın sırasını kaydet
    } // if bloğu biter
  } // 4 butonluk for döngüsü biter

  if (calanIndeks >= 0) { // En az bir tuşa basılıyorsa...
    tone(PIN_BUZZER, NOTALAR[calanIndeks]); // ...o tuşun notasını çal
    digitalWrite(PIN_LED, HIGH); // ...Mavi LED'i yak!
  } else { // Hiçbir tuşa basılmıyorsa...
    noTone(PIN_BUZZER); // ...buzzer'ı sustur
    digitalWrite(PIN_LED, LOW); // ...Mavi LED'i söndür
  } // if/else bloğu biter
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `52` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `constexpr uint8_t PIN_BUZZER  = 2;` | Buzzer'ın bağlı olduğu pin (2) |
| `9` | `constexpr uint8_t PIN_LED     = 13;` | Mavi LED'in bağlı olduğu pin (13) |
| `11` | `constexpr uint8_t BTN_PINLER[4]  = {A0, A3, A2, A1};` | 4 butonun pinleri: Yeşil, Sarı, Kırmızı, Mavi |
| `12` | `constexpr uint16_t NOTALAR[4]    = {262, 294, 330, 392};` | Her butona düşen nota: Do, Re, Mi, Sol |
| `13` | `const char* const BTN_ISIM[4]    = {"YESIL (DO)", "SARI (RE)", "KIRMIZI (MI)", "MAVI (SOL)"};` | Ekranda yazacak isimler |
| `15` | `constexpr bool BASILI_SEVIYE = LOW;` | INPUT_PULLUP kullandığımız için butona basınca pin LOW (0) olur |
| `17` | `bool sonDurum[4]              = {false, false, false, false};` | Her butonun bir önceki anlık okuması |
| `18` | `bool kararliDurum[4]          = {false, false, false, false};` | Titremesi temizlenmiş gerçek (kararlı) durumu |
| `19` | `unsigned long sonDegisimMs[4] = {0, 0, 0, 0};` | Her butonun en son ne zaman değiştiğini tutan saatler |
| `20` | `constexpr unsigned long DEBOUNCE_MS = 25;` | Düğme 25 ms sabit kalırsa "gerçekten basıldı" say |
| `22` | `unsigned long toplamBasma = 0;` | Toplam kaç kez butona basıldığını sayan kutu |
| `24` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `25` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `26` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED'i çıkış yap |
| `27` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `29` | `for (int i = 0; i < 4; i++) {` | 0, 1, 2, 3 -> 4 buton için tek tek dön |
| `30` | `pinMode(BTN_PINLER[i], INPUT_PULLUP);` | Her butonu iç yay dirençli giriş olarak ayarla |
| `31` | `}` | for döngüsü biter |
| `33` | `Serial.println(F("Ders 03: 4 Butonlu Mini Piyano hazir!"));` | Açılış mesajını yaz |
| `34` | `Serial.println(F("Yesil=DO, Sari=RE, Kirmizi=MI, Mavi=SOL"));` | Hangi rengin hangi nota olduğunu göster |
| `35` | `}` | setup() biter |
| `37` | `void loop() {` | Sürekli tekrar eder |
| `38` | `int calanIndeks = -1;` | Şu an hiçbir tuş çalmıyorsa -1 olarak tut |
| `39` | `unsigned long simdi = millis();` | Kartın kol saatinden şu anki milisaniyeyi oku |
| `41` | `for (int i = 0; i < 4; i++) {` | 4 butonun hepsini sırayla kontrol et |
| `42` | `bool anlikBasili = (digitalRead(BTN_PINLER[i]) == BASILI_SEVIYE);` | Bu buton şu an basılı mı? (true/false) |
| `44` | `if (anlikBasili != sonDurum[i]) {` | Butonun okuması bir öncekinden farklıysa (titredi veya basıldı)... |
| `45` | `sonDegisimMs[i] = simdi;` | ...kronometreyi sıfırla (25 ms yeniden başlasın) |
| `46` | `sonDurum[i] = anlikBasili;` | ...yeni anlık durumu hafızaya yaz |
| `47` | `}` | if bloğu biter |
| `49` | `if ((simdi - sonDegisimMs[i]) >= DEBOUNCE_MS && anlikBasili != kararliDurum[i]) {` | 25 ms sabit kaldıysa ve durum gerçekten değiştiyse... |
| `50` | `kararliDurum[i] = anlikBasili;` | ...yeni kararlı durumu kabul et! |
| `52` | `if (kararliDurum[i]) {` | Eğer bu değişim "bırakma" değil "basma" ise... |
| `53` | `toplamBasma++;` | ...toplam basış sayısını 1 artır |
| `54` | `Serial.print(F("Basildi: "));` | "Basildi: " yaz |
| `55` | `Serial.print(BTN_ISIM[i]);` | Hangi renk butona basıldığını yaz |
| `56` | `Serial.print(F(" \| Toplam: "));` | " \| Toplam: " yaz |
| `57` | `Serial.println(toplamBasma);` | Güncel sayacı yazıp alt satıra geç |
| `58` | `}` | iç if bloğu biter |
| `59` | `}` | debounce if bloğu biter |
| `61` | `if (kararliDurum[i]) {` | Eğer bu buton şu an basılı tutuluyorsa... |
| `62` | `calanIndeks = i;` | ...çalacak notanın sırasını kaydet |
| `63` | `}` | if bloğu biter |
| `64` | `}` | 4 butonluk for döngüsü biter |
| `66` | `if (calanIndeks >= 0) {` | En az bir tuşa basılıyorsa... |
| `67` | `tone(PIN_BUZZER, NOTALAR[calanIndeks]);` | ...o tuşun notasını çal |
| `68` | `digitalWrite(PIN_LED, HIGH);` | ...Mavi LED'i yak! |
| `69` | `} else {` | Hiçbir tuşa basılmıyorsa... |
| `70` | `noTone(PIN_BUZZER);` | ...buzzer'ı sustur |
| `71` | `digitalWrite(PIN_LED, LOW);` | ...Mavi LED'i söndür |
| `72` | `}` | if/else bloğu biter |
| `73` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 03: 4 Butonlu Mini Piyano hazir!
Yesil=DO, Sari=RE, Kirmizi=MI, Mavi=SOL
Basildi: YESIL (DO) | Toplam: 1
Basildi: KIRMIZI (MI) | Toplam: 2
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Kartınızdaki butonlar basılıyken `HIGH` dönüyorsa `BASILI_SEVIYE` sabitini `HIGH` yapın.
- İki tuşa aynı anda basılırsa dizide daha yüksek indeksli olan nota çalar.

---

[⬅️ Ders 02](../ders-02-buzzer-melodi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 04 ➡️](../ders-04-makey-dokunmatik-piyano/README.md)
