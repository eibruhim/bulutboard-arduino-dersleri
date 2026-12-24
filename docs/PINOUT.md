# Bulut Board Pin Haritası ve Donanım Referansı

![Bulut Board Pin Haritası](bulutboard-pinout.svg)

Bu belge, **Bulut Board (ATmega328P + Nokia 5110 GLCD)** ana kartının fiziksel PCB baskısı, Bulutcuk modül etiketleri ve ürün teknik özellikleri incelenerek hazırlanmıştır.

---

## 1. Ana Kart Teknik Özellikleri

| Özellik | Değer |
| --- | --- |
| Mikrodenetleyici | ATmega328P (TQFP-32 — `A6` ve `A7` analog pinleri açıkta) |
| Çalışma Gerilimi | 5 V |
| USB–Seri Çipi | FT231X (FTDI sürücüsü) |
| Arduino IDE Kart Seçimi | **Arduino Uno** |
| Flash / SRAM / EEPROM | 32 KB / 2 KB / 1 KB |
| Ekran | Nokia 5110 Grafik LCD (PCD8544, 84×48 piksel) |
| Arka Işık | Fiziksel 2 konumlu anahtar (`KAPALI / EKRAN IŞIĞI / AÇIK`) |
| Güç Girişi | USB veya DC jack (9 V pil başlığı / adaptör) + `AÇIK / KAPALI` anahtarı |
| Kablosuz | Bluetooth 2.0 (HC-06 — sökülüp takılabilir Bluetooth Bulutcuk) |

---

## 2. Dahili Bileşen Pin Tablosu

| Bileşen | Arduino Pini | PCB Baskısı / Açıklama | Doğrulama |
| --- | --- | --- | --- |
| Bluetooth RX (veri alma) | `D0` | `TX 0` (HC-06'nın TX ucu Arduino RX'e gelir) | PCB baskısı |
| Bluetooth TX (veri gönderme) | `D1` | `RX 1` (HC-06'nın RX ucu Arduino TX'e gelir) | PCB baskısı |
| Buzzer | `D2` | `2 Buzzer` (Timer2 kullanır) | PCB baskısı |
| Nokia 5110 `CLK` (SCLK) | `D8` | `8 CLK` | PCB baskısı |
| Nokia 5110 `DIN` (MOSI) | `D9` | `9 DIN` | PCB baskısı |
| Nokia 5110 `DC` (D/C) | `D10` | `10 DC` | PCB baskısı |
| Nokia 5110 `RST` (Reset) | `D11` | `11 RST` | PCB baskısı |
| Nokia 5110 `CE` (CS) | `D12` | `12 CE` | PCB baskısı |
| Mavi LED | `D13` | `LED 13` | PCB baskısı |
| Robot Gözleri (2× WS2812B RGB) | `D13` | Robot başı üstünde `13` yazılıdır (tek veri hattı) | PCB baskısı |
| Yeşil Buton & Makey Pad 1 | `A0` | `A0` | PCB baskısı |
| Mavi Buton & Makey Pad 4 | `A1` | `A1` | PCB baskısı |
| Kırmızı Buton & Makey Pad 3 | `A2` | `A2` | PCB baskısı |
| Sarı Buton & Makey Pad 2 | `A3` | `A3` | PCB baskısı |
| Makey Referans (Toprak) | `GND` | Sol ve sağ uçta 2 adet `GND` dokunmatik pad | PCB baskısı |

> **⚠️ Nokia 5110 Kurucu Sırası Tuzağı!**
> PCB üzerinde pinler `8 CLK, 9 DIN, 10 DC, 11 RST, 12 CE` sırasıyla listelenir.
> Ancak `Adafruit_PCD8544` kütüphanesi **`(SCLK, DIN, DC, CS/CE, RST)`** sırasını bekler!
> Bu yüzden **doğru çağrı**:
> ```cpp
> Adafruit_PCD8544 ekran = Adafruit_PCD8544(8, 9, 10, 12, 11);
> ```
> `(8, 9, 10, 11, 12)` yazarsanız ekran tamamen boş kalır!

> **ℹ️ D13 Paylaşımı (Mavi LED + Robot Gözleri)**
> Kart üzerinde hem sol alttaki mavi LED hem de robot gözlerindeki 2 adet adreslenebilir RGB LED `13` etiketi taşır. Mavi LED'i `digitalWrite(13, HIGH)` ile yaktığınızda WS2812B veri hattına yüksek/düşük sabit sinyal gider; RGB gözleri `Adafruit_NeoPixel` ile sürdüğünüzde ise hızlı veri paketleri sırasında mavi LED hafifçe titreyebilir. Bu normaldir.

---

## 3. Bulutcuk Portları (A, B, C, D, E)

Bulut Board üzerinde her biri **4 pinli** (`GND`, `5V`, `Sinyal 1`, `Sinyal 2`) kolay bağlantı (RJ) yuvası ve yanında aynı hatlara paralel dişi pin başlığı bulunan **5 renkli port** vardır:

| Port | Renk | Sinyal Pini 1 | Sinyal Pini 2 | Güç | Notlar |
| --- | --- | --- | --- | --- | --- |
| **Port A** | 🟢 Yeşil | `D4` | `D7` * | `5V`, `GND` | Dijital giriş/çıkış |
| **Port B** | 🔵 Mavi | `D3` (PWM `~`) | `A6` (Analog!) | `5V`, `GND` | `A6` **yalnızca `analogRead()`** destekler! |
| **Port C** | 🔴 Kırmızı | `A4` (`SDA`) | `A5` (`SCL`) | `5V`, `GND` | I2C, çift analog (Joystick `Y=A4, X=A5`) veya çift dijital (HC-SR04) |
| **Port D** | 🟡 Sarı | `D5` (PWM `~`) | `A7` (Analog!) | `5V`, `GND` | `A7` **yalnızca `analogRead()`** destekler! |
| **Port E** | 🟣 Mor | `D6` (PWM `~`) | `D7` * | `5V`, `GND` | Dijital/PWM çıkış (Rengarenk, Trafik, Motor için ideal) |

*\* **Şeffaflık Notu (Port A / E İkinci Pin):** PCB ve modül etiketlerinde Port A'nın ana pini `4`, Port E'nin ana pini `6`, Port B `(3~, A6)`, Port C `(A4, A5)` ve Port D `(5~, A7)` doğrudan okunabilmektedir. ATmega328P üzerinde kalan tek boş dijital pin `D7`'dir; ancak kart revizyonuna göre 2 pinli **Mesafe Bulutcuk (HC-SR04)** modülünü kullanırken en kesin ve evrensel yöntem **Port C (`A4`, `A5`)** kullanmaktır. Bu depodaki tüm derslerde Mesafe Bulutcuk varsayılan olarak **Port C**'ye bağlanır. Kendi kartınızda Port A/E ikinci pinini 30 saniyede doğrulamak için [`00-donanim-testi`](../00-donanim-testi/README.md) dersindeki tarayıcıyı çalıştırabilirsiniz.*

---

## 4. Hangi Bulutcuk Hangi Porta Takılır?

Modüllerin RJ soketi üzerindeki renkli etiketlere göre uyumlu portlar:

| Bulutcuk Modülü | Tip | Uyumlu Portlar | Bu Depodaki Varsayılan Port |
| --- | --- | --- | --- |
| **Bluetooth Bulutcuk** (HC-06) | UART Seri | Üst sol özel 4'lü yuva | `D0 / D1` (Özel yuva) |
| **Trafik Lambası Bulutcuk** (3× adreslenebilir LED) | Dijital (Tek hat) | A, B, C, D, E | **Port E (`D6`)** |
| **Sokak Lambası Bulutcuk** (3× beyaz LED) | Dijital / PWM | A, B, C, D, E | **Port D (`D5` PWM)** |
| **Rengarenk Bulutcuk** (4× WS2812B halka) | Dijital (Tek hat) | A, B, C, D, E | **Port E (`D6`)** |
| **Dokunmatik Bulutcuk** | Dijital Giriş | A, B, C, D, E | **Port A (`D4`)** |
| **Röle Bulutcuk** (5 V, `COM`/`NO`) | Dijital Çıkış | A, B, C, D, E | **Port A (`D4`)** |
| **Motor Bulutcuk** (SG90 Servo + 5 V Fan) | Dijital / PWM | A, B, C, D, E | **Port E (`D6`)** |
| **Sıcaklık Bulutcuk** (LM35) | Analog Giriş | B (`A6`), C (`A5`), D (`A7`) | **Port B (`A6`)** veya **Port D (`A7`)** |
| **Işık Bulutcuk** (LDR) | Analog Giriş | B (`A6`), C (`A5`), D (`A7`) | **Port B (`A6`)** |
| **Potansiyometre Bulutcuk** (POT) | Analog Giriş | B (`A6`), C (`A5`), D (`A7`) | **Port B (`A6`)** |
| **Toprak Nem Bulutcuk** | Analog Giriş | B (`A6`), C (`A5`), D (`A7`) | **Port B (`A6`)** |
| **Sıvı Algılayıcı Bulutcuk** | Analog Giriş | B (`A6`), C (`A5`), D (`A7`) | **Port D (`A7`)** |
| **Mikrofon Bulutcuk** | Analog / Dijital | A, B, C, D, E (Analog: B/C/D) | **Port B (`A6`)** |
| **Joystick Bulutcuk** (2 eksenli) | Çift Analog Giriş | **Sadece C** (`X=A5`, `Y=A4`) | **Port C (`A5`, `A4`)** |
| **Mesafe Bulutcuk** (HC-SR04) | Çift Dijital (`TRIG`/`ECHO`) | A, **C**, E | **Port C (`A4`, `A5`)** |

---

## 5. Kritik Donanım Kuralları (ATmega328P)

1. **`A6` ve `A7` Dijital Pin Değildir!**
   ATmega328P'de `A6` ve `A7` yalnızca ADC'ye bağlıdır. `pinMode(A6, INPUT_PULLUP)`, `digitalRead(A6)` veya `digitalWrite(A6, HIGH)` **çalışmaz**. Bu pinleri daima `analogRead()` ile okuyun.
2. **Donanımsal Zamanlayıcı (Timer) Çakışmaları:**
   - **Timer0:** `delay()`, `millis()`, `micros()` ve `D5` / `D6` PWM.
   - **Timer1:** `Servo.h` kütüphanesi (Bulut Board'da `D9`/`D10` zaten yazılımsal SPI Nokia 5110'a bağlı olduğu için çakışma yoktur).
   - **Timer2:** `tone()` fonksiyonu (`D2` Buzzer) — **`tone()` kullanılırken `D3` (Port B) üzerindeki `analogWrite()` PWM devre dışı kalır!** Bu yüzden bu müfredatta PWM lambayı **Port D (`D5`)** üzerinde kullanıyoruz.
3. **USB – Bluetooth Paylaşımı (`D0`/`D1`):**
   Kod yüklerken Bluetooth Bulutcuk takılıysa `avrdude` yükleme hatası alırsınız. Kod yüklemeden önce **Bluetooth modülünü çıkarın**, yükleme bitince geri takın.
4. **Motor Bulutcuk Üzerinde `5V` Fan ve `SG90` Servo:**
   - SG90 kablo sırası (PCB baskısı): **Kahverengi = `GND`**, **Kırmızı = `5V`**, **Sarı/Turuncu = `SİNYAL`**.
   - Aynı anda birden fazla yüksek akımlı yük (fan + servo + parlak NeoPixel + röle) çalıştırırken USB portu zorlanabilir; harici **9 V / DC adaptör** beslemesi kullanın ve USB'den beslerken LED parlaklığını `30–60` arasında tutun.
