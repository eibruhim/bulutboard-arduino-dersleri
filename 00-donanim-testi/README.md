# Ders 00 — İlk Bağlantı, Pin Doğrulama ve Donanım Testi

## 🎯 Dersin Amacı
İlk derse başlamadan önce Bulut Board'unuzun bilgisayarla doğru haberleştiğini, gerekli kütüphanelerin çalıştığını ve tüm dahili bileşenlerin sağlam olduğunu **tek bir test programıyla** doğrulamak.

## 🧩 Kullanılan Malzemeler
- Bulut Board ana kart (Bluetooth modülü **çıkarılmış** durumda!)
- USB kablo
- (İsteğe bağlı) Jumper kablo (Port A/E ikinci pin doğrulaması için)

## 🔌 Bağlantı ve Ayarlar
1. Bulut Board üzerindeki güç anahtarını **`AÇIK`** konumuna getirin.
2. **Bluetooth Bulutcuk takılıysa çıkarın** (`D0/D1` USB ile ortaktır).
3. Arduino IDE'de: **Araçlar → Kart → `Arduino Uno`** ve doğru **Port**u seçin.
4. `00-donanim-testi.ino` dosyasını açıp **Yükle** düğmesine basın.
5. **Araçlar → Seri Monitör**'ü açın ve hızı **`9600 baud`** yapın.

## 💡 Doğrulama Kontrol Listesi
- [ ] Açılışta buzzer'dan 3 notalı kısa melodi (`Do - Mi - Sol`) duyuldu mu?
- [ ] Robot gözleri (2× RGB LED) sırasıyla kırmızı/yeşil, ardından mavi/sarı yandı mı?
- [ ] Nokia 5110 ekranda `BULUT BOARD / Donanim Testi` yazısı göründü mü?
- [ ] `A0 (Yeşil)`, `A1 (Mavi)`, `A2 (Kırmızı)`, `A3 (Sarı)` butonlarına bastığınızda Seri Monitör'deki `BTN[A0-A3]` satırında ilgili bit `1 → 0` olarak değişti mi?
- [ ] Karanlık ortamda ekranın sol altındaki **`EKRAN IŞIĞI`** anahtarı arka ışığı açıyor mu?

### Port A ve Port E İkinci Pinini (D7) 30 Saniyede Doğrulama
Bir jumper kablonun bir ucunu `GND` pinine, diğer ucunu sırasıyla **Port A** ve **Port E** üzerindeki 4. dişi pine dokundurun. Seri Monitör'deki `D[3,4,5,6,7]` sütununda hangi basamağın `1 → 0` değiştiğini gözlemleyin ve gerekirse `ortak/bulutboard_pinler.h` dosyasını kendi kart revizyonunuza göre güncelleyin.

## ⚠️ Sık Yapılan Hatalar
- **Yükleme hatası (`stk500_recv`):** Bluetooth modülü takılı kalmış olabilir veya yanlış COM portu seçilidir.
- **Ekran boş:** Koddaki `ekran.setContrast(55);` değerini `45` veya `62` yapıp tekrar yükleyin.
- **Butonlar hep `0` okunuyor:** Bazı kart revizyonlarında harici pull-down direnci bulunabilir; bu durumda `INPUT_PULLUP` yerine `INPUT` kullanın ve basıldığında `HIGH (1)` okunduğunu doğrulayın.
