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
