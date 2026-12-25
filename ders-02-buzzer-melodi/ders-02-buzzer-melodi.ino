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
