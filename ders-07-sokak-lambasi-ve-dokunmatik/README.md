# Ders 07 — Dokunmatik Bulutcuk ile Sokak Lambası ve PWM Dimmer

## 🎯 Dersin Amacı
**Kapasitif dokunmatik sensör** okuma, **kenar algılama (edge detection)** ile tek dokunuşta durum değiştirme ve **`analogWrite()` PWM** ile LED parlaklığını yumuşakça (`fade`) kontrol etmeyi öğrenmek.

## 🧩 Kullanılan Modüller
- **Dokunmatik Bulutcuk** (kapasitif sensör)
- **Sokak Lambası Bulutcuk** (3× beyaz LED sokak direği)
- **Dahili Mavi LED (`D13`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Dokunmatik Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |

> **Neden Port D (`D5`)?** Port D'nin PWM sinyali `Timer0` ile üretilir; ileride `D2` buzzer (`Timer2`) ekleseniz bile parlaklık ayarı hiç bozulmaz!

## 💡 Çalışma Mantığı
- **PWM (Darbe Genişlik Modülasyonu):** Arduino'nun `analogWrite(pin, 0..255)` fonksiyonu LED'i saniyede yüzlerce kez açıp kapatır. `130` değeri sinyalin yaklaşık `%51`'inin `5 V` olduğu anlamına gelir; insan gözü bunu **orta parlaklık** olarak algılar.
- **Yükselen Kenar Algılama (`simdi && !onceki`):** Parmağınızı sensörde 1 saniye tutarsanız 200 kez kademe atlamasını önler; yalnızca `LOW → HIGH` geçişinde **1 kez** tetiklenir.

## ⚠️ Sık Yapılan Hatalar
- Dokunmatik Bulutcuk üzerindeki metal halkaya ıslak elle veya başka bir metalle temas ettirmek yanlış tetikleme yapabilir.
- `Sokak Lambası` yerine yanlışlıkla `Rengarenk` bağlarsanız PWM çalışmaz (WS2812B veri protokolü bekler).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kademe sayısını 5'e çıkarın (`0, 25, 80, 160, 255`).
2. **Orta:** Uzun dokunmada (2 saniye basılı tutma) lambayı doğrudan kapatan bir özellik ekleyin.
3. **Zor:** Lambanın her kademe değişiminde `D2` buzzer'dan giderek incelen kısa bir onay sesi çaldırın.
