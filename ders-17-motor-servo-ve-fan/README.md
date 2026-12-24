# Ders 17 — Motor Bulutcuk: SG90 Mini Servo ve 5V Mini Fan Kontrolü

## 🎯 Dersin Amacı
**Motor Bulutcuk** üzerindeki **SG90 Mini Servo Motor** (`Servo.h`, `Timer1`) ve **5V Mini Fan** (PWM hız kontrolü) çıkışlarını tek projede öğrenmek ve sensör verisiyle otomatik aktüatör kontrolü yapmak.

## 🧩 Kullanılan Modüller
- **Motor Bulutcuk**
- **SG90 Mini Servo Motor** (3-pin çıkış)
- **5V Mini Fan** (2-pin beyaz JST çıkış)
- **Potansiyometre Bulutcuk (`POT`)**
- **Sıcaklık Bulutcuk (`LM35`)**
- **Nokia 5110 LCD** (dahili, `D8–D12`) ve **Sarı Buton (`A3`)**
- **3× Kolay Bağlantı (RJ) Kablosu**

## 🔌 Bağlantı Tablosu
| Modül | Port | Arduino Pini |
| --- | --- | --- |
| **Motor Bulutcuk** (SG90 Servo / 5V Fan) | **Port E (Mor)** | `D6~` (PWM / Servo) |
| **POT Bulutcuk** | **Port B (Mavi)** | `A6` |
| **Sıcaklık Bulutcuk (LM35)** | **Port D (Sarı)** | `A7` |

**SG90 Kablo Sırası (Motor Bulutcuk PCB baskısı):**
- **Kahverengi** → `GND`
- **Kırmızı** → `5V`
- **Sarı / Turuncu** → `SİNYAL`

## 💡 Önemli Teknik Notlar
1. **Neden `detach()` çağırıyoruz?** `Servo.h` bir pine bağlandığında (`attach`) o pin üzerinde `Timer1` kesmesiyle 50 Hz darbe üretir. Fan moduna geçince **`detach()`** ile `D6` pinini serbest bırakıp `analogWrite()` PWM'e döneriz!
2. **Kalkış Torku (Fan PWM 110):** DC fanlar düşük PWM'de (`< 90`) dönmeyip sadece vızıldar. Bu yüzden fan çalışırken minimum `110/255` uyguladık.
3. **Güç Uyarısı:** Fan ve servo yüksek ani akım çekebilir; hareket sırasında kart resetlenirse **harici 9 V adaptör/pil beslemesi** bağlayın.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `FAN_BASLANGIC_C` eşiğini odanızın sıcaklığına göre ayarlayın (elinizi LM35'e tutunca fan çalışsın!).
2. **Orta:** Yeşil (`A0`) ve Mavi (`A1`) butonlarla servoyu anında `0°` (KAPALI) ve `90°` (AÇIK) konumuna getiren **bariyer tuşları** ekleyin.
3. **Zor:** Ders 16'daki `Mesafe Bulutcuk` ile birleştirip araç yaklaşınca açılan, 3 saniye sonra kapanan **otomatik garaj kapısı** yapın!
