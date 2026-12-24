# Ders 15 — Joystick Bulutcuk ile Mini Oyun Konsolu ("Yıldız Yakala")

## 🎯 Dersin Amacı
**Çift eksenli analog joystick** okumayı, **otomatik merkez kalibrasyonu ve ölü bölge (deadzone)** uygulamayı, `millis()` tabanlı **sabit FPS oyun döngüsü** yazmayı ve **EEPROM** ile kalıcı rekor saklamayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Joystick Bulutcuk** (2 eksenli analog)
- **Nokia 5110 LCD** (dahili, `D8–D12`)
- **Yeşil Buton (`A0`)** — başlat / tekrar oyna
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**
- **1× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
> **Joystick Bulutcuk yalnızca Port C (Kırmızı) üzerinde çalışır!**

| Modül | Port | Arduino Pinleri |
| --- | --- | --- |
| **Joystick Bulutcuk** | **Port C (Kırmızı)** | **`X = A5`**, **`Y = A4`** |
| Başlat Butonu | Dahili (Yeşil) | `A0` |

## 💡 Önemli Teknik Kavramlar
- **Ölü Bölge (Deadzone):** Joystick bırakıldığında yay mekanizması tam `512` yerine `505–520` arasında durabilir. `abs(dx) > 90` filtresi sayesinde geminiz kendi kendine kaymaz!
- **EEPROM İmzası (`0xB7`):** Yeni bir ATmega328P'nin EEPROM hücreleri `0xFF` (`255`) doludur. `EEPROM_IMZA` kontrolü sayesinde ilk açılışta sahte "Rekor: 255" hatası oluşmaz!

## ⚠️ Sık Yapılan Hatalar
- Joystick sağ/sol veya yukarı/aşağı ters gidiyorsa ilgili satırdaki `+` ve `-` işaretlerini yer değiştirin (`oyuncuX += (dx > 0) ? -3 : 3;`).
- `EEPROM.write()` yerine her karede yazma yapmayın (EEPROM yaklaşık 100.000 yazma ömrüne sahiptir; biz yalnızca oyun bitip rekor kırılınca yazıyoruz!).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Başlangıç can sayısını `5` yapın ve her `10` puanda bir can kazandırın.
2. **Orta:** **Mavi Buton (`A1`)**'a basıldığında oyunu duraklatma (`DURAKLAT`) özelliği ekleyin.
3. **Zor:** Aynı donanımla iki oyunculu klasik **Pong** oyunu tasarlayın (Oyuncu 1 = Joystick, Oyuncu 2 = Yeşil/Mavi butonlar!).
