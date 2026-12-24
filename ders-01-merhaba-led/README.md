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

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-01-merhaba-led.ino](ders-01-merhaba-led.ino)

```cpp
/**
 * Ders 01 — Merhaba Dünya: Mavi LED ve Zamanlama (Mors SOS)
 *
 * Dahili Mavi LED'i (D13) önce klasik Blink (yan-sön) gibi yakıp söndürür,
 * ardından uluslararası yardım çağrısı olan SOS (. . .  - - -  . . .)
 * Mors kodunu ışıkla gönderir.
 *
 * Donanım: Yalnızca Bulut Board ana kart (harici modül gerekmez).
 * Pin:     D13 (PCB baskısı: "LED 13")
 */

constexpr uint8_t PIN_MAVI_LED = 13;

// Mors zamanlama birimi (milisaniye)
constexpr int NOKTA_MS       = 200; // Kısa sinyal (.)
constexpr int CIZGI_MS       = 600; // Uzun sinyal (-)  -> 3 x NOKTA
constexpr int HARF_ARASI_MS  = 600; // Harfler arası bekleme
constexpr int KELIME_ARASI_MS = 1800; // SOS tekrarı öncesi bekleme

// Yardımcı fonksiyon: Belirtilen süre boyunca LED'i yakıp söndürür
void sinyalVer(int sureMs) {
  digitalWrite(PIN_MAVI_LED, HIGH);
  delay(sureMs);
  digitalWrite(PIN_MAVI_LED, LOW);
  delay(NOKTA_MS); // Aynı harfteki işaretler arası boşluk
}

void harfS() {
  for (int i = 0; i < 3; i++) {
    sinyalVer(NOKTA_MS);
  }
}

void harfO() {
  for (int i = 0; i < 3; i++) {
    sinyalVer(CIZGI_MS);
  }
}

void setup() {
  // D13 pinini çıkış olarak ayarla
  pinMode(PIN_MAVI_LED, OUTPUT);

  // Seri monitörden hangi harfin gönderildiğini izleyelim
  Serial.begin(9600);
  Serial.println(F("Ders 01: Mavi LED (D13) - Mors SOS basladi!"));
}

void loop() {
  Serial.println(F("S (. . .)"));
  harfS();
  delay(HARF_ARASI_MS);

  Serial.println(F("O (- - -)"));
  harfO();
  delay(HARF_ARASI_MS);

  Serial.println(F("S (. . .)"));
  harfS();

  Serial.println(F("--- Bekleniyor ---"));
  delay(KELIME_ARASI_MS);
}
```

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
