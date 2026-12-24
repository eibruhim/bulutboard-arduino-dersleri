# Ders 14 — Nokia 5110 Grafik LCD: Çizim, Bitmap ve Menü Sistemi

## 🎯 Dersin Amacı
**Nokia 5110 (84×48)** ekranın piksel koordinat sistemini, **`PROGMEM`** kullanarak ATmega328P'nin 2 KB'lık RAM'ini korumayı, geometrik çizim komutlarını ve **çok sayfalı kullanıcı arayüzü / menü** oluşturmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Nokia 5110 Grafik LCD** (dahili, `D8–D12`)
- **4× Dahili Buton** (`A0–A3`)
- **Dahili Buzzer (`D2`)**

## 🔌 Koordinat Sistemi
```text
(0,0) ─────────────────────────► X (83,0)
  │   ████████████████████████   <- Başlık çubuğu (y = 0..9)
  │   Çizim alanı (y = 10..47)
  ▼
Y (0,47)                       (83,47)
```

## 💡 Önemli Teknik Kavramlar
- **Neden `F("metin")` ve `PROGMEM`?** ATmega328P'nin **SRAM belleği yalnızca 2048 bayttır** (Nokia 5110 görüntü tamponu tek başına **504 bayt** yer kaplar!). Sabit metin ve ikonları `F()` ve `PROGMEM` ile 32 KB'lık Flash bellekte tutarak çökmeleri önleriz.
- **Arka Işık:** Ekranın sol altındaki kaydırmalı anahtardan (`EKRAN IŞIĞI`) kontrol edilir.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `sayfa1Sekiller()` içinde kendi isminizi ters renk (`WHITE` yazı, `BLACK` arka plan) bir kutu içine yazdırın.
2. **Orta:** Sayfa sayısını 5'e çıkarıp 5. sayfada zıplayan bir top animasyonu yapın!
3. **Zor:** 16×16 boyutunda kendi özel piksel ikonunuzu (kalp, robot yüzü vb.) ikili bitmap olarak tasarlayıp `drawBitmap()` ile ekranda gösterin.
