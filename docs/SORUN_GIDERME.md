# Sık Karşılaşılan Sorunlar ve Çözümleri

Bulut Board ile çalışırken en sık karşılaşılan 10 donanım/yazılım sorunu ve çözümleri:

### 1. Kod Yüklerken `avrdude: stk500_recv(): programmer is not responding` Hatası
- **Neden 1:** **Bluetooth Bulutcuk** `D0/D1` pinlerine takılıdır ve USB veri hattını meşgul eder. → **Çözüm:** Yükleme sırasında Bluetooth modülünü çıkarın, yükleme bitince geri takın.
- **Neden 2:** Yanlış port veya yanlış kart seçili. → **Çözüm:** `Araçlar → Kart → Arduino Uno` ve doğru `COM` / `/dev/ttyUSB0` portunu seçin.
- **Neden 3:** Kart üzerindeki güç anahtarı `KAPALI` konumundadır. → **Çözüm:** `AÇIK` konumuna alın.

### 2. Nokia 5110 Ekran Boş veya Anlamsız Çizgiler Gösteriyor
- Kurucu sırasını kontrol edin: **`Adafruit_PCD8544(8, 9, 10, 12, 11)`** olmalıdır (`CE=12` dördüncü, `RST=11` beşinci parametre).
- Ekran çok soluk veya tamamen siyahsa `ekran.setContrast(55);` değerini `45–65` aralığında değiştirin.
- Karanlıkta görünmüyorsa sol alttaki **`EKRAN IŞIĞI`** anahtarını `AÇIK` konumuna getirin.

### 3. `A6` veya `A7` Pininde Sensör Hep `0` ya da Rastgele Değer Veriyor
- `A6` ve `A7` yalnızca analog giriş (`analogRead()`) destekler; `digitalRead(A6)` veya `pinMode(A6, INPUT_PULLUP)` **çalışmaz**.
- Dijital çıkış/giriş gereken modüller (Dokunmatik, Röle, Mesafe, Trafik, Rengarenk, Motor) için **Port A (`D4`), B (`D3`), C (`A4/A5`), D (`D5`), E (`D6`)** sinyallerini kullanın.

### 4. Buzzer (`tone()`) Çalışırken Port B (`D3`) LED'i Parlaklık Ayarlamıyor
- `tone()` fonksiyonu ATmega328P üzerinde **Timer2**'yi kullanır ve `D3` ile `D11`'in donanımsal PWM çıkışını kapatır.
- PWM gereken Sokak Lambası veya Fan hız kontrolünü **Port D (`D5`)** veya **Port E (`D6`)** üzerinden yapın.

### 5. LM35 Sıcaklık Ölçümü ±3 °C Dalgalanıyor
- USB besleme hattındaki gürültü ve diğer modüllerin akım çekişi ADC referansını hafifçe oynatır.
- Ders 10'daki gibi **16 veya 32 örneklemelik hareketli ortalama** kullanın ve `delay()` yerine sabit aralıklarla ölçüm alın.

### 6. Rengarenk / Trafik Lambası / Robot Gözleri Yanmıyor veya Yanlış Renk Veriyor
- Kartın aynı anda hem WS2812B LED hem de Servo/Fan beslerken USB akım sınırını aşmaması için parlaklığı `setBrightness(40)` civarında tutun.
- Trafik Lambası modülünüz eğer klasik RGB renk sırası yerine `GRB` kullanıyorsa `NEO_GRB + NEO_KHZ800` doğru seçenektir; kırmızı ve yeşil yer değiştirmişse `NEO_RGB + NEO_KHZ800` olarak değiştirin.

### 7. Mesafe Sensörü (HC-SR04) Hep `0 cm` Gösteriyor
- Modülün **Port C (`A4`, `A5`)** yuvasına tam oturduğundan emin olun (`TRIG` ve `ECHO` pinlerini ters bağlamadıysanız doğru değer gelir; tersse koddaki `TRIG_PIN` ve `ECHO_PIN` değerlerini `A4 ↔ A5` yer değiştirin).
- `pulseIn()` için **30000 µs (30 ms) zaman aşımı** kullanın; aksi halde yankı dönmezse program 1 saniye boyunca donar.

### 8. Röle Bulutcuk Ters Çalışıyor (Açık Dediğimde Kapanıyor)
- Piyasada hem aktif-HIGH hem de aktif-LOW röle devreleri vardır.
- Ders 18, 19 ve 20'de tanımlı **`const bool ROLE_AKTIF_HIGH = true;`** sabitini `false` yaparak tüm kodu tek satırda tersleyebilirsiniz.

### 9. Makey Dokunmatik Padlar Elimle Dokununca Algılanmıyor
- Bir elinizle mutlaka **`GND`** pad'ine (veya GND'ye bağlı timsah kablonun metal ucuna) dokunuyor olmanız gerekir; aksi halde devre tamamlanmaz.
- Cilt direnci yüksek olabileceğinden `digitalRead()` yerine Ders 04'teki **`analogRead()` eşik yöntemini** kullanın.

### 10. Toprak Nem ve Sıvı Sensörleri Kısa Sürede Oksitleniyor
- Sürekli 5 V altında kalan metal elektrotlar suda/nemli toprakta **elektroliz** nedeniyle hızla paslanır.
- Ders 11 ve 12'de gösterildiği gibi sensörü yalnızca ölçüm yapacağınız zaman toprağa/suya daldırın ve kullanım sonrası kurulayın.
