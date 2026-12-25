# Bulut Board Robotik Kodlama Seti — Arduino (C++) Dersleri

[![Lisans: MIT](https://img.shields.io/badge/Lisans-MIT-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Arduino%20Uno%20(ATmega328P)-00979D.svg)](docs/KURULUM_VE_KUTUPHANELER.md)
[![Kapsam](https://img.shields.io/badge/Mod%C3%BCl%20Kapsam%C4%B1-15%2F15%20Bulutcuk%20%2B%209%2F9%20Dahili-2ea44f.svg)](docs/MODUL_KAPSAM_TABLOSU.md)

[SAMM Market — Bulut Board Robotik Kodlama Seti](https://market.samm.com/bulut-board-robotik-kodlama-seti) için **sıfırdan ileri seviyeye**, set içerisindeki **tüm dahili bileşenleri ve 15 Bulutcuk modülünün tamamını** kullanan, eksiksiz ve `arduino-cli` ile derlenip doğrulanmış **21 uygulamalı Arduino (C++) dersi**.

> 💡 **+8 Yaş / Çocuk Dostu Tasarım:** Her dersteki **tüm `2478` kod satırının tamamı** sade Türkçeyle **satır satır** açıklanmıştır! Hem `.ino` dosyasının içinde hem de GitHub'da doğrudan görünen **`🔎 Satır Satır Kod Rehberi`** tablosunda hiçbir satır atlanmadan yer alır.

---

## Hızlı Başlangıç

1. [Kurulum ve Kütüphaneler](docs/KURULUM_VE_KUTUPHANELER.md) rehberini izleyerek **Arduino IDE 2.x** ve 4 kütüphaneyi kurun.
2. Kartı USB ile bağlayın, **Araçlar → Kart → `Arduino Uno`** ve doğru **Port**u seçin.
3. İlk olarak [`00-donanim-testi`](00-donanim-testi/README.md) kodunu yükleyerek kartınızdaki tüm butonları, ekranı, buzzer'ı, LED'leri ve portları test edin.
4. Dersleri `01`'den `20`'ye sırayla takip edin!

> ⚠️ **İki Altın Kural:**
> 1. **Bluetooth Bulutcuk** takılıyken USB üzerinden kod yüklenmez (`D0/D1` paylaşılır) — yüklemeden önce çıkarın.
> 2. Nokia 5110 kurucu sırası **`Adafruit_PCD8544(8, 9, 10, 12, 11)`** olmalıdır (`CE=12`, `RST=11`).

---

## Pin Özeti (Detaylar: [`docs/PINOUT.md`](docs/PINOUT.md))

![Bulut Board Pin Haritası](docs/bulutboard-pinout.svg)

| Bileşen / Port | Arduino Pinleri | Açıklama |
| --- | --- | --- |
| Nokia 5110 LCD | `D8=CLK, D9=DIN, D10=DC, D11=RST, D12=CE` | 84×48 GLCD (Yazılımsal SPI) |
| Mavi LED / Robot Gözleri | `D13` | Mavi LED + 2× WS2812B adreslenebilir RGB |
| Buzzer | `D2` | Timer2 (`tone()` / `noTone()`) |
| Bluetooth (HC-06) | `D0 (RX), D1 (TX)` | Üst sol özel 4'lü yuva |
| 4× Buton / Makey Pad | `A0` Yeşil · `A1` Mavi · `A2` Kırmızı · `A3` Sarı | Ortak pin + 2× `GND` pad |
| **Port A** (Yeşil) | `D4`, `D7*` | Dijital |
| **Port B** (Mavi) | `D3~` (PWM), `A6` (Sadece Analog) | Dijital/PWM + Analog sensör |
| **Port C** (Kırmızı) | `A4` (`SDA`), `A5` (`SCL`) | I2C · Joystick (`Y=A4, X=A5`) · Mesafe (HC-SR04) |
| **Port D** (Sarı) | `D5~` (PWM), `A7` (Sadece Analog) | Dijital/PWM + Analog sensör |
| **Port E** (Mor) | `D6~` (PWM), `D7*` | Dijital/PWM (Rengarenk, Trafik, Motor) |

---

## Ders Müfredatı (00–20)

### 🛠️ Hazırlık ve Donanım Doğrulama
| Ders | Başlık | Kullanılan Modüller | Öne Çıkan Konular |
| --- | --- | --- | --- |
| [`00`](00-donanim-testi/README.md) | **İlk Bağlantı ve Donanım Testi** | Tüm dahili bileşenler + Port A–E tarayıcı | FT231X, Seri Monitör, Pin doğrulama |

### 🟢 Seviye 1 — Temel Dijital Giriş/Çıkış ve Adreslenebilir LED'ler
| Ders | Başlık | Kullanılan Modüller | Öne Çıkan Konular |
| --- | --- | --- | --- |
| [`01`](ders-01-merhaba-led/README.md) | **Merhaba Dünya: Mavi LED ve Zamanlama** | Mavi LED (`D13`) | `pinMode`, `digitalWrite`, `delay`, Mors SOS |
| [`02`](ders-02-buzzer-melodi/README.md) | **Buzzer ile Sesler ve Melodiler** | Buzzer (`D2`) | Frekans (Hz), `tone()`, nota dizileri |
| [`03`](ders-03-butonlar-dijital-giris/README.md) | **4 Yön Butonu ile Dijital Giriş** | 4× Buton (`A0–A3`), LED, Buzzer | `INPUT_PULLUP`, debounce, 4 tuşlu org |
| [`04`](ders-04-makey-dokunmatik-piyano/README.md) | **Makey Portları ile Dokunmatik Piyano** | 4× Makey Pad + Timsah Kablo, Buzzer | Direnç bölücü, `analogRead()` eşik kalibrasyonu |
| [`05`](ders-05-rgb-gozler-ve-rengarenk/README.md) | **Robot Gözleri ve Rengarenk Halka** | Robot Gözleri (`D13`), **Rengarenk Bulutcuk** (`D6`) | `Adafruit_NeoPixel`, RGB/HSV gökkuşağı |
| [`06`](ders-06-trafik-lambasi/README.md) | **Trafik Lambası ve Durum Makinesi** | **Trafik Lambası** (`D6`), Buton, Buzzer | `enum`, State Machine, `millis()` bloklamasız kod |
| [`07`](ders-07-sokak-lambasi-ve-dokunmatik/README.md) | **Dokunmatik Sokak Lambası ve PWM** | **Dokunmatik** (`D4`), **Sokak Lambası** (`D5`) | Kenar algılama (toggle), PWM dimmer |

### 🟡 Seviye 2 — Analog Sensörler ve Çevre Algılama
| Ders | Başlık | Kullanılan Modüller | Öne Çıkan Konular |
| --- | --- | --- | --- |
| [`08`](ders-08-potansiyometre-ve-pwm/README.md) | **Potansiyometre ile Kontrol** | **POT** (`A6`), Sokak Lambası, Rengarenk, Buzzer | 10-bit ADC, `map()`, Serial Plotter |
| [`09`](ders-09-isik-sensoru-akilli-sokak/README.md) | **Akıllı Sokak Lambası (LDR)** | **Işık (LDR)** (`A6`), Sokak Lambası, Rengarenk | Histerezis (Schmitt Trigger), ters PWM |
| [`10`](ders-10-sicaklik-lm35-termometre/README.md) | **Dijital Termometre (LM35)** | **Sıcaklık (LM35)** (`A6`), **Nokia 5110**, Rengarenk | 10 mV/°C formülü, hareketli ortalama filtresi |
| [`11`](ders-11-toprak-nem-akilli-saksi/README.md) | **Akıllı Bitki Takip Sistemi** | **Toprak Nem** (`A6`), Nokia 5110, Rengarenk, Buzzer | Kalibrasyon, korozyon uyarısı, yüz ifadesi UI |
| [`12`](ders-12-sivi-algilayici-su-seviye/README.md) | **Su Seviyesi ve Taşma Alarmı** | **Sıvı Algılayıcı** (`A7`), Nokia 5110, Trafik, Buzzer | `Port D=A7` okuma, animasyonlu depo çizimi |
| [`13`](ders-13-mikrofon-alkis-anahtari/README.md) | **Alkışlı Lamba ve VU Metre** | **Mikrofon** (`A6`), Rengarenk, Sokak Lambası, LCD | Peak-to-peak genlik, çift alkış algılama |

### 🟠 Seviye 3 — Grafik Ekran, Oyun, Mesafe, Motor ve Röle
| Ders | Başlık | Kullanılan Modüller | Öne Çıkan Konular |
| --- | --- | --- | --- |
| [`14`](ders-14-nokia-5110-grafik-ekran/README.md) | **Nokia 5110 Grafik ve Menü Sistemi** | **Nokia 5110** (`D8–D12`), 4× Buton, Buzzer | Geometrik çizim, `PROGMEM` bitmap, çok sayfalı menü |
| [`15`](ders-15-joystick-ve-mini-oyun/README.md) | **Joystick ile Mini Oyun Konsolu** | **Joystick** (`A5/A4`), Nokia 5110, Buzzer, LED | Ölü bölge (deadzone), sabit FPS, `EEPROM` yüksek skor |
| [`16`](ders-16-mesafe-park-sensoru/README.md) | **Ultrasonik Park Sensörü** | **Mesafe (HC-SR04)** (`A4/A5`), Trafik, LCD, Buzzer | Ses hızı, `pulseIn` timeout, medyan filtresi |
| [`17`](ders-17-motor-servo-ve-fan/README.md) | **SG90 Servo ve 5V Mini Fan Kontrolü** | **Motor Bulutcuk** (`D6`), **SG90 Servo**, **5V Fan**, POT, LM35 | `Servo.h`, Timer1/Timer2, bariyer & soğutma fanı |
| [`18`](ders-18-role-ve-guvenli-anahtarlama/README.md) | **Röle ile Otomasyon ve Güvenlik** | **Röle** (`D4`), Işık, Dokunmatik, LCD, Buzzer | `COM`/`NO`, aktif-HIGH/LOW, 220 V güvenlik uyarısı |

### 🔴 Seviye 4 — Kablosuz İletişim ve Final Entegrasyon Projesi
| Ders | Başlık | Kullanılan Modüller | Öne Çıkan Konular |
| --- | --- | --- | --- |
| [`19`](ders-19-bluetooth-uzaktan-kontrol/README.md) | **Bluetooth ile Uzaktan Kontrol** | **Bluetooth (HC-06)**, Rengarenk, Sokak, Röle, LCD | UART protokolü, komut ayrıştırma, telemetri |
| [`20`](ders-20-final-akilli-ev-ve-sera-istasyonu/README.md) | **Final: Akıllı Ev & Akıllı Sera İstasyonu** | **2 Gerçek 5-Port Profili** (Tüm setin entegrasyonu!) | `#define` profil seçimi, güvenlik kilidi, BT kontrol |

---

## Ekstra Pratik Projeler ve Atölye Araçları

| Proje | Başlık | Ne İşe Yarar? |
| --- | --- | --- |
| [`Ekstra 01`](ekstra-projeler/01-mors-mesaj-gonderici/README.md) | **Seri Porttan Mors Mesaj Gönderici** | Türkçe harfler dahil mesajı LED + Buzzer + LCD'de Mors olarak yayınlar |
| [`Ekstra 02`](ekstra-projeler/02-reaksiyon-oyunu/README.md) | **1–2 Oyunculu Reaksiyon Oyunu** | Milisaniye refleks ölçer, faul algılama, `EEPROM` rekor |
| [`Ekstra 03`](ekstra-projeler/03-sensor-kalibrasyon-araci/README.md) | **Analog Sensör Kalibrasyon Aracı** | `A4/A5/A6/A7` için canlı Min/Max/Voltaj/Eşik ölçer (Ders 08–13, 15 öncesi) |

## Çocuklar İçin Özel Rehberler & Dokümantasyon

- [`docs/COCUKLAR_ICIN_SOZLUK.md`](docs/COCUKLAR_ICIN_SOZLUK.md) — **🧸 Çocuklar İçin Robotik ve Arduino Sözlüğü** (günlük hayat benzetmeleriyle!)
- [`docs/ROZET_VE_ILERLEME_KARTI.md`](docs/ROZET_VE_ILERLEME_KARTI.md) — **🏅 Yazdırılabilir Kâşif İlerleme ve Rozet Kartı** (`25` rozet!)
- [`docs/EKRAN_VE_HATA_MESAJLARI.md`](docs/EKRAN_VE_HATA_MESAJLARI.md) — **🧯 Arduino "Kırmızı Yazı" Çevirmeni** (12 korkutucu hatanın basit Türkçesi!)
- [`docs/PINOUT.md`](docs/PINOUT.md) — Doğrulanmış tam pin haritası, SVG diyagram ve zamanlayıcı notları
- [`docs/ARDUINO_KOPYA_KAGIDI.md`](docs/ARDUINO_KOPYA_KAGIDI.md) — Tek sayfalık Arduino C++ & Bulut Board özet kopya kâğıdı
- [`docs/OGRETMEN_REHBERI.md`](docs/OGRETMEN_REHBERI.md) — 12 haftalık sınıf planı, hazırlık listesi ve değerlendirme rubriği
- [`docs/KURULUM_VE_KUTUPHANELER.md`](docs/KURULUM_VE_KUTUPHANELER.md) — IDE, sürücü ve kütüphane kurulumu
- [`docs/MODUL_KAPSAM_TABLOSU.md`](docs/MODUL_KAPSAM_TABLOSU.md) — %100 set kapsama matrisi
- [`docs/SORUN_GIDERME.md`](docs/SORUN_GIDERME.md) — En sık 10 sorun ve çözümleri
- [`ortak/bulutboard_pinler.h`](ortak/bulutboard_pinler.h) & [`ortak/bulutboard_notalar.h`](ortak/bulutboard_notalar.h) — Referans başlık dosyaları
- [`araclar/kontrol.py`](araclar/kontrol.py) — Otomatik kod–doküman uyumluluk ve statik kalite denetleyicisi

---

## Güvenlik ve Katkı

- **Röle Modülü:** Bu derslerdeki uygulamalar **düşük voltajlı DC (5 V – 12 V)** yükler içindir. **220 V AC şebeke elektriği hayati tehlike taşır**; yetkili gözetim olmadan kesinlikle bağlamayın.
- **Kendi Kartınızda Hata veya Revizyon Farkı Bulursanız:** Lütfen bir *Issue* veya *Pull Request* açın; `bulutboard_pinler.h` ve `docs/PINOUT.md` dosyalarını birlikte güncel tutalım!

## Lisans

Bu depo [MIT Lisansı](LICENSE) altında açık kaynak olarak sunulmaktadır.
