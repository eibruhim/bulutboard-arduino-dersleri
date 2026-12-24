# Ders 12 — Sıvı Algılayıcı Bulutcuk ile Su Seviyesi ve Taşma Alarmı

## 🎯 Dersin Amacı
**Port D (`A7`) analog girişini** kullanmayı, paralel bakır izli **sıvı seviye sensörünü** kalibre etmeyi ve **çok kademeli görsel + işitsel alarm** arayüzü geliştirmeyi öğrenmek.

## 🧩 Kullanılan Modüller
- **Sıvı Algılayıcı Bulutcuk**
- **Trafik Lambası Bulutcuk** (3× adreslenebilir LED)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Dahili Buzzer (`D2`)**
- **2× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Sıvı Algılayıcı Bulutcuk** | **Port D (Sarı)** | `A7` *(Yalnızca analogRead!)* |
| **Trafik Lambası Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Sensörün alt yüzeyinde iç içe geçmiş paralel iletken şeritler bulunur.
- Su şeritlerin ne kadar yükseğine çıkarsa şeritler arasındaki iletkenlik o kadar artar ve `A7` pininden okunan ADC değeri yükselir (`kuru ≈ 0`, `tam daldırılı ≈ 500–700`).
- Nokia 5110 ekranda `dolulukH = map(yuzde, 0, 100, 0, 30)` ile deponun içi **aşağıdan yukarıya doğru** dolar!

> **⚠️ Güvenlik Notu:** Sensörün **yalnızca çizgili alt bölümünü** suya batırın! Üstteki soket ve elektronik parçaları kesinlikle ıslatmayın. Deney sonrası sensörü kurulayın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `TASMA!` alarmını `%85` yerine `%70` seviyesine çekin.
2. **Orta:** Su `%5`'in altına düştüğünde ("DEPODA SU KALMADI") farklı ve yavaş bir uyarı sesi ekleyin.
3. **Zor:** Saf su ve tuzlu su arasındaki ADC farkını ölçüp neden tuzlu suyun daha yüksek okuma verdiğini `README` notlarınıza ekleyin!
