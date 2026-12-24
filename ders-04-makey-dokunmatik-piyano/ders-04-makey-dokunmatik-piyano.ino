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
