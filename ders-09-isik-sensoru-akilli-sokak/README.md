# Ders 09 — Işık Bulutcuk (LDR) ile Otomatik Akıllı Sokak Lambası

## 🎯 Dersin Amacı
**LDR (Işık Bağımlı Direnç)** sensörünü okumayı, **histerezis (Schmitt Trigger)** ile kararsız eşik geçişlerini önlemeyi ve ters orantılı PWM aydınlatma kontrolünü öğrenmek.

## 🧩 Kullanılan Modüller
- **Işık Bulutcuk (LDR)**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Işık Bulutcuk (LDR)** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı: Neden Histerezis?
Tek bir eşik (`450`) kullansaydık akşam üzeri ışık `449 ↔ 451` oynadığında sokak lambası **sürekli açılıp kapanarak titrerdi**.
- Çift eşik (`ESIK_KARANLIK = 380`, `ESIK_AYDINLIK = 520`) arasında bir **ölü bant (140 birim)** bırakarak lambanın kararlı çalışmasını sağlarız!

## ⚠️ Sık Yapılan Hatalar
- Sensörün üzerini kapattığınızda Seri Monitör'deki `Ham` değer **düşmek yerine yükseliyorsa** `KARANLIKTA_DUSUK` sabitini `false` yapın.
- Oda ışığı ile el gölgesi arasındaki gerçek değerleri görüp `ESIK_KARANLIK` ve `ESIK_AYDINLIK` değerlerini kalibre edin.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Gündüz modunda `Rengarenk Bulutcuk` tamamen sönsün, yalnızca gece yansın.
2. **Orta:** Gece moduna **ilk geçildiği anda** 150 ms'lik yumuşak bir geçişle lambayı yakın.
3. **Zor:** Telefon fenerini sensöre tutup çektiğinizde saniyedeki flaş sayısını sayan bir **ışık sinyali sayacı** yapın.
