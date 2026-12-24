# Ders 08 — Potansiyometre ile Işık, Renk ve Ses Kontrolü

## 🎯 Dersin Amacı
**10-bit ADC (`analogRead`, 0–1023)**, voltaj dönüşümü, `map()` / `constrain()` fonksiyonları ve **Serial Plotter (Seri Çizici)** kullanımını öğrenmek.

## 🧩 Kullanılan Modüller
- **Potansiyometre Bulutcuk (`POT`)**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Yeşil Buton (`A0`)** ve **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **POT Bulutcuk** | **Port B (Mavi)** | `A6` *(Yalnızca analogRead!)* |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- ATmega328P üzerindeki analog-dijital dönüştürücü (ADC) **10 bitliktir**: `0 V → 0`, `2.5 V → 512`, `5 V → 1023`.
- **`map(ham, 0, 1023, 0, 255)`** ifadesi bu aralığı doğrudan PWM çıkışına orantılar.
- Arduino IDE'de **Araçlar → Seri Çizici (Serial Plotter)** penceresini açıp potansiyometreyi çevirdiğinizde canlı grafiği izleyebilirsiniz!

> **⚠️ Altın Kural (`A6` / `A7`):** Port B (`A6`) ve Port D (`A7`) pinleri ATmega328P'de **yalnızca analog giriş** destekler. `digitalRead(A6)` veya `pinMode(A6, OUTPUT)` çalışmaz.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Rengarenk halkanın `setPixelColor` rengini sabit yapıp sadece parlaklığını potansiyometreyle ayarlayın.
2. **Orta:** Potansiyometrenin `0–255`, `256–511`, `512–767`, `768–1023` bölgelerine göre halkadaki 1, 2, 3 veya 4 LED'i yakarak **LED seviye göstergesi** yapın.
3. **Zor:** 256 yerine `map(ham, 0, 1023, 255, 0)` kullanarak ters yönlü çalışan bir dimmer hazırlayın.
