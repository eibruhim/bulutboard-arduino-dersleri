# Ders 20 — FİNAL PROJESİ: Akıllı Ev ve Akıllı Sera Kontrol İstasyonu

## 🎯 Dersin Amacı
İlk 19 derste öğrendiğiniz **tüm bilgi ve modülleri**, Bulut Board'un gerçek **5 Bulutcuk portu (`A, B, C, D, E`)**, **Bluetooth**, **Nokia 5110 LCD**, **butonlar** ve **Makey acil durdurma** girişiyle gerçek bir mühendislik sistemi halinde birleştirmek!

## 🏗️ İki Gerçek 5-Port Profili

Bulut Board üzerinde fiziksel olarak 5 adet Bulutcuk portu olduğu için bu final projesi tek dosyada **`#define`** ile seçilen **2 eksiksiz profil** içerir:

### Profil 1 — `PROFIL_AKILLI_EV` *(Varsayılan)*
| Port | Modül | Görev |
| --- | --- | --- |
| **Port A (Yeşil, `D4`)** | **Röle Bulutcuk** | Oda lambası / harici düşük voltajlı DC yük |
| **Port B (Mavi, `A6`)** | **Işık Bulutcuk (`LDR`)** | Otomatik gece/gündüz algılama (histerezisli) |
| **Port C (Kırmızı, `A4/A5`)** | **Mesafe Bulutcuk (`HC-SR04`)** | Kapı/garaj yaklaşım algılama |
| **Port D (Sarı, `D5~`)** | **Sokak Lambası Bulutcuk** | PWM dış aydınlatma |
| **Port E (Mor, `D6`)** | **Motor Bulutcuk + SG90 Servo** | Otomatik garaj bariyeri |
| Dahili / Özel Yuva | **Bluetooth (`HC-06`) + LCD + Buzzer + Buton/Makey** | Uzaktan kontrol ve acil durdurma |

### Profil 2 — `PROFIL_AKILLI_SERA`
Koddaki `#define PROFIL_AKILLI_EV` satırını yorum yapıp `#define PROFIL_AKILLI_SERA` satırını aktif edin:

| Port | Modül | Görev |
| --- | --- | --- |
| **Port A (Yeşil, `D4`)** | **Röle Bulutcuk** | Düşük voltajlı sulama pompası |
| **Port B (Mavi, `A6`)** | **Toprak Nem Bulutcuk** | Toprak kuruduğunda otomatik sulama |
| **Port C (Kırmızı, `A5`)** | **Sıcaklık Bulutcuk (`LM35`)** | Sera sıcaklığı ölçümü |
| **Port D (Sarı, `A7`)** | **Sıvı Algılayıcı Bulutcuk** | **Susuz çalışma koruması!** Depo `< %10` ise pompa kilitlenir |
| **Port E (Mor, `D6~`)** | **Motor Bulutcuk + 5V Mini Fan** | `>= 28 °C`'de otomatik havalandırma |
| Dahili / Özel Yuva | **Bluetooth (`HC-06`) + LCD + Buzzer + Buton/Makey** | Telemetri ve acil durdurma |

## 🎮 Kontroller
- **Yeşil Buton / Makey `A0`:** 🚨 Acil durdurma (tüm çıkışları anında keser!)
- **Sarı Buton `A3`:** `OTOMATİK ↔ MANUEL` mod geçişi (acil kilidi de açar)
- **Mavi Buton `A1`:** Manuel modda röleyi aç/kapat
- **Bluetooth (`9600 baud`):** `OTO:1`, `OTO:0`, `ROLE:1`, `ROLE:0`, `ACIL`, `DURUM`

## ⚠️ Güç ve Güvenlik Uyarısı
- 5 modül + servo/fan + Bluetooth birlikte çalıştığında USB portunun akım sınırı (500 mA) aşılabilir. Stabil çalışma için **harici 9 V adaptör veya pil başlığı** kullanın.
- Kodu yüklerken **Bluetooth modülünü çıkarmayı** unutmayın.
- Röleye **yalnızca düşük voltajlı DC (5 V – 12 V)** yük bağlayın!

## 🏆 Tebrikler!
Bu 20 dersi tamamladığınızda **Bulut Board Robotik Kodlama Seti**'ndeki **tüm 9 dahili bileşeni ve 15 Bulutcuk modülünün tamamını** gerçek mühendislik teknikleriyle (debounce, `millis()`, state machine, PWM, histerezis, oversampling, medyan filtresi, `PROGMEM`, `EEPROM`, UART protokolü) kullanmış oldunuz!
