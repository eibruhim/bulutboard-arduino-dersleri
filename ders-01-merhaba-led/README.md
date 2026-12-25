# Ders 01 — Merhaba Dünya: Mavi LED ve Zamanlama

[⬅️ Ders 00](../00-donanim-testi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 02 ➡️](../ders-02-buzzer-melodi/README.md)

## 🎯 Dersin Amacı
İlk Arduino programınızı yazarak `setup()` / `loop()` yapısını, dijital çıkışı (`pinMode`, `digitalWrite`), `delay()` ile zamanlamayı ve kodunuzu düzenli hale getiren **fonksiyon** kavramını öğrenmek.

## 🧩 Kullanılan Modüller
- **Bulut Board Ana Kart** — Dahili **Mavi LED (`D13`)**
- USB kablo

## 🔌 Bağlantı Tablosu
Harici bağlantı gerekmez!

| Bileşen | Arduino Pini | PCB Etiketi |
| --- | --- | --- |
| Mavi LED | `D13` | `LED 13` |

## 💡 Çalışma Mantığı
- Arduino programları iki ana fonksiyondan oluşur:
  - `setup()`: Kart açıldığında **yalnızca 1 kez** çalışır (pin ayarları, `Serial.begin`).
  - `loop()`: Kart açık olduğu sürece **sonsuz döngüde** tekrar eder.
- `digitalWrite(13, HIGH)` pine **5 V** göndererek LED'i yakar; `LOW` ise **0 V** vererek söndürür.
- Mors alfabesinde **`S`** = 3 nokta (`. . .`), **`O`** = 3 çizgi (`- - -`). Çizgi süresi nokta süresinin 3 katıdır.

## ⚠️ Sık Yapılan Hatalar
- `pinMode(13, OUTPUT)` satırını unutmak (LED çok sönük yanar).
- `delay()` biriminin **saniye değil milisaniye** olduğunu unutmak (`1000` = 1 saniye).
- Satır sonundaki noktalı virgülü (`;`) unutmak.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `NOKTA_MS` değerini `100` ve `400` yaparak sinyalin hızını değiştirin.
2. **Orta:** Kalp atışı efekti yapan yeni bir `kalpAtisi()` fonksiyonu yazın (kısa yan-sön, kısa yan-sön, uzun bekleme).
3. **Zor:** Kendi adınızın baş harflerini Mors alfabesine çevirip `harf...()` fonksiyonlarıyla sırayla ışık olarak gönderin.

## 🔍 Kodun Adım Adım Açıklaması

- `sinyalVer(sureMs)`: Verilen süre boyunca `D13`'ü `HIGH` yapar, ardından işaret arası boşluk (`NOKTA_MS`) kadar `LOW` tutar.
- `harfS()` ve `harfO()`: Aynı kodu tekrar yazmak yerine `for` döngüsüyle 3 nokta ve 3 çizgi üretir.
- `loop()`: `S -> O -> S` sırasıyla gönderip `1800 ms` bekler ve başa döner.

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-01-merhaba-led.ino](ders-01-merhaba-led.ino)

```cpp
/**
 * Ders 01 — Merhaba Dünya: Mavi LED ve Zamanlama (Mors SOS)
 *
 * Dahili Mavi LED'i (D13) yakıp söndürerek uluslararası
 * yardım işareti olan SOS (. . .  - - -  . . .) gönderir!
 */

constexpr uint8_t PIN_MAVI_LED = 13; // Kart üzerindeki Mavi LED'in pin numarası (13)

constexpr int NOKTA_MS       = 200; // Kısa ışık (nokta '.') ne kadar yanacak? 200 milisaniye
constexpr int CIZGI_MS       = 600; // Uzun ışık (çizgi '-') 3 kat uzun: 600 milisaniye
constexpr int HARF_ARASI_MS  = 600; // Bir harften diğerine geçerken beklenecek süre
constexpr int KELIME_ARASI_MS = 1800; // SOS bitince baştan başlamadan önce 1.8 saniye dinlen

void sinyalVer(int sureMs) { // LED'i verilen süre kadar yakıp söndüren kendi komutumuz (fonksiyon)
  digitalWrite(PIN_MAVI_LED, HIGH); // 13. pine 5V gönder -> Mavi LED YANAR!
  delay(sureMs); // İstenen süre (nokta=200 ms, çizgi=600 ms) boyunca açık tut
  digitalWrite(PIN_MAVI_LED, LOW); // 13. pini 0V yap -> Mavi LED SÖNER!
  delay(NOKTA_MS); // Aynı harfteki iki işaret arasında kısa bir nefes boşluğu bırak
} // sinyalVer() fonksiyonu burada biter

void harfS() { // Mors alfabesinde "S" harfi (3 kısa nokta) yollayan fonksiyon
  for (int i = 0; i < 3; i++) { // 3 kere dönen sayıcı: i önce 0, sonra 1, sonra 2 olur
    sinyalVer(NOKTA_MS); // Her dönüşte 1 kısa nokta ışığı gönder
  } // for döngüsü biter
} // harfS() fonksiyonu burada biter

void harfO() { // Mors alfabesinde "O" harfi (3 uzun çizgi) yollayan fonksiyon
  for (int i = 0; i < 3; i++) { // 3 kere dönen sayıcı
    sinyalVer(CIZGI_MS); // Her dönüşte 1 uzun çizgi ışığı gönder
  } // for döngüsü biter
} // harfO() fonksiyonu burada biter

void setup() { // Kart açıldığında yalnızca 1 kere çalışan hazırlık bölümü
  pinMode(PIN_MAVI_LED, OUTPUT); // 13. pini dışarıya elektrik verecek (çıkış) olarak ayarla

  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  Serial.println(F("Ders 01: Mavi LED (D13) - Mors SOS basladi!")); // Seri Monitör'e başlangıç mesajı yaz
} // setup() burada biter

void loop() { // Kart açıkken sonsuza kadar tekrar eden ana bölüm
  Serial.println(F("S (. . .)")); // Ekranda hangi harfi gönderdiğimizi göster: S
  harfS(); // LED ile 3 kısa nokta gönder (S)
  delay(HARF_ARASI_MS); // Sonraki harfe geçmeden önce kısa bir boşluk bırak

  Serial.println(F("O (- - -)")); // Ekranda hangi harfi gönderdiğimizi göster: O
  harfO(); // LED ile 3 uzun çizgi gönder (O)
  delay(HARF_ARASI_MS); // Sonraki harfe geçmeden önce kısa bir boşluk bırak

  Serial.println(F("S (. . .)")); // Ekranda hangi harfi gönderdiğimizi göster: S
  harfS(); // LED ile 3 kısa nokta daha gönder (S)

  Serial.println(F("--- Bekleniyor ---")); // SOS tamamlandı, bekleme başladığını yaz
  delay(KELIME_ARASI_MS); // Bir sonraki SOS için 1.8 saniye bekle
} // loop() biter ve hemen yeniden başlar
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `38` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `constexpr uint8_t PIN_MAVI_LED = 13;` | Kart üzerindeki Mavi LED'in pin numarası (13) |
| `10` | `constexpr int NOKTA_MS       = 200;` | Kısa ışık (nokta '.') ne kadar yanacak? 200 milisaniye |
| `11` | `constexpr int CIZGI_MS       = 600;` | Uzun ışık (çizgi '-') 3 kat uzun: 600 milisaniye |
| `12` | `constexpr int HARF_ARASI_MS  = 600;` | Bir harften diğerine geçerken beklenecek süre |
| `13` | `constexpr int KELIME_ARASI_MS = 1800;` | SOS bitince baştan başlamadan önce 1.8 saniye dinlen |
| `15` | `void sinyalVer(int sureMs) {` | LED'i verilen süre kadar yakıp söndüren kendi komutumuz (fonksiyon) |
| `16` | `digitalWrite(PIN_MAVI_LED, HIGH);` | 13. pine 5V gönder -> Mavi LED YANAR! |
| `17` | `delay(sureMs);` | İstenen süre (nokta=200 ms, çizgi=600 ms) boyunca açık tut |
| `18` | `digitalWrite(PIN_MAVI_LED, LOW);` | 13. pini 0V yap -> Mavi LED SÖNER! |
| `19` | `delay(NOKTA_MS);` | Aynı harfteki iki işaret arasında kısa bir nefes boşluğu bırak |
| `20` | `}` | sinyalVer() fonksiyonu burada biter |
| `22` | `void harfS() {` | Mors alfabesinde "S" harfi (3 kısa nokta) yollayan fonksiyon |
| `23` | `for (int i = 0; i < 3; i++) {` | 3 kere dönen sayıcı: i önce 0, sonra 1, sonra 2 olur |
| `24` | `sinyalVer(NOKTA_MS);` | Her dönüşte 1 kısa nokta ışığı gönder |
| `25` | `}` | for döngüsü biter |
| `26` | `}` | harfS() fonksiyonu burada biter |
| `28` | `void harfO() {` | Mors alfabesinde "O" harfi (3 uzun çizgi) yollayan fonksiyon |
| `29` | `for (int i = 0; i < 3; i++) {` | 3 kere dönen sayıcı |
| `30` | `sinyalVer(CIZGI_MS);` | Her dönüşte 1 uzun çizgi ışığı gönder |
| `31` | `}` | for döngüsü biter |
| `32` | `}` | harfO() fonksiyonu burada biter |
| `34` | `void setup() {` | Kart açıldığında yalnızca 1 kere çalışan hazırlık bölümü |
| `35` | `pinMode(PIN_MAVI_LED, OUTPUT);` | 13. pini dışarıya elektrik verecek (çıkış) olarak ayarla |
| `37` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `38` | `Serial.println(F("Ders 01: Mavi LED (D13) - Mors SOS basladi!"));` | Seri Monitör'e başlangıç mesajı yaz |
| `39` | `}` | setup() burada biter |
| `41` | `void loop() {` | Kart açıkken sonsuza kadar tekrar eden ana bölüm |
| `42` | `Serial.println(F("S (. . .)"));` | Ekranda hangi harfi gönderdiğimizi göster: S |
| `43` | `harfS();` | LED ile 3 kısa nokta gönder (S) |
| `44` | `delay(HARF_ARASI_MS);` | Sonraki harfe geçmeden önce kısa bir boşluk bırak |
| `46` | `Serial.println(F("O (- - -)"));` | Ekranda hangi harfi gönderdiğimizi göster: O |
| `47` | `harfO();` | LED ile 3 uzun çizgi gönder (O) |
| `48` | `delay(HARF_ARASI_MS);` | Sonraki harfe geçmeden önce kısa bir boşluk bırak |
| `50` | `Serial.println(F("S (. . .)"));` | Ekranda hangi harfi gönderdiğimizi göster: S |
| `51` | `harfS();` | LED ile 3 kısa nokta daha gönder (S) |
| `53` | `Serial.println(F("--- Bekleniyor ---"));` | SOS tamamlandı, bekleme başladığını yaz |
| `54` | `delay(KELIME_ARASI_MS);` | Bir sonraki SOS için 1.8 saniye bekle |
| `55` | `}` | loop() biter ve hemen yeniden başlar |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 01: Mavi LED (D13) - Mors SOS basladi!
S (. . .)
O (- - -)
S (. . .)
--- Bekleniyor ---
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- LED çok hızlı/yavaş yanıyorsa yalnızca `NOKTA_MS` sabitini değiştirin; `CIZGI_MS` için oranı `3×` korumaya dikkat edin.
- Daha gelişmiş mesaj göndermek için [Ekstra 01: Mors Mesaj Gönderici](../ekstra-projeler/01-mors-mesaj-gonderici/README.md) projesine bakın!

---

[⬅️ Ders 00](../00-donanim-testi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 02 ➡️](../ders-02-buzzer-melodi/README.md)
