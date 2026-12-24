# Ders 19 — Bluetooth Bulutcuk (HC-06) ile Telefonla Kablosuz Kontrol

## 🎯 Dersin Amacı
**HC-06 Bluetooth (UART 9600 baud)** üzerinden **metin tabanlı komut protokolü** tasarlamayı, sabit tamponla güvenli komut ayrıştırmayı (`String` sınıfından kaçınarak SRAM dostu C karakter dizisi!) ve akıllı telefonla **çift yönlü haberleşme** kurmayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Bluetooth Bulutcuk (HC-06)**
- **Röle Bulutcuk**
- **Sokak Lambası Bulutcuk**
- **Rengarenk Bulutcuk** (4× WS2812B halka)
- **Nokia 5110 LCD** (dahili, `D8–D12`), **Mavi LED (`D13`)**, **Buzzer (`D2`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
> **⚠️ Önce Kodu Yükleyin, Sonra Bluetooth Modülünü Takın!**
> `D0 (RX)` ve `D1 (TX)` pinleri USB–Seri dönüştürücü (`FT231X`) ile ortaktır.

| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Bluetooth Bulutcuk (HC-06)** | Üst sol özel 4'lü yuva | `D0 (RX), D1 (TX), 5V, GND` |
| **Röle Bulutcuk** | **Port A (Yeşil)** | `D4` |
| **Sokak Lambası Bulutcuk** | **Port D (Sarı)** | `D5~` (PWM) |
| **Rengarenk Bulutcuk** | **Port E (Mor)** | `D6` |

## 📱 Telefonla Bağlanma Adımları
1. Kod yüklendikten sonra **Bluetooth Bulutcuk**'u üst sol yuvaya takın (üzerindeki LED yanıp sönmeye başlar).
2. Android telefonunuzda **Bluetooth Ayarları → `HC-06`** eşleştirin (şifre: **`1234`** veya **`0000`**).
3. *Serial Bluetooth Terminal* uygulamasını açıp bağlanın (HC-06 LED'i sabit yanar).
4. Satır sonu ayarının **`CR+LF` veya `LF`** olduğundan emin olun ve aşağıdaki komutları gönderin:

| Komut | İşlev |
| --- | --- |
| `LED:1` / `LED:0` | Mavi LED'i aç / kapat |
| `ROLE:1` / `ROLE:0` | Röleyi aç / kapat |
| `LAMBA:180` | Sokak lambası parlaklığı (`0–255`) |
| `RENK:255,0,120` | Rengarenk halka RGB rengi |
| `SES` | Kısa melodi çal |
| `DURUM` | Tüm cihaz durumlarını geri gönder |
| `YARDIM` | Komut listesini yazdır |

## 💡 Neden `String` Yerine `char tampon[36]`?
ATmega328P'nin yalnızca **2 KB RAM**'i vardır. Arduino `String` nesneleri sürekli birleştirilip silindiğinde **bellek parçalanması (heap fragmentation)** yaparak uzun çalışan Bluetooth/IoT cihazlarını kilitleyebilir. Sabit boyutlu `char[]` tamponu bu riski sıfıra indirir!

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `Serial Bluetooth Terminal` uygulamasındaki makro tuşlarına `LED:1`, `LED:0`, `ROLE:1`, `ROLE:0` kısayollarını atayın.
2. **Orta:** Yeni bir `DISKO` komutu ekleyerek Rengarenk halkada 1 saniyelik renk geçişi oynatın.
3. **Zor:** **Port B (`A6`)**'ya bir **LM35** ekleyip `SICAKLIK` komutuyla oda sıcaklığını telefondan sorgulayın!
