# Ders 02 — Buzzer ile Sesler ve Melodiler

[⬅️ Ders 01](../ders-01-merhaba-led/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 03 ➡️](../ders-03-butonlar-dijital-giris/README.md)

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

## 🔍 Kodun Adım Adım Açıklaması

- `melodi[]` ve `vurus[]`: Her notanın frekansını (Hz) ve vuruş kesrini (`4` = dörtlük, `2` = ikilik) paralel dizilerde tutar.
- `sizeof(melodi) / sizeof(melodi[0])`: Diziye yeni nota eklediğinizde eleman sayısını otomatik hesaplar.
- `polisSireni(tekrar)`: `550 Hz → 1100 Hz → 550 Hz` arasında `25 Hz` adımlarla kayan ton üretir.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-02-buzzer-melodi.ino](ders-02-buzzer-melodi.ino)

```cpp
/**
 * Ders 02 — Buzzer ile Sesler, Frekanslar ve Melodiler
 *
 * Dahili Buzzer (D2) kullanarak önce frekans taraması (siren),
 * ardından nota dizilerinden oluşan "Neşe'ye Övgü" (Ode to Joy)
 * melodisinin girişini çalar.
 *
 * Donanım: Yalnızca Bulut Board ana kart.
 * Pin:     D2 (PCB baskısı: "2 Buzzer")
 */

constexpr uint8_t PIN_BUZZER = 2;

// Standart müzik nota frekansları (Hz)
#define NOTA_SUS   0
#define NOTA_DO4   262
#define NOTA_RE4   294
#define NOTA_MI4   330
#define NOTA_FA4   349
#define NOTA_SOL4  392
#define NOTA_LA4   440
#define NOTA_SI4   494
#define NOTA_DO5   523

// "Neşe'ye Övgü" melodisi ve her notanın vuruş süresi (ms)
const int melodi[] = {
  NOTA_MI4, NOTA_MI4, NOTA_FA4, NOTA_SOL4,
  NOTA_SOL4, NOTA_FA4, NOTA_MI4, NOTA_RE4,
  NOTA_DO4, NOTA_DO4, NOTA_RE4, NOTA_MI4,
  NOTA_MI4, NOTA_RE4, NOTA_RE4
};

// 4 = dörtlük nota, 2 = ikilik nota, 8 = sekizlik nota
const int vurus[] = {
  4, 4, 4, 4,
  4, 4, 4, 4,
  4, 4, 4, 4,
  3, 8, 2
};

constexpr int TEMPO_MS = 1400; // Birlik nota süresi (küçülünce hızlanır)

void melodiCal() {
  const int notaSayisi = sizeof(melodi) / sizeof(melodi[0]);

  for (int i = 0; i < notaSayisi; i++) {
    int sureMs = TEMPO_MS / vurus[i];

    if (melodi[i] == NOTA_SUS) {
      noTone(PIN_BUZZER);
    } else {
      tone(PIN_BUZZER, melodi[i], sureMs);
    }

    // İki nota arasında nefes payı bırak (%25 daha uzun bekle)
    delay(sureMs * 1.25);
    noTone(PIN_BUZZER);
  }
}

void polisSireni(int tekrar) {
  for (int t = 0; t < tekrar; t++) {
    for (int f = 550; f <= 1100; f += 25) {
      tone(PIN_BUZZER, f);
      delay(12);
    }
    for (int f = 1100; f >= 550; f -= 25) {
      tone(PIN_BUZZER, f);
      delay(12);
    }
  }
  noTone(PIN_BUZZER);
}

void setup() {
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("Ders 02: Buzzer (D2) - Melodi ve Siren"));
}

void loop() {
  Serial.println(F("Melodi caliniyor..."));
  melodiCal();
  delay(1200);

  Serial.println(F("Siren caliniyor..."));
  polisSireni(2);
  delay(2000);
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 02: Buzzer (D2) - Melodi ve Siren
Melodi caliniyor...
Siren caliniyor...
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Sesi çok yüksek bulursanız buzzer deliği üzerine küçük bir bant yapıştırabilirsiniz.
- `tone()` **Timer2** kullandığı için aynı anda **Port B (`D3`)** üzerinde PWM çalıştırmayın; PWM için **Port D (`D5`)** veya **Port E (`D6`)** kullanın.

---

[⬅️ Ders 01](../ders-01-merhaba-led/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 03 ➡️](../ders-03-butonlar-dijital-giris/README.md)
