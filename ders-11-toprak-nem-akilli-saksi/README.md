# Ders 11 — Toprak Nem Bulutcuk ile Akıllı Bitki Takip Sistemi

## 🎯 Dersin Amacı
**Toprak Nem sensörü** kalibrasyonunu (`KURU_DEGER` / `ISLAK_DEGER`), yüzde dönüşümünü, **elektroliz / korozyon koruma** bilincini ve Nokia 5110 ekranda **dinamik yüz ifadesi arayüzü** tasarlamayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Toprak Nem Bulutcuk**
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Dahili Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Toprak Nem Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Kuru toprak elektriği çok az iletir → yüksek direnç → yüksek analog okuma (`~980`).
- Islak toprak iyonlar sayesinde elektriği daha iyi iletir → düşük analog okuma (`~320`).
- `map(ham, 980, 320, 0, 100)` ile ters ölçekli okuma doğrudan **`%0–%100`** nem oranına çevrilir.

> **⚠️ Elektroliz ve Korozyon Uyarısı:** Sensörün iki açık metal bacağı sürekli ıslak toprakta gerilim altında kalırsa oksitlenir. Deneyden sonra probları peçeteyle kurulayın; kalıcı saksı projelerinde toprağa **yalnızca metal uçları** batırın (üstteki elektronik bileşenleri kuru tutun!).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Kendi saksı toprağınız için havadaki ve sulu bardaktaki gerçek değerleri Seri Monitör'den okuyup `KURU_DEGER` ve `ISLAK_DEGER` sabitlerini kalibre edin.
2. **Orta:** Kuru/İyi/Islak eşiklerini (`30`, `65`) kaktüs (`15–40`) veya fesleğen (`45–75`) gibi farklı bitkilere göre butonla seçilebilir yapın!
3. **Zor:** Ders 18'e gelince `Sokak Lambası` yerine **Röle Bulutcuk** bağlayıp mini su pompasıyla otomatik sulama yapın (Final projesinde hazır!).
