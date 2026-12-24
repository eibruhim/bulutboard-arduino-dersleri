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
