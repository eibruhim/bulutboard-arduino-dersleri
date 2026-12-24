# Ders 02 — Buzzer ile Sesler ve Melodiler

## 🎯 Dersin Amacı
Sesin **frekans (Hz)** kavramını, Arduino'da `tone()` / `noTone()` fonksiyonlarını, **dizi (array)** kullanımını ve `sizeof` ile eleman sayısı hesaplamayı öğrenmek.

## 🧩 Kullanılan Modüller
- **Bulut Board Ana Kart** — Dahili **Buzzer (`D2`)**

## 🔌 Bağlantı Tablosu
Harici bağlantı gerekmez!

| Bileşen | Arduino Pini | PCB Etiketi | Donanım Notu |
| --- | --- | --- | --- |
| Buzzer | `D2` | `2 Buzzer` | `tone()` **Timer2** kullanır |

## 💡 Çalışma Mantığı
- Ses, havanın saniyede belirli sayıda titreşmesidir (`Hz` = saniyedeki titreşim).
- `La4` notası **440 Hz**, `Do4` (orta Do) **262 Hz**'dir. Bir oktav yukarı çıkmak frekansı **2 katına** çıkarır (`Do5 = 523 Hz`).
- `tone(pin, frekans, sure)` kare dalga üreterek pasif buzzer'dan nota çıkarır.
- **`for` döngüsü** ile frekansı `550 Hz → 1100 Hz → 550 Hz` değiştirerek polis sireni efekti üretilir.

> **⚠️ Timer2 Notu:** `tone()` fonksiyonu çalışırken ATmega328P'nin **Timer2** birimini kullanır. Bu yüzden **Port B (`D3`)** üzerindeki `analogWrite()` PWM çıkışı geçici olarak devre dışı kalır. PWM ışık/motor için **Port D (`D5`)** veya **Port E (`D6`)** kullanın.

## ⚠️ Sık Yapılan Hatalar
- `melodi[]` ve `vurus[]` dizilerinin uzunluklarının birbirinden farklı olması (dizi dışı bellek okuma!).
- `tone()` sonrasında `noTone()` çağırmayı unutmak (sirenden sonra ses kesilmez).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** `TEMPO_MS` değerini `900` yaparak melodiyi hızlandırın.
2. **Orta:** "Neşe'ye Övgü" melodisinin ikinci cümlesini (`Mi Mi Fa Sol | Sol Fa Mi Re | Do Do Re Mi | Re Do Do`) ekleyin.
3. **Zor:** Kendi alarm sesinizi (`kisa bip - uzun bip - sessizlik`) tasarlayın ve her notada `D13` mavi LED'in de ritme uygun yanıp sönmesini sağlayın.
