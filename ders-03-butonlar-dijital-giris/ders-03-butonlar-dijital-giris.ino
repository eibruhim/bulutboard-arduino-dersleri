/**
 * Ders 03 — 4 Yön Butonu ile Dijital Giriş, Debounce ve Mini Piyano
 *
 * Renkli 4 butona basınca Do, Re, Mi, Sol notalarını çalar
 * ve titrek düğme arkını (debounce) temizleyerek gerçek basış sayısını sayar.
 */

constexpr uint8_t PIN_BUZZER  = 2; // Buzzer'ın bağlı olduğu pin (2)
constexpr uint8_t PIN_LED     = 13; // Mavi LED'in bağlı olduğu pin (13)

constexpr uint8_t BTN_PINLER[4]  = {A0, A3, A2, A1}; // 4 butonun pinleri: Yeşil, Sarı, Kırmızı, Mavi
constexpr uint16_t NOTALAR[4]    = {262, 294, 330, 392}; // Her butona düşen nota: Do, Re, Mi, Sol
const char* const BTN_ISIM[4]    = {"YESIL (DO)", "SARI (RE)", "KIRMIZI (MI)", "MAVI (SOL)"}; // Ekranda yazacak isimler

constexpr bool BASILI_SEVIYE = LOW; // INPUT_PULLUP kullandığımız için butona basınca pin LOW (0) olur

bool sonDurum[4]              = {false, false, false, false}; // Her butonun bir önceki anlık okuması
bool kararliDurum[4]          = {false, false, false, false}; // Titremesi temizlenmiş gerçek (kararlı) durumu
unsigned long sonDegisimMs[4] = {0, 0, 0, 0}; // Her butonun en son ne zaman değiştiğini tutan saatler
constexpr unsigned long DEBOUNCE_MS = 25; // Düğme 25 ms sabit kalırsa "gerçekten basıldı" say

unsigned long toplamBasma = 0; // Toplam kaç kez butona basıldığını sayan kutu

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_LED, OUTPUT); // Mavi LED'i çıkış yap
  pinMode(PIN_BUZZER, OUTPUT); // Buzzer'ı çıkış yap

  for (int i = 0; i < 4; i++) { // 0, 1, 2, 3 -> 4 buton için tek tek dön
    pinMode(BTN_PINLER[i], INPUT_PULLUP); // Her butonu iç yay dirençli giriş olarak ayarla
  } // for döngüsü biter

  Serial.println(F("Ders 03: 4 Butonlu Mini Piyano hazir!")); // Açılış mesajını yaz
  Serial.println(F("Yesil=DO, Sari=RE, Kirmizi=MI, Mavi=SOL")); // Hangi rengin hangi nota olduğunu göster
} // setup() biter

void loop() { // Sürekli tekrar eder
  int calanIndeks = -1; // Şu an hiçbir tuş çalmıyorsa -1 olarak tut
  unsigned long simdi = millis(); // Kartın kol saatinden şu anki milisaniyeyi oku

  for (int i = 0; i < 4; i++) { // 4 butonun hepsini sırayla kontrol et
    bool anlikBasili = (digitalRead(BTN_PINLER[i]) == BASILI_SEVIYE); // Bu buton şu an basılı mı? (true/false)

    if (anlikBasili != sonDurum[i]) { // Butonun okuması bir öncekinden farklıysa (titredi veya basıldı)...
      sonDegisimMs[i] = simdi; // ...kronometreyi sıfırla (25 ms yeniden başlasın)
      sonDurum[i] = anlikBasili; // ...yeni anlık durumu hafızaya yaz
    } // if bloğu biter

    if ((simdi - sonDegisimMs[i]) >= DEBOUNCE_MS && anlikBasili != kararliDurum[i]) { // 25 ms sabit kaldıysa ve durum gerçekten değiştiyse...
      kararliDurum[i] = anlikBasili; // ...yeni kararlı durumu kabul et!

      if (kararliDurum[i]) { // Eğer bu değişim "bırakma" değil "basma" ise...
        toplamBasma++; // ...toplam basış sayısını 1 artır
        Serial.print(F("Basildi: ")); // "Basildi: " yaz
        Serial.print(BTN_ISIM[i]); // Hangi renk butona basıldığını yaz
        Serial.print(F(" | Toplam: ")); // " | Toplam: " yaz
        Serial.println(toplamBasma); // Güncel sayacı yazıp alt satıra geç
      } // iç if bloğu biter
    } // debounce if bloğu biter

    if (kararliDurum[i]) { // Eğer bu buton şu an basılı tutuluyorsa...
      calanIndeks = i; // ...çalacak notanın sırasını kaydet
    } // if bloğu biter
  } // 4 butonluk for döngüsü biter

  if (calanIndeks >= 0) { // En az bir tuşa basılıyorsa...
    tone(PIN_BUZZER, NOTALAR[calanIndeks]); // ...o tuşun notasını çal
    digitalWrite(PIN_LED, HIGH); // ...Mavi LED'i yak!
  } else { // Hiçbir tuşa basılmıyorsa...
    noTone(PIN_BUZZER); // ...buzzer'ı sustur
    digitalWrite(PIN_LED, LOW); // ...Mavi LED'i söndür
  } // if/else bloğu biter
} // loop() biter
