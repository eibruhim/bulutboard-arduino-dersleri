# Ders 18 — Röle Bulutcuk ile Düşük Voltajlı Otomasyon ve Güvenlik

## 🎯 Dersin Amacı
**Elektromekanik röle** çalışma prensibini (`COM` / `NO` kontakları), **aktif-HIGH / aktif-LOW** mantığını, **3 modlu otomasyonu** (manuel / ışığa duyarlı / zamanlayıcı) ve **elektrik güvenliği kurallarını** öğrenmek.

## 🧩 Kullanılan Modüller
- **Röle Bulutcuk** (5 V tek kanallı röle)
- **Işık Bulutcuk (`LDR`)**
- **Dokunmatik Bulutcuk**
- **Nokia 5110 LCD** (dahili, `D8–D12`), **Sarı Buton (`A3`)**, **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Röle Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Işık Bulutcuk (LDR)** | **Port B (Mavi)** | `A6` |
| **Dokunmatik Bulutcuk** | **Port D (Sarı)** | `D5` |

### Düşük Voltajlı Örnek Yük Bağlantısı (Pilli LED / 5 V Zil)
```text
   (+) ───────[ YÜK (5V-12V) ]─────── [NO] Röle Klemensi [COM] ─────── (─)
```
> **🚨 HAYATİ GÜVENLİK UYARISI:**
> Bu eğitim setindeki tüm projeler **düşük voltajlı DC (5 V – 12 V)** içindir.
> **220 V AC priz / şebeke elektriğini yetkili gözetimi olmadan kesinlikle bağlamayın!**

## 💡 Çalışma Mantığı
- Röle, küçük bir Arduino sinyaliyle (`5 V / ~20 mA`) içindeki elektromıknatısı enerjilendirir ve mekanik bir anahtarı ("tık!" sesiyle) kapatarak daha güçlü bir devreyi izole şekilde açar.
- Röle modülünüz ters çalışıyorsa koddaki `ROLE_AKTIF_HIGH` değerini `false` yapın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `ZAMANLI_SURE_MS` değerini `30000` (30 saniye) yaparak merdiven otomatiği yapın.
2. **Orta:** **Röle** açıkken `D13` mavi LED sürekli yansın, kapalıyken saniyede 1 kez göz kırpsın.
3. **Zor:** Aynı güvenlik mantığını **Toprak Nem** sensörüyle birleştirip kuru toprakta 5 saniyelik sulama darbesi veren akıllı pompa kontrolcüsü yapın!
