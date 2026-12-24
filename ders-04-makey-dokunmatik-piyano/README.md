# Ders 04 — Makey Portları ve İletken Nesnelerle Dokunmatik Org

[⬅️ Ders 03](../ders-03-butonlar-dijital-giris/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 05 ➡️](../ders-05-rgb-gozler-ve-rengarenk/README.md)

## 🎯 Dersin Amacı
Bulut Board'un alt kenarındaki **Makey dokunmatik pad'lerini**, timsah kabloları ve **gerilim bölücü (voltage divider)** mantığını kullanarak meyve, kaşık, oyun hamuru veya kurşun kalem çizgisiyle çalışan bir org yapmak.

## 🧩 Kullanılan Modüller
- **4× Makey Dokunmatik Pad** (`A0`, `A1`, `A2`, `A3`) + **2× `GND` Pad**
- **Timsah (Krokodil) Kablolar**
- **Dahili Buzzer (`D2`)** ve **Mavi LED (`D13`)**
- Günlük iletken nesneler (muz, elma, alüminyum folyo, ıslak sünger, kurşun kalem)

## 🔌 Bağlantı Tablosu
```text
  GND Pad  ──[Timsah Kablo]──> (Elinizle tutun / bileklik)
  A0  Pad  ──[Timsah Kablo]──> Nesne 1 (DO4)
  A3  Pad  ──[Timsah Kablo]──> Nesne 2 (RE4)
  A2  Pad  ──[Timsah Kablo]──> Nesne 3 (MI4)
  A1  Pad  ──[Timsah Kablo]──> Nesne 4 (SOL4)
```

## 💡 Çalışma Mantığı (Neden `analogRead()`?)
`INPUT_PULLUP` açıkken mikrodenetleyici içinde **5 V**'a bağlı yaklaşık **35 kΩ**'luk bir direnç vardır.
- Dokunmadığınızda akım geçmez → pin değeri **`~1023`** okunur.
- Bir eliniz `GND`'deyken meyveye dokunduğunuzda vücut + meyve direnci (`R_vücut`) ile iç direnç bir **gerilim bölücü** oluşturur:
  `V_pin = 5V × R_vücut / (35kΩ + R_vücut)`
- Bu değer her zaman `digitalRead()`'in `LOW` eşiğine kadar inmez ama `analogRead()` ile örneğin `1023 → 880` düşüşünü bile **%100 yakalarız**!

## ⚠️ Sık Yapılan Hatalar
- **GND'ye dokunmamak:** Tek elle nesneye dokunursanız devre tamamlanmaz.
- **Kuru cilt / yüksek direnç:** Parmak ucunuz çok kuruysa Seri Monitör'deki ham değere bakıp `DOKUNMA_ESIGI` sabitini `960–980` civarına yükseltin.
- **Kendi kendine tetikleme:** Timsah kablolar birbirine değerse veya çok ıslak masaya temas ederse sürekli nota çalar.

## 🚀 Kendin Dene (Geliştirme Ödevleri)
1. **Kolay:** Bir kağıda kalın **6B / 2B kurşun kalemle** 4 piyano tuşu çizin ve kâğıt piyano yapın!
2. **Orta:** Seri Monitör'deki ham değere göre elinizi ıslattığınızda ve kuru tuttuğunuzda oluşan sayısal farkı ölçüp not alın.
3. **Zor:** Her dokunuşta **Rengarenk Bulutcuk** veya **Robot Gözleri** farklı bir renk yansın (Ders 05'ten sonra geri dönüp birleştirin!).

## 🔍 Kodun Adım Adım Açıklaması

- `pinMode(MAKEY_PINLER[i], INPUT_PULLUP)`: Her pad'de ~35 kΩ iç direnç açarak meyve/vücut direnciyle **gerilim bölücü** oluşturur.
- En düşük `analogRead()` değerini seçmek: Birden fazla pad'e aynı anda hafif temas olsa bile en güçlü dokunulan notayı çalar.
- `250 ms` aralıkla ham değerleri yazdırmak, ortamınıza göre `DOKUNMA_ESIGI`'ni kolayca ayarlamanızı sağlar.

## 💻 Tam Arduino Kodu

📄 Doğrudan dosya: [ders-04-makey-dokunmatik-piyano.ino](ders-04-makey-dokunmatik-piyano.ino)

```cpp
/**
 * Ders 04 — Makey Portları ve İletken Nesnelerle Dokunmatik Org
 *
 * Timsah (krokodil) kablolarla elma, muz, alüminyum folyo, metal kaşık veya
 * oyun hamuru gibi iletken nesneleri A0, A3, A2, A1 Makey pad'lerine bağlayın.
 * Bir elinizle GND pad'ine dokunup diğer elinizle nesnelere dokunduğunuzda
 * buzzer ilgili notayı çalar!
 *
 * NEDEN analogRead()?
 * İnsan vücudu ve meyveler yüksek dirençlidir (10 kOhm - 500 kOhm).
 * INPUT_PULLUP direnciyle (~35 kOhm) gerilim bölücü oluşturdukları için
 * pin voltajı 0 V'a tamamen inmeyebilir; digitalRead() dokunuşu kaçırabilir.
 * analogRead() küçük voltaj düşüşlerini bile güvenle yakalar!
 */

constexpr uint8_t PIN_BUZZER = 2;
constexpr uint8_t PIN_LED    = 13;

constexpr uint8_t MAKEY_PINLER[4] = {A0, A3, A2, A1};
constexpr uint16_t NOTALAR[4]     = {262, 294, 330, 392}; // Do, Re, Mi, Sol
const char* const ETIKET[4]       = {"DO (A0)", "RE (A3)", "MI (A2)", "SOL (A1)"};

// Boşta okuma genellikle ~1000-1023 arasıdır.
// Dokunma eşiği: bu değerin altına düşerse "DOKUNULDU" kabul edilir.
// Çok hassas ise düşürün (ör. 800), algılamıyorsa yükseltin (ör. 975).
constexpr int DOKUNMA_ESIGI = 930;

unsigned long sonRaporMs = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  // İç pull-up dirençlerini aç -> gerilim bölücü oluşur
  for (int i = 0; i < 4; i++) {
    pinMode(MAKEY_PINLER[i], INPUT_PULLUP);
  }

  Serial.println(F("Ders 04: Makey Dokunmatik Org Hazir!"));
  Serial.println(F("Bir elinizle GND pad'ine, digeriyle nesnelere dokunun."));
  Serial.print(F("Aktif esik degeri: "));
  Serial.println(DOKUNMA_ESIGI);
}

void loop() {
  int enDusukDeger = 1024;
  int seciliPad = -1;
  int okumalar[4];

  for (int i = 0; i < 4; i++) {
    okumalar[i] = analogRead(MAKEY_PINLER[i]);
    if (okumalar[i] < DOKUNMA_ESIGI && okumalar[i] < enDusukDeger) {
      enDusukDeger = okumalar[i];
      seciliPad = i;
    }
  }

  if (seciliPad >= 0) {
    tone(PIN_BUZZER, NOTALAR[seciliPad]);
    digitalWrite(PIN_LED, HIGH);
  } else {
    noTone(PIN_BUZZER);
    digitalWrite(PIN_LED, LOW);
  }

  // Kalibrasyon için her 250 ms'de ham analog değerleri yazdır
  if (millis() - sonRaporMs >= 250) {
    sonRaporMs = millis();
    Serial.print(F("Ham[A0,A3,A2,A1]: "));
    for (int i = 0; i < 4; i++) {
      Serial.print(okumalar[i]);
      if (i < 3) Serial.print('\t');
    }
    if (seciliPad >= 0) {
      Serial.print(F("  --> "));
      Serial.print(ETIKET[seciliPad]);
    }
    Serial.println();
  }
}
```

## 🖥️ Beklenen Seri Monitör Çıktısı (`9600 baud`)

```text
Ders 04: Makey Dokunmatik Org Hazir!
Bir elinizle GND pad'ine, digeriyle nesnelere dokunun.
Aktif esik degeri: 930
Ham[A0,A3,A2,A1]: 1022	1021	845	1022  --> MI (A2)
```

## 🛠️ Kendi Kartına Göre Özelleştirme (Edge-Case Kontrolü)

- Kuru ciltte dokunuş `950`'de kalıyorsa `DOKUNMA_ESIGI`'ni `975` yapın.
- Nemli ortamda kendi kendine tetiklenirse `DOKUNMA_ESIGI`'ni `850`'ye indirin.

---

[⬅️ Ders 03](../ders-03-butonlar-dijital-giris/README.md) | [🏠 Ana Sayfa](../README.md) | [Ders 05 ➡️](../ders-05-rgb-gozler-ve-rengarenk/README.md)
