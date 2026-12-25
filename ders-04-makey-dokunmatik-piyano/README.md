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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-04-makey-dokunmatik-piyano.ino](ders-04-makey-dokunmatik-piyano.ino)

```cpp
/**
 * Ders 04 — Makey Portları ve İletken Nesnelerle Dokunmatik Org
 *
 * Timsah kablolarla meyve, kaşık, oyun hamuru veya kurşun kalem çizgisini
 * A0, A3, A2, A1 Makey pad'lerine bağlayıp eğlenceli bir org yapar!
 */

constexpr uint8_t PIN_BUZZER = 2; // Buzzer'ın bağlı olduğu pin (2)
constexpr uint8_t PIN_LED    = 13; // Mavi LED'in bağlı olduğu pin (13)

constexpr uint8_t MAKEY_PINLER[4] = {A0, A3, A2, A1}; // 4 dokunmatik Makey pad pini
constexpr uint16_t NOTALAR[4]     = {262, 294, 330, 392}; // Do, Re, Mi, Sol frekansları
const char* const ETIKET[4]       = {"DO (A0)", "RE (A3)", "MI (A2)", "SOL (A1)"}; // Seri Monitör'de görünecek isimler

constexpr int DOKUNMA_ESIGI = 930; // Değer bu sayının altına düşerse "dokunuldu!" kabul et

unsigned long sonRaporMs = 0; // Seri Monitör'e en son ne zaman yazdığımızı tutar

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_LED, OUTPUT); // Mavi LED'i çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  for (int i = 0; i < 4; i++) { // 4 Makey pad için tek tek dön
    pinMode(MAKEY_PINLER[i], INPUT_PULLUP); // İç pull-up direncini aç (boşta ~1023 okunur)
  } // for döngüsü biter

  Serial.println(F("Ders 04: Makey Dokunmatik Org Hazir!")); // Başlangıç mesajı yaz
  Serial.println(F("Bir elinizle GND pad'ine, digeriyle nesnelere dokunun.")); // Kullanım talimatı ver
  Serial.print(F("Aktif esik degeri: ")); // Eşik başlığını yaz
  Serial.println(DOKUNMA_ESIGI); // Aktif eşik sayısını (930) yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  int enDusukDeger = 1024; // En güçlü dokunuşu bulmak için başlangıçta mümkün olan en büyük sayıyı koy
  int seciliPad = -1; // Henüz hiçbir pad seçilmedi (-1)
  int okumalar[4]; // 4 pad'in ölçülen sayılarını saklayacak liste

  for (int i = 0; i < 4; i++) { // 4 pad'in hepsini sırayla ölç
    okumalar[i] = analogRead(MAKEY_PINLER[i]); // Pin voltajını 0-1023 arasında ölç (meyve dokunuşunu bile yakalar!)
    if (okumalar[i] < DOKUNMA_ESIGI && okumalar[i] < enDusukDeger) { // Eşiğin altındaysa ve şimdiye kadarki en düşükse...
      enDusukDeger = okumalar[i]; // ...en düşük değeri güncelle
      seciliPad = i; // ...çalan pad olarak bunu seç
    } // if bloğu biter
  } // for döngüsü biter

  if (seciliPad >= 0) { // Bir nesneye dokunuluyorsa...
    tone(PIN_BUZZER, NOTALAR[seciliPad]); // ...o nesnenin notasını çal
    digitalWrite(PIN_LED, HIGH); // ...Mavi LED'i yak!
  } else { // Hiçbir şeye dokunulmuyorsa...
    noTone(PIN_BUZZER); // ...buzzer'ı sustur
    digitalWrite(PIN_LED, LOW); // ...Mavi LED'i söndür
  } // if/else bloğu biter

  if (millis() - sonRaporMs >= 250) { // Her 250 ms'de bir ölçüm raporu yaz
    sonRaporMs = millis(); // Zamanlayıcıyı güncelle
    Serial.print(F("Ham[A0,A3,A2,A1]: ")); // Başlık yaz
    for (int i = 0; i < 4; i++) { // 4 ölçümü yan yana yaz
      Serial.print(okumalar[i]); // Pad'in sayısını yaz
      if (i < 3) Serial.print('\t'); // Sonuncusu değilse araya sekme (boşluk) koy
    } // for döngüsü biter
    if (seciliPad >= 0) { // Eğer bir dokunuş varsa...
      Serial.print(F("  --> ")); // ...ok işareti çiz
      Serial.print(ETIKET[seciliPad]); // ...hangi notanın çaldığını yaz
    } // if bloğu biter
    Serial.println(); // Alt satıra geç
  } // rapor if bloğu biter
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `51` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `constexpr uint8_t PIN_BUZZER = 2;` | Buzzer'ın bağlı olduğu pin (2) |
| `9` | `constexpr uint8_t PIN_LED    = 13;` | Mavi LED'in bağlı olduğu pin (13) |
| `11` | `constexpr uint8_t MAKEY_PINLER[4] = {A0, A3, A2, A1};` | 4 dokunmatik Makey pad pini |
| `12` | `constexpr uint16_t NOTALAR[4]     = {262, 294, 330, 392};` | Do, Re, Mi, Sol frekansları |
| `13` | `const char* const ETIKET[4]       = {"DO (A0)", "RE (A3)", "MI (A2)", "SOL (A1)"};` | Seri Monitör'de görünecek isimler |
| `15` | `constexpr int DOKUNMA_ESIGI = 930;` | Değer bu sayının altına düşerse "dokunuldu!" kabul et |
| `17` | `unsigned long sonRaporMs = 0;` | Seri Monitör'e en son ne zaman yazdığımızı tutar |
| `19` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `20` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `21` | `pinMode(PIN_LED, OUTPUT);` | Mavi LED'i çıkış yap |
| `22` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer'ı çıkış yap |
| `24` | `for (int i = 0; i < 4; i++) {` | 4 Makey pad için tek tek dön |
| `25` | `pinMode(MAKEY_PINLER[i], INPUT_PULLUP);` | İç pull-up direncini aç (boşta ~1023 okunur) |
| `26` | `}` | for döngüsü biter |
| `28` | `Serial.println(F("Ders 04: Makey Dokunmatik Org Hazir!"));` | Başlangıç mesajı yaz |
| `29` | `Serial.println(F("Bir elinizle GND pad'ine, digeriyle nesnelere dokunun."));` | Kullanım talimatı ver |
| `30` | `Serial.print(F("Aktif esik degeri: "));` | Eşik başlığını yaz |
| `31` | `Serial.println(DOKUNMA_ESIGI);` | Aktif eşik sayısını (930) yaz |
| `32` | `}` | setup() biter |
| `34` | `void loop() {` | Sürekli tekrar eder |
| `35` | `int enDusukDeger = 1024;` | En güçlü dokunuşu bulmak için başlangıçta mümkün olan en büyük sayıyı koy |
| `36` | `int seciliPad = -1;` | Henüz hiçbir pad seçilmedi (-1) |
| `37` | `int okumalar[4];` | 4 pad'in ölçülen sayılarını saklayacak liste |
| `39` | `for (int i = 0; i < 4; i++) {` | 4 pad'in hepsini sırayla ölç |
| `40` | `okumalar[i] = analogRead(MAKEY_PINLER[i]);` | Pin voltajını 0-1023 arasında ölç (meyve dokunuşunu bile yakalar!) |
| `41` | `if (okumalar[i] < DOKUNMA_ESIGI && okumalar[i] < enDusukDeger) {` | Eşiğin altındaysa ve şimdiye kadarki en düşükse... |
| `42` | `enDusukDeger = okumalar[i];` | ...en düşük değeri güncelle |
| `43` | `seciliPad = i;` | ...çalan pad olarak bunu seç |
| `44` | `}` | if bloğu biter |
| `45` | `}` | for döngüsü biter |
| `47` | `if (seciliPad >= 0) {` | Bir nesneye dokunuluyorsa... |
| `48` | `tone(PIN_BUZZER, NOTALAR[seciliPad]);` | ...o nesnenin notasını çal |
| `49` | `digitalWrite(PIN_LED, HIGH);` | ...Mavi LED'i yak! |
| `50` | `} else {` | Hiçbir şeye dokunulmuyorsa... |
| `51` | `noTone(PIN_BUZZER);` | ...buzzer'ı sustur |
| `52` | `digitalWrite(PIN_LED, LOW);` | ...Mavi LED'i söndür |
| `53` | `}` | if/else bloğu biter |
| `55` | `if (millis() - sonRaporMs >= 250) {` | Her 250 ms'de bir ölçüm raporu yaz |
| `56` | `sonRaporMs = millis();` | Zamanlayıcıyı güncelle |
| `57` | `Serial.print(F("Ham[A0,A3,A2,A1]: "));` | Başlık yaz |
| `58` | `for (int i = 0; i < 4; i++) {` | 4 ölçümü yan yana yaz |
| `59` | `Serial.print(okumalar[i]);` | Pad'in sayısını yaz |
| `60` | `if (i < 3) Serial.print('\t');` | Sonuncusu değilse araya sekme (boşluk) koy |
| `61` | `}` | for döngüsü biter |
| `62` | `if (seciliPad >= 0) {` | Eğer bir dokunuş varsa... |
| `63` | `Serial.print(F("  --> "));` | ...ok işareti çiz |
| `64` | `Serial.print(ETIKET[seciliPad]);` | ...hangi notanın çaldığını yaz |
| `65` | `}` | if bloğu biter |
| `66` | `Serial.println();` | Alt satıra geç |
| `67` | `}` | rapor if bloğu biter |
| `68` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
