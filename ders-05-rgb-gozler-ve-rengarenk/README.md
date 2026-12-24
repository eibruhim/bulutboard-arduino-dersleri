# Ders 05 — Adreslenebilir RGB LED'ler: Robot Gözleri ve Rengarenk Halka

## 🎯 Dersin Amacı
**WS2812B (NeoPixel)** adreslenebilir LED'lerin tek kablo üzerinden nasıl yüzlerce renk ürettiğini, **RGB / HSV renk modelini** ve `millis()` ile **akıcı, bloklamasız animasyon** yazmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Robot Gözleri** (2× WS2812B RGB LED — dahili, `D13`)
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **4× Dahili Buton** (`A0–A3`)
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| Robot Gözleri (2 LED) | Dahili | `D13` |
| **Rengarenk Bulutcuk** (4 LED) | **Port E (Mor)** | `D6` |
| Mod Butonları | Dahili | `A0` Gökkuşağı · `A3` Polis · `A2` Nefes · `A1` Kapat |

## 💡 Çalışma Mantığı
- Klasik bir RGB LED için 3 ayrı pin gerekir. **WS2812B (NeoPixel)** LED'lerin her birinin içinde minik bir sürücü çip bulunur; bu sayede **tek bir dijital pinle** her LED'e bağımsız `(R, G, B)` değeri (0–255) gönderilir!
- **`ColorHSV(ton)`** tek bir açı değeriyle (`0–65535`) gökkuşağının tüm renklerini pürüzsüz gezmeyi sağlar.
- **`gamma32()`** insan gözünün ışık hassasiyetini dengeleyerek geçişleri daha doğal yapar.

> **ℹ️ D13 Notu:** Robot gözleri `D13` pinini mavi LED ile paylaşır. Veri gönderilirken mavi LED'in hafifçe yanıp sönmesi tamamen normaldir.

## ⚠️ Sık Yapılan Hatalar
- `setBrightness(255)` ile tüm LED'leri beyaz yakmak USB portundan fazla akım çeker; eğitim projelerinde **`30–60`** arası parlaklık hem göz sağlığı hem USB güvenliği için idealdir.
- `setPixelColor()` sonrasında **`show()`** çağırmayı unutmak (değişiklik ekrana/LED'e yansımaz).
- Renkler ters görünürse (kırmızı yerine yeşil) `NEO_GRB` yerine `NEO_RGB` deneyin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `halka` üzerindeki 4 LED'i sırayla dönen tek bir beyaz nokta ("kara şimşek / yükleniyor" halkası) yapın.
2. **Orta:** Sol gözü sıcak (turuncu), sağ gözü soğuk (turkuaz) yapıp butonla göz renklerini değiştirin.
3. **Zor:** Ders 04'teki Makey pad'leriyle birleştirip her meyveye dokunduğunuzda Rengarenk halkada farklı bir renk patlaması oluşturun!
