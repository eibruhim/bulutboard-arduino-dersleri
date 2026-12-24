# Modül ve Bileşen Kapsam Matrisi

Bu tablo, **SAMM Market — Bulut Board Robotik Kodlama Seti** içerisindeki **hiçbir dahili bileşenin, Bulutcuk modülünün, aktüatörün veya aksesuarın atlanmadığını** doğrular.

## A. Ana Kart Dahili Bileşenleri (9/9)

| Bileşen | Pin | Kapsandığı Dersler |
| --- | --- | --- |
| Mavi LED | `D13` | 00, 01, 03, 04, 07, 15, 19, 20 |
| Buzzer | `D2` | 00, 02, 03, 04, 06, 08, 10, 11, 12, 14, 15, 16, 18, 19, 20 |
| 2× RGB LED (Robot Gözleri) | `D13` | 00, 05 |
| 4× Buton (Yeşil/Mavi/Kırmızı/Sarı) | `A0–A3` | 00, 03, 05, 06, 14, 15, 17, 18, 20 |
| 4× Dokunmatik Giriş (Makey Pad) | `A0–A3` + `GND` | 00, 04, 20 |
| Nokia 5110 Grafik LCD Ekran | `D8–D12` | 00, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20 |
| Bluetooth Yuvası | `D0 / D1` | 19, 20 |
| Enerji Portları & Güç Anahtarı | `5V`, `GND`, DC Jack | 00, 17, 18, 20 |
| 5× Bulutcuk Portu (`A–E`) | `D3–D6, D7*, A4–A7` | 00–20 (tüm portlar kullanıldı) |

## B. 15 Bulutcuk Modülü (15/15)

| # | Bulutcuk Modülü | Tür | Kapsandığı Dersler |
| --- | --- | --- | --- |
| 1 | **Bluetooth Bulutcuk** (HC-06) | Kablosuz UART | 19, 20 |
| 2 | **Trafik Lambası Bulutcuk** (3× adreslenebilir LED) | Dijital Çıkış | 06, 12, 16 |
| 3 | **Sokak Lambası Bulutcuk** (3× beyaz LED) | Dijital / PWM | 07, 08, 09, 11, 13, 19, 20 |
| 4 | **Sıcaklık Bulutcuk** (LM35) | Analog Sensör | 10, 17, 20 |
| 5 | **Joystick Bulutcuk** (2 eksenli) | Çift Analog | 15 |
| 6 | **Dokunmatik Bulutcuk** | Dijital Giriş | 07, 18 |
| 7 | **Potansiyometre Bulutcuk** (POT) | Analog Sensör | 08, 17 |
| 8 | **Mesafe Bulutcuk** (HC-SR04) | Çift Dijital | 16, 20 |
| 9 | **Işık Bulutcuk** (LDR) | Analog Sensör | 09, 18, 20 |
| 10 | **Rengarenk Bulutcuk** (4× WS2812B halka) | Adreslenebilir LED | 05, 08, 09, 10, 11, 13, 19 |
| 11 | **Toprak Nem Bulutcuk** | Analog Sensör | 11, 20 |
| 12 | **Sıvı Algılayıcı Bulutcuk** | Analog Sensör | 12, 20 |
| 13 | **Mikrofon Bulutcuk** | Analog/Dijital Ses | 13 |
| 14 | **Röle Bulutcuk** | Dijital Anahtarlama | 18, 19, 20 |
| 15 | **Motor Bulutcuk** | Servo & Fan Sürücü | 17, 20 |

## C. Ek Aktüatörler ve Aksesuarlar (6/6)

| Parça | Kapsandığı Dersler |
| --- | --- |
| **SG90 Mini Servo Motor** | 17, 20 (Profil 1: Akıllı Ev) |
| **5V Mini Fan** | 17, 20 (Profil 2: Akıllı Sera) |
| **USB Kablo** | 00–20 |
| **Kolay Bağlantı (RJ) Kabloları** | 05–20 |
| **Timsah (Krokodil) Kablolar** | 04 (Makey Piyano), 20 |
| **9V Pil Başlığı / Harici Besleme** | 17, 18, 20 |

---

**Toplam Kapsam:** `9/9` dahili bileşen · `15/15` Bulutcuk modülü · `6/6` aktüatör ve aksesuar = **%100 Kapsam**.
