/**
 * Ders 01 — Merhaba Dünya: Mavi LED ve Zamanlama (Mors SOS)
 *
 * Dahili Mavi LED'i (D13) yakıp söndürerek uluslararası
 * yardım işareti olan SOS (. . .  - - -  . . .) gönderir!
 */

constexpr uint8_t PIN_MAVI_LED = 13; // Kart üzerindeki Mavi LED'in pin numarası (13)

constexpr int NOKTA_MS       = 200; // Kısa ışık (nokta '.') ne kadar yanacak? 200 milisaniye
constexpr int CIZGI_MS       = 600; // Uzun ışık (çizgi '-') 3 kat uzun: 600 milisaniye
constexpr int HARF_ARASI_MS  = 600; // Bir harften diğerine geçerken beklenecek süre
constexpr int KELIME_ARASI_MS = 1800; // SOS bitince baştan başlamadan önce 1.8 saniye dinlen

void sinyalVer(int sureMs) { // LED'i verilen süre kadar yakıp söndüren kendi komutumuz (fonksiyon)
  digitalWrite(PIN_MAVI_LED, HIGH); // 13. pine 5V gönder -> Mavi LED YANAR!
  delay(sureMs); // İstenen süre (nokta=200 ms, çizgi=600 ms) boyunca açık tut
  digitalWrite(PIN_MAVI_LED, LOW); // 13. pini 0V yap -> Mavi LED SÖNER!
  delay(NOKTA_MS); // Aynı harfteki iki işaret arasında kısa bir nefes boşluğu bırak
} // sinyalVer() fonksiyonu burada biter

void harfS() { // Mors alfabesinde "S" harfi (3 kısa nokta) yollayan fonksiyon
  for (int i = 0; i < 3; i++) { // 3 kere dönen sayıcı: i önce 0, sonra 1, sonra 2 olur
    sinyalVer(NOKTA_MS); // Her dönüşte 1 kısa nokta ışığı gönder
  } // for döngüsü biter
} // harfS() fonksiyonu burada biter

void harfO() { // Mors alfabesinde "O" harfi (3 uzun çizgi) yollayan fonksiyon
  for (int i = 0; i < 3; i++) { // 3 kere dönen sayıcı
    sinyalVer(CIZGI_MS); // Her dönüşte 1 uzun çizgi ışığı gönder
  } // for döngüsü biter
} // harfO() fonksiyonu burada biter

void setup() { // Kart açıldığında yalnızca 1 kere çalışan hazırlık bölümü
  pinMode(PIN_MAVI_LED, OUTPUT); // 13. pini dışarıya elektrik verecek (çıkış) olarak ayarla

  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  Serial.println(F("Ders 01: Mavi LED (D13) - Mors SOS basladi!")); // Seri Monitör'e başlangıç mesajı yaz
} // setup() burada biter

void loop() { // Kart açıkken sonsuza kadar tekrar eden ana bölüm
  Serial.println(F("S (. . .)")); // Ekranda hangi harfi gönderdiğimizi göster: S
  harfS(); // LED ile 3 kısa nokta gönder (S)
  delay(HARF_ARASI_MS); // Sonraki harfe geçmeden önce kısa bir boşluk bırak

  Serial.println(F("O (- - -)")); // Ekranda hangi harfi gönderdiğimizi göster: O
  harfO(); // LED ile 3 uzun çizgi gönder (O)
  delay(HARF_ARASI_MS); // Sonraki harfe geçmeden önce kısa bir boşluk bırak

  Serial.println(F("S (. . .)")); // Ekranda hangi harfi gönderdiğimizi göster: S
  harfS(); // LED ile 3 kısa nokta daha gönder (S)

  Serial.println(F("--- Bekleniyor ---")); // SOS tamamlandı, bekleme başladığını yaz
  delay(KELIME_ARASI_MS); // Bir sonraki SOS için 1.8 saniye bekle
} // loop() biter ve hemen yeniden başlar
