# Ders 10 — Sıcaklık Bulutcuk (LM35) ile Dijital Termometre

## 🎯 Dersin Amacı
**LM35** hassas analog sıcaklık sensörünün formülünü, **32 örneklemelik ortalama (oversampling)** ile gürültü azaltmayı ve **Nokia 5110 Grafik LCD** ekranı `Adafruit_GFX` + `Adafruit_PCD8544` ile ilk kez kullanmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Sıcaklık Bulutcuk (LM35)**
- **Nokia 5110 Grafik LCD** (dahili, `D8–D12`)
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Dahili Buzzer (`D2`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Sıcaklık Bulutcuk (LM35)** | **Port B (Mavi)** | `A6` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |
| Nokia 5110 LCD | Dahili | `8=CLK, 9=DIN, 10=DC, 12=CE, 11=RST` |

## 💡 Çalışma Mantığı
- **LM35** her **1 °C** artışta çıkış voltajını **10 mV** artırır: `0 °C = 0 mV`, `25 °C = 250 mV`, `35 °C = 350 mV`.
- Arduino `5000 mV / 1024 ≈ 4.88 mV` çözünürlükle okur:
  ```cpp
  voltajMv = (adc * 5000.0) / 1024.0;
  sicaklikC = voltajMv / 10.0;
  ```
- **İleri İpucu:** Tek bir sensör kullanıyorsanız `analogReference(INTERNAL)` (`1.1 V` referans) 4.5× daha yüksek hassasiyet verir; ancak aynı anda 5 V çıkışlı başka bir analog sensör (`POT`/`LDR`/`Toprak`) takılıysa `DEFAULT` (5 V) kullanılmalıdır!

## ⚠️ Sık Yapılan Hatalar
- Ekran boş çıkarsa `Adafruit_PCD8544(8, 9, 10, 12, 11)` sırasını ve `setContrast(55)` değerini kontrol edin.
- Sensörün gövdesine parmağınızla dokunduğunuzda sıcaklığın yavaşça yükselip `32 °C` alarmını tetiklediğini göreceksiniz!

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Fahrenheit (°F) dönüşümünü ekleyin: `F = C * 1.8 + 32`.
2. **Orta:** **Mavi Buton (`A1`)**'a basıldığında `minSicaklik` ve `maxSicaklik` kayıtları sıfırlansın.
3. **Zor:** Son 80 ölçümü saklayan ve ekranın alt yarısında canlı sıcaklık grafiği çizen mini bir veri kaydedici (data logger) yapın.
