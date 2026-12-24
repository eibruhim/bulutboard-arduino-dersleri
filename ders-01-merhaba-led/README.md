# Ders 01 — Merhaba Dünya: Mavi LED ve Zamanlama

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
