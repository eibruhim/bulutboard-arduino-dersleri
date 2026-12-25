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

## 💻 Tam Arduino Kodu (Her Satırı Açıklamalı!)

📄 Doğrudan dosya: [ders-02-buzzer-melodi.ino](ders-02-buzzer-melodi.ino)

```cpp
/**
 * Ders 02 — Buzzer ile Sesler, Frekanslar ve Melodiler
 *
 * Dahili buzzer'ı (D2) kullanarak önce "Neşe'ye Övgü" melodisini,
 * ardından yukarı-aşağı inip çıkan polis sireni sesini çalar.
 */

constexpr uint8_t PIN_BUZZER = 2; // Kart üzerindeki buzzer'ın pin numarası (2)

#define NOTA_SUS   0 // Sessizlik (hiç ses çıkmasın)
#define NOTA_DO4   262 // Orta Do notasının saniyedeki titreşim sayısı (Hz)
#define NOTA_RE4   294 // Re notasının frekansı (Hz)
#define NOTA_MI4   330 // Mi notasının frekansı (Hz)
#define NOTA_FA4   349 // Fa notasının frekansı (Hz)
#define NOTA_SOL4  392 // Sol notasının frekansı (Hz)
#define NOTA_LA4   440 // La notasının frekansı (Hz)
#define NOTA_SI4   494 // Si notasının frekansı (Hz)
#define NOTA_DO5   523 // İnce Do notasının frekansı (Hz)

const int melodi[] = { // Çalacağımız şarkının notalarını sırayla tutan dizi (dolap)
  NOTA_MI4, NOTA_MI4, NOTA_FA4, NOTA_SOL4, // 1. ölçü: Mi - Mi - Fa - Sol
  NOTA_SOL4, NOTA_FA4, NOTA_MI4, NOTA_RE4, // 2. ölçü: Sol - Fa - Mi - Re
  NOTA_DO4, NOTA_DO4, NOTA_RE4, NOTA_MI4, // 3. ölçü: Do - Do - Re - Mi
  NOTA_MI4, NOTA_RE4, NOTA_RE4 // 4. ölçü: Mi - Re - Re
}; // melodi dizisi burada biter

const int vurus[] = { // Her notanın ne kadar süreceğini tutan dizi (büyük sayı = kısa nota)
  4, 4, 4, 4, // İlk 4 nota: dörtlük (orta uzunluk)
  4, 4, 4, 4, // İkinci 4 nota: dörtlük
  4, 4, 4, 4, // Üçüncü 4 nota: dörtlük
  3, 8, 2 // Son 3 nota: biraz uzun, kısa, en uzun
}; // vurus dizisi burada biter

constexpr int TEMPO_MS = 1400; // Şarkının hız ayarı (küçültürsen şarkı hızlanır!)

void melodiCal() { // Dizi içindeki tüm notaları sırayla çalan fonksiyon
  const int notaSayisi = sizeof(melodi) / sizeof(melodi[0]); // Toplam kaç nota olduğunu otomatik hesapla

  for (int i = 0; i < notaSayisi; i++) { // 0'dan başlayıp son notaya kadar tek tek ilerle
    int sureMs = TEMPO_MS / vurus[i]; // Bu notanın kaç milisaniye çalacağını hesapla

    if (melodi[i] == NOTA_SUS) { // Eğer sıradaki nota "sus" (sessizlik) ise...
      noTone(PIN_BUZZER); // ...buzzer'ı sustur
    } else { // Gerçek bir notaysa...
      tone(PIN_BUZZER, melodi[i], sureMs); // ...o notanın frekansını hesaplanan süre boyunca çal
    } // if/else bloğu biter

    delay(sureMs * 1.25); // İki nota birbirine karışmasın diye biraz daha uzun bekle
    noTone(PIN_BUZZER); // Notalar arasında temiz bir kesme yap
  } // for döngüsü biter
} // melodiCal() fonksiyonu biter

void polisSireni(int tekrar) { // Verilen sayı kadar polis sireni çalan fonksiyon
  for (int t = 0; t < tekrar; t++) { // Sireni kaç kez tekrarlayacaksak o kadar dön
    for (int f = 550; f <= 1100; f += 25) { // Sesi 550 Hz'den 1100 Hz'e 25'er artırarak incelt
      tone(PIN_BUZZER, f); // Yeni frekansta ses çıkar
      delay(12); // Her adımda 12 ms bekle ki kayan ses gibi duyulsun
    } // Yukarı çıkan döngü biter
    for (int f = 1100; f >= 550; f -= 25) { // Sesi 1100 Hz'den 550 Hz'e 25'er azaltarak kalınlaştır
      tone(PIN_BUZZER, f); // Yeni frekansta ses çıkar
      delay(12); // Her adımda 12 ms bekle
    } // Aşağı inen döngü biter
  } // Tekrar döngüsü biter
  noTone(PIN_BUZZER); // Siren bitince sesi tamamen kapat
} // polisSireni() fonksiyonu biter

void setup() { // Kart açılınca 1 kere çalışır
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer pinini çıkış olarak ayarla
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  Serial.println(F("Ders 02: Buzzer (D2) - Melodi ve Siren")); // Ders başlığını yazdır
} // setup() biter

void loop() { // Sonsuza kadar tekrar eder
  Serial.println(F("Melodi caliniyor...")); // Melodi başladığını ekrana yaz
  melodiCal(); // Neşe'ye Övgü melodisini çal
  delay(1200); // 1.2 saniye bekle

  Serial.println(F("Siren caliniyor...")); // Siren başladığını ekrana yaz
  polisSireni(2); // 2 tur polis sireni çal
  delay(2000); // 2 saniye dinlen ve yeniden başla
} // loop() biter
```

## 🔎 Satır Satır Kod Rehberi (Hiçbir Satır Atlanmadı — `62` Satır!)

Aşağıdaki tabloda koddaki **her bir satırın** sade Türkçesi sırasıyla yazılıdır. Takıldığın bir kelime olursa [🧸 Çocuk Sözlüğü](../docs/COCUKLAR_ICIN_SOZLUK.md) ve kırmızı hata çıkarsa [🧯 Kırmızı Yazı Çevirmeni](../docs/EKRAN_VE_HATA_MESAJLARI.md) sayfasına bakabilirsin!

| Satır | Kod | Bu Satır Ne Yapıyor? |
| ---: | --- | --- |
| `8` | `constexpr uint8_t PIN_BUZZER = 2;` | Kart üzerindeki buzzer'ın pin numarası (2) |
| `10` | `#define NOTA_SUS   0` | Sessizlik (hiç ses çıkmasın) |
| `11` | `#define NOTA_DO4   262` | Orta Do notasının saniyedeki titreşim sayısı (Hz) |
| `12` | `#define NOTA_RE4   294` | Re notasının frekansı (Hz) |
| `13` | `#define NOTA_MI4   330` | Mi notasının frekansı (Hz) |
| `14` | `#define NOTA_FA4   349` | Fa notasının frekansı (Hz) |
| `15` | `#define NOTA_SOL4  392` | Sol notasının frekansı (Hz) |
| `16` | `#define NOTA_LA4   440` | La notasının frekansı (Hz) |
| `17` | `#define NOTA_SI4   494` | Si notasının frekansı (Hz) |
| `18` | `#define NOTA_DO5   523` | İnce Do notasının frekansı (Hz) |
| `20` | `const int melodi[] = {` | Çalacağımız şarkının notalarını sırayla tutan dizi (dolap) |
| `21` | `NOTA_MI4, NOTA_MI4, NOTA_FA4, NOTA_SOL4,` | 1. ölçü: Mi - Mi - Fa - Sol |
| `22` | `NOTA_SOL4, NOTA_FA4, NOTA_MI4, NOTA_RE4,` | 2. ölçü: Sol - Fa - Mi - Re |
| `23` | `NOTA_DO4, NOTA_DO4, NOTA_RE4, NOTA_MI4,` | 3. ölçü: Do - Do - Re - Mi |
| `24` | `NOTA_MI4, NOTA_RE4, NOTA_RE4` | 4. ölçü: Mi - Re - Re |
| `25` | `};` | melodi dizisi burada biter |
| `27` | `const int vurus[] = {` | Her notanın ne kadar süreceğini tutan dizi (büyük sayı = kısa nota) |
| `28` | `4, 4, 4, 4,` | İlk 4 nota: dörtlük (orta uzunluk) |
| `29` | `4, 4, 4, 4,` | İkinci 4 nota: dörtlük |
| `30` | `4, 4, 4, 4,` | Üçüncü 4 nota: dörtlük |
| `31` | `3, 8, 2` | Son 3 nota: biraz uzun, kısa, en uzun |
| `32` | `};` | vurus dizisi burada biter |
| `34` | `constexpr int TEMPO_MS = 1400;` | Şarkının hız ayarı (küçültürsen şarkı hızlanır!) |
| `36` | `void melodiCal() {` | Dizi içindeki tüm notaları sırayla çalan fonksiyon |
| `37` | `const int notaSayisi = sizeof(melodi) / sizeof(melodi[0]);` | Toplam kaç nota olduğunu otomatik hesapla |
| `39` | `for (int i = 0; i < notaSayisi; i++) {` | 0'dan başlayıp son notaya kadar tek tek ilerle |
| `40` | `int sureMs = TEMPO_MS / vurus[i];` | Bu notanın kaç milisaniye çalacağını hesapla |
| `42` | `if (melodi[i] == NOTA_SUS) {` | Eğer sıradaki nota "sus" (sessizlik) ise... |
| `43` | `noTone(PIN_BUZZER);` | ...buzzer'ı sustur |
| `44` | `} else {` | Gerçek bir notaysa... |
| `45` | `tone(PIN_BUZZER, melodi[i], sureMs);` | ...o notanın frekansını hesaplanan süre boyunca çal |
| `46` | `}` | if/else bloğu biter |
| `48` | `delay(sureMs * 1.25);` | İki nota birbirine karışmasın diye biraz daha uzun bekle |
| `49` | `noTone(PIN_BUZZER);` | Notalar arasında temiz bir kesme yap |
| `50` | `}` | for döngüsü biter |
| `51` | `}` | melodiCal() fonksiyonu biter |
| `53` | `void polisSireni(int tekrar) {` | Verilen sayı kadar polis sireni çalan fonksiyon |
| `54` | `for (int t = 0; t < tekrar; t++) {` | Sireni kaç kez tekrarlayacaksak o kadar dön |
| `55` | `for (int f = 550; f <= 1100; f += 25) {` | Sesi 550 Hz'den 1100 Hz'e 25'er artırarak incelt |
| `56` | `tone(PIN_BUZZER, f);` | Yeni frekansta ses çıkar |
| `57` | `delay(12);` | Her adımda 12 ms bekle ki kayan ses gibi duyulsun |
| `58` | `}` | Yukarı çıkan döngü biter |
| `59` | `for (int f = 1100; f >= 550; f -= 25) {` | Sesi 1100 Hz'den 550 Hz'e 25'er azaltarak kalınlaştır |
| `60` | `tone(PIN_BUZZER, f);` | Yeni frekansta ses çıkar |
| `61` | `delay(12);` | Her adımda 12 ms bekle |
| `62` | `}` | Aşağı inen döngü biter |
| `63` | `}` | Tekrar döngüsü biter |
| `64` | `noTone(PIN_BUZZER);` | Siren bitince sesi tamamen kapat |
| `65` | `}` | polisSireni() fonksiyonu biter |
| `67` | `void setup() {` | Kart açılınca 1 kere çalışır |
| `68` | `pinMode(PIN_BUZZER, OUTPUT);` | Buzzer pinini çıkış olarak ayarla |
| `69` | `Serial.begin(9600);` | Bilgisayarla 9600 hızında yazışmayı başlat |
| `70` | `Serial.println(F("Ders 02: Buzzer (D2) - Melodi ve Siren"));` | Ders başlığını yazdır |
| `71` | `}` | setup() biter |
| `73` | `void loop() {` | Sonsuza kadar tekrar eder |
| `74` | `Serial.println(F("Melodi caliniyor..."));` | Melodi başladığını ekrana yaz |
| `75` | `melodiCal();` | Neşe'ye Övgü melodisini çal |
| `76` | `delay(1200);` | 1.2 saniye bekle |
| `78` | `Serial.println(F("Siren caliniyor..."));` | Siren başladığını ekrana yaz |
| `79` | `polisSireni(2);` | 2 tur polis sireni çal |
| `80` | `delay(2000);` | 2 saniye dinlen ve yeniden başla |
| `81` | `}` | loop() biter |

> 🏅 **İpucu:** Bu projeyi kartına yükleyip çalıştırdıysan [Rozet ve İlerleme Kartı](../docs/ROZET_VE_ILERLEME_KARTI.md) üzerinden rozetini işaretlemeyi unutma!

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
