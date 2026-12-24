# Ders 03 — 4 Yön Butonu ile Dijital Giriş ve Mini Piyano

[⬅️ Ders 02](../ders-02-buzzer-melodi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 04 ➡️](../ders-04-makey-dokunmatik-piyano/README.md)

## 🎯 Dersin Amacı
`INPUT_PULLUP`, `digitalRead()`, `if / else` karar yapıları, **dizi (array)** ile çoklu buton yönetimi ve mekanik butonlarda hayati önem taşıyan **ark önleme (debounce)** tekniğini öğrenmek.

## 🧩 Kullanılan Modüller
- **4× Dahili Buton** (`A0` Yeşil, `A3` Sarı, `A2` Kırmızı, `A1` Mavi)
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**

## 🔌 Bağlantı Tablosu
Harici bağlantı gerekmez!

| Buton | Arduino Pini | Nota |
| --- | --- | --- |
| 🟢 Yeşil | `A0` | `DO4` (262 Hz) |
| 🟡 Sarı | `A3` | `RE4` (294 Hz) |
| 🔴 Kırmızı | `A2` | `MI4` (330 Hz) |
| 🔵 Mavi | `A1` | `SOL4` (392 Hz) |

## 💡 Çalışma Mantığı
1. **Neden `INPUT_PULLUP`?** Boşta duran bir giriş pini anten gibi elektriksel gürültü toplar ve rastgele `0`/`1` döner. `INPUT_PULLUP`, işlemcinin içindeki ~20–50 kΩ direnci **5 V**'a bağlayarak pini güvenle `HIGH` tutar; butona basınca pin `GND`'ye bağlanır ve `LOW` olur.
2. **Neden Debounce (25 ms)?** Mekanik bir butona bir kez bastığınızda metal kontaklar birkaç milisaniye içinde 5–20 kez titreşir. `millis()` tabanlı debounce olmadan tek basış 10 kez sayılabilir!

## ⚠️ Sık Yapılan Hatalar
- `INPUT_PULLUP` kullanırken "basılı = `HIGH`" sanmak (tam tersidir: basılı = `LOW`).
- Debounce için `delay(200)` kullanmak (diğer tuşlara hızlı geçişi hantallaştırır; `millis()` çok daha iyidir).

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Notaları `FA4 (349), SOL4 (392), LA4 (440), DO5 (523)` yaparak farklı bir gam elde edin.
2. **Orta:** İki tuşa **aynı anda** basıldığında (ör. Yeşil + Mavi) özel bir `SI4 (494 Hz)` notası çaldırın.
3. **Zor:** Basılan son 4 tuşun sırasını kontrol eden basit bir **"Şifreli Kilit"** (`Yeşil - Kırmızı - Mavi - Sarı` girilince başarı melodisi çalsın!) yapın.

## 🔍 Kodun Adım Adım Açıklaması

- `BTN_PINLER[4]` / `NOTALAR[4]`: 4 butonu tek bir `for` döngüsüyle yönetmeyi sağlar.
- `DEBOUNCE_MS = 25`: Ham buton okuması değiştikten sonra **25 ms** kararlı kalmasını bekleyerek mekanik arkı eler.
- `toplamBasma`: Gerçek basış sayısını (arklardan arındırılmış!) Seri Monitör'e yazar.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-03-butonlar-dijital-giris.ino](ders-03-butonlar-dijital-giris.ino)

```cpp
/**
 * Ders 03 — 4 Yön Butonu ile Dijital Giriş, Debounce ve Mini Piyano
 *
 * Kart üzerindeki 4 renkli butonu kullanarak:
 *  - Yeşil  (A0): DO4  (262 Hz)
 *  - Sarı   (A3): RE4  (294 Hz)
 *  - Kırmızı(A2): MI4  (330 Hz)
 *  - Mavi   (A1): SOL4 (392 Hz)
 * notalarını çalan 4 tuşlu mini bir piyano oluşturur.
 *
 * Aynı anda basılan tuş sayısı Seri Monitör'e ark önlemeli (debounce)
 * olarak yazdırılır.
 */

constexpr uint8_t PIN_BUZZER  = 2;
constexpr uint8_t PIN_LED     = 13;

// Bulut Board PCB üzerindeki 4 buton (ortak Makey pinleri)
constexpr uint8_t BTN_PINLER[4]  = {A0, A3, A2, A1};
constexpr uint16_t NOTALAR[4]    = {262, 294, 330, 392}; // Do, Re, Mi, Sol
const char* const BTN_ISIM[4]    = {"YESIL (DO)", "SARI (RE)", "KIRMIZI (MI)", "MAVI (SOL)"};

// Bazı kart revizyonlarında buton basılıyken LOW, bazılarında HIGH olabilir.
// 00-donanim-testi ile doğruladıysanız gerekirse true yapın.
constexpr bool BASILI_SEVIYE = LOW;

// Debounce (buton arkı önleme) değişkenleri
bool sonDurum[4]              = {false, false, false, false};
bool kararliDurum[4]          = {false, false, false, false};
unsigned long sonDegisimMs[4] = {0, 0, 0, 0};
constexpr unsigned long DEBOUNCE_MS = 25;

unsigned long toplamBasma = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  // INPUT_PULLUP ile iç direnç aktif edilir -> buton boştayken HIGH (1), basılıyken LOW (0)
  for (int i = 0; i < 4; i++) {
    pinMode(BTN_PINLER[i], INPUT_PULLUP);
  }

  Serial.println(F("Ders 03: 4 Butonlu Mini Piyano hazir!"));
  Serial.println(F("Yesil=DO, Sari=RE, Kirmizi=MI, Mavi=SOL"));
}

void loop() {
  int calanIndeks = -1;
  unsigned long simdi = millis();

  for (int i = 0; i < 4; i++) {
    bool anlikBasili = (digitalRead(BTN_PINLER[i]) == BASILI_SEVIYE);

    // Ham okuma değiştiyse debounce zamanlayıcısını sıfırla
    if (anlikBasili != sonDurum[i]) {
      sonDegisimMs[i] = simdi;
      sonDurum[i] = anlikBasili;
    }

    // Yeterli süre (25 ms) kararlı kaldıysa yeni durumu kabul et
    if ((simdi - sonDegisimMs[i]) >= DEBOUNCE_MS && anlikBasili != kararliDurum[i]) {
      kararliDurum[i] = anlikBasili;

      if (kararliDurum[i]) {
        toplamBasma++;
        Serial.print(F("Basildi: "));
        Serial.print(BTN_ISIM[i]);
        Serial.print(F(" | Toplam: "));
        Serial.println(toplamBasma);
      }
    }

    if (kararliDurum[i]) {
      calanIndeks = i;
    }
  }

  // En az bir tuş basılıysa ilgili notayı çal ve LED'i yak
  if (calanIndeks >= 0) {
    tone(PIN_BUZZER, NOTALAR[calanIndeks]);
    digitalWrite(PIN_LED, HIGH);
  } else {
    noTone(PIN_BUZZER);
    digitalWrite(PIN_LED, LOW);
  }
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 03: 4 Butonlu Mini Piyano hazir!
Yesil=DO, Sari=RE, Kirmizi=MI, Mavi=SOL
Basildi: YESIL (DO) | Toplam: 1
Basildi: KIRMIZI (MI) | Toplam: 2
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Kartınızdaki butonlar basılıyken `HIGH` dönüyorsa `BASILI_SEVIYE` sabitini `HIGH` yapın.
- İki tuşa aynı anda basılırsa dizide daha yüksek indeksli olan nota çalar.

---

[⬅️ Ders 02](../ders-02-buzzer-melodi/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 04 ➡️](../ders-04-makey-dokunmatik-piyano/README.md)
