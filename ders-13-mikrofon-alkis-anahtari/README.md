# Ders 13 — Mikrofon Bulutcuk ile Alkışlı Lamba ve VU Metre

## 🎯 Dersin Amacı
Ses dalgasının **tepe-tepe (peak-to-peak) genlik ölçümünü**, `millis()` penceresi ile **çift alkış (double-clap) örüntü tanımayı** ve canlı **VU Metre** yapmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Mikrofon Bulutcuk**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Mikrofon Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 💡 Çalışma Mantığı
- Tek bir `analogRead(A6)` ölçümü ses dalgasının rastgele bir noktasını yakalar ve güvenilmezdir.
- Bunun yerine **40 ms** boyunca sürekli örnekleme alıp **`genlik = enBuyuk - enKucuk`** hesaplarız!
- İlk alkıştan sonra **180–850 ms** içinde ikinci bir alkış gelirse lamba açılıp kapanır; tek gürültü (kapı sesi, öksürük) lambayı yanlışlıkla tetiklemez!

## ⚠️ Sık Yapılan Hatalar
- Modül üzerindeki **mavi trimpotu** küçük bir yıldız tornavidayla yavaşça çevirerek sessiz ortamda `Genlik < 80`, alkışta `Genlik > 300` olacak şekilde ayarlayın.
- Ekrandaki dikey ince çizgi **`ALKIS_ESIGI`** değerini gösterir; çubuk bu çizgiyi geçtiğinde alkış sayılır.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** **Tek alkışla** lambayı açıp kapatan daha basit bir sürüm yazın.
2. **Orta:** **3 alkışla** `Rengarenk Bulutcuk` üzerinde gökkuşağı parti modu açın!
3. **Zor:** Mikrofonun yüksek ses ölçtüğü anları sayıp gürültülü sınıf uyarı sistemi ("Sessiz Ol!") yapın.
