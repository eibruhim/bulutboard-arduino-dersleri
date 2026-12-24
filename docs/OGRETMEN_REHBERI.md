# Öğretmen ve Atölye Rehberi

Bu rehber, **Bulut Board Robotik Kodlama Seti** ile okul, BİLSEM, teknoloji kulübü veya ev atölyelerinde ders işleyen eğitmenler için hazırlanmıştır.

---

## 1. Önerilen 12 Haftalık Müfredat Planı (Haftada 2 × 40 dk)

| Hafta | Dersler | Odak ve Çıktı |
| --- | --- | --- |
| 1 | Ders `00` + `01` | Kurulum, donanım testi, Mors SOS sinyali |
| 2 | Ders `02` + `03` | Buzzer melodileri, debounce'lu 4 tuşlu piyano |
| 3 | Ders `04` + `05` | Makey meyve org, Robot Gözleri & Rengarenk |
| 4 | Ders `06` + `07` | Trafik durum makinesi (`millis()`), dokunmatik PWM lamba |
| 5 | Ders `08` + `09` | Potansiyometre & Serial Plotter, LDR histerezis |
| 6 | Ders `10` | LM35 termometre + Nokia 5110 ilk kullanım |
| 7 | Ders `11` + `12` | Akıllı saksı (toprak nem) & su deposu taşma alarmı |
| 8 | Ders `13` + `14` | Çift alkışlı lamba, 5110 grafik & çok sayfalı menü |
| 9 | Ders `15` | Joystick ile "Yıldız Yakala" oyun konsolu + EEPROM |
| 10 | Ders `16` + `17` | Ultrasonik park sensörü, SG90 servo bariyer & 5V fan |
| 11 | Ders `18` + `19` | Röle otomasyonu & Bluetooth telefon kontrolü |
| 12 | Ders `20` | **Final Projesi Sunumu:** Akıllı Ev & Akıllı Sera |

---

## 2. Ders Öncesi Hazırlık Kontrol Listesi
- [ ] Tüm bilgisayarlarda **Arduino IDE 2.x** ve **4 kütüphane** (`Adafruit GFX`, `Adafruit PCD8544`, `Adafruit NeoPixel`, `Servo`) kurulu.
- [ ] `FT231X` sürücüsü test edilmiş ve `Arduino Uno` kart seçimi anlatılmış.
- [ ] Ders `10–13` ve `15` öncesinde [Kalibrasyon Aracı](../ekstra-projeler/03-sensor-kalibrasyon-araci/README.md) bir kez çalıştırılıp sınıf ışığına/toprağına göre eşikler not edilmiş.
- [ ] **Ders 11 & 12:** Öğrencilere su/nemli toprak deneyinde kağıt havlu dağıtılmış; **sadece metal uçların ıslatılacağı** vurgulanmış.
- [ ] **Ders 19 & 20:** Bluetooth modülünün yükleme öncesi çıkarılacağı tahtaya büyük yazılmış!
- [ ] **Ders 18 & 20:** Röle klemensine yalnızca **5 V – 12 V DC** pilli yüklerin bağlandığı kontrol edilmiş.

---

## 3. Sınıf Yönetimi & Ekip Çalışması İpuçları
- **2'li veya 3'lü ekip rolleri:** *Donanım Mühendisi* (modül bağlantıları), *Yazılımcı* (kodlama/yükleme), *Test Uzmanı* (Seri Monitör/kalibrasyon). Her derste roller dönüşümlü değiştirilir.
- **Erken bitiren öğrenciler için:** Her dersin sonundaki **"🚀 Kendin Dene (Kolay / Orta / Zor)"** bölümü hazır farklılaştırma (differentiation) sağlar.
- **Yedek parça notu:** En sık kaybolan parçalar RJ kabloları ve timsah kablolardır; ders sonunda kutu sayım kontrol listesi uygulayın.

---

## 4. Örnek Değerlendirme Rubriği (100 Puan)

| Ölçüt | Puan | Açıklama |
| --- | --- | --- |
| Doğru Donanım Bağlantısı | 20 | Doğru port (A–E) ve güvenli besleme |
| Çalışan ve Hatasız Kod | 30 | Derlenir, donmaz, beklenen çıktıyı üretir |
| Sensör Kalibrasyonu & Hata Önleme | 20 | Eşik ayarı, debounce, histerezis veya filtre |
| Özgün Geliştirme (Kendin Dene) | 20 | Ders sonu ödevlerinden en az birinin uygulanması |
| Sunum & Temiz Kod | 10 | Anlaşılır değişken adları, yorum satırları, güvenlik |
