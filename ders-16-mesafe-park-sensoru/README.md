# Ders 16 — Mesafe Bulutcuk (HC-SR04) ile Akıllı Park Sensörü

## 🎯 Dersin Amacı
**HC-SR04 ultrasonik mesafe sensörünün** ses hızı fiziğini, `pulseIn()` **zaman aşımı (timeout)** kullanımını ve **medyan filtresi** ile hatalı ölçümleri temizlemeyi öğrenmek.

## 🧩 Kullanılan Modüller
- **Mesafe Bulutcuk (HC-SR04)**
- **Trafik Lambası Bulutcuk** (3× adreslenebilir LED)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Dahili Buzzer (`D2`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pinleri |
| --- | --- | --- |
| **Mesafe Bulutcuk (HC-SR04)** | **Port C (Kırmızı)** | **`TRIG = A4`, `ECHO = A5`** |
| **Trafik Lambası Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
1. `TRIG` pinine **10 µs** darbe gönderilir; sensör 40 kHz ultrasonik ses dalgası yayar.
2. Dalga bir engele çarpıp geri döndüğünde `ECHO` pininden gidiş-dönüş süresi (`µs`) okunur.
3. `mesafe_cm = sure_us × 0.0343 / 2` (havada ses hızı ≈ 343 m/s).
4. **Neden Medyan Filtresi?** Ortalama filtresi tek bir `999 cm` gürültü okumasından çok etkilenir; 3 ölçümün **ortancası (medyan)** sıçramaları tamamen yok eder!

## ⚠️ Sık Yapılan Hatalar
- **Hep `---` veya `0 cm`:** `TRIG` ve `ECHO` pinlerini koda `A5 ↔ A4` yer değiştirerek deneyin.
- Yumuşak kumaş/yün gibi yüzeyler ses dalgalarını soğurur; test için elinizi veya düz bir kitabı kullanın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Park uyarı mesafelerini (`10, 20, 40 cm`) kendi garaj maketinize göre yeniden ayarlayın.
2. **Orta:** Mesafe `15 cm`'den küçük olduğunda ekrana büyük harflerle ters renk **`DUR!`** uyarı kutusu çizin.
3. **Zor:** Ders 17'den sonra **SG90 Servo Motor** ekleyip araç `20 cm`'ye yaklaşınca otomatik açılan otopark bariyeri yapın!
