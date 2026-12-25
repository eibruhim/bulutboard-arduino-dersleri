/**
 * Ders 07 — Dokunmatik Bulutcuk ile Sokak Lambası ve PWM Dimmer
 *
 * Dokunmatik sensöre her dokunuşta sokak lambası 4 parlaklık kademesi
 * arasında yumuşakça geçiş yapar: Kapalı -> Loş -> Orta -> Tam -> Kapalı.
 */

constexpr uint8_t PIN_DOKUNMATIK   = 4; // Dokunmatik Bulutcuk pini (Port A = 4)
constexpr uint8_t PIN_SOKAK_LAMBA  = 5; // Sokak Lambası Bulutcuk pini (Port D = 5, PWM destekli)
constexpr uint8_t PIN_LED_MAVI     = 13; // Kart üzerindeki Mavi LED pini (13)

constexpr uint8_t KADEMELER[4]     = {0, 45, 130, 255}; // 4 parlaklık seviyesi (0=kapalı, 255=en parlak)
const char* const KADEME_ADLARI[4] = {"KAPALI", "LOS (%18)", "ORTA (%51)", "TAM (%100)"}; // Kademelerin isimleri

uint8_t aktifKademe = 0; // Şu an seçili olan kademe (başta 0 = KAPALI)
uint8_t mevcutPwm = 0; // Lambanın o anki yumuşak parlaklık değeri
bool oncekiDokunma = false; // Bir önceki turda dokunuluyor muydu? (kenar algılama için)
unsigned long sonKademeDegisimMs = 0; // En son ne zaman kademe değiştirdiğimizi tutar

void setup() { // Kart açılınca 1 kere çalışır
  Serial.begin(9600); // Bilgisayarla 9600 hızında yazışmayı başlat
  pinMode(PIN_DOKUNMATIK, INPUT); // Dokunmatik sensör pinini giriş yap
  pinMode(PIN_SOKAK_LAMBA, OUTPUT); // Sokak lambası pinini çıkış yap
  pinMode(PIN_LED_MAVI, OUTPUT); // Mavi LED pinini çıkış yap

  analogWrite(PIN_SOKAK_LAMBA, 0); // Başlangıçta lambayı tamamen kapalı tut
  Serial.println(F("Ders 07: Dokunmatik PWM Sokak Lambasi hazir!")); // Açılış mesajı
  Serial.println(F("Her dokunusta parlaklik degisir: Kapali -> Los -> Orta -> Tam")); // Talimat yaz
} // setup() biter

void loop() { // Sürekli tekrar eder
  bool simdiDokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH); // Sensöre şu an dokunuluyor mu?

  if (simdiDokunma && !oncekiDokunma && (millis() - sonKademeDegisimMs >= 180)) { // Sadece ilk dokunuş anında (yükselen kenar) çalış!
    sonKademeDegisimMs = millis(); // Son değişim saatini kaydet
    aktifKademe = (aktifKademe + 1) % 4; // Kademeyi 1 artır; 4 olunca 0'a sar

    Serial.print(F("Kademe: ")); // "Kademe: " yaz
    Serial.print(aktifKademe); // Kademe numarasını yaz
    Serial.print(F(" -> ")); // Ok işareti çiz
    Serial.print(KADEME_ADLARI[aktifKademe]); // Kademenin Türkçe adını yaz
    Serial.print(F(" (PWM=")); // PWM etiketini yaz
    Serial.print(KADEMELER[aktifKademe]); // Parlaklık sayısını yaz
    Serial.println(')'); // Parantezi kapatıp alt satıra geç
  } // dokunma if bloğu biter
  oncekiDokunma = simdiDokunma; // Bu turun dokunma bilgisini bir sonraki tur için sakla

  digitalWrite(PIN_LED_MAVI, simdiDokunma ? HIGH : LOW); // Dokunulduğu sürece Mavi LED'i yak

  uint8_t hedefPwm = KADEMELER[aktifKademe]; // Ulaşmak istediğimiz parlaklık hedefi
  if (mevcutPwm < hedefPwm) mevcutPwm++; // Daha sönükse parlaklığı 1 artır
  else if (mevcutPwm > hedefPwm) mevcutPwm--; // Daha parlaksa parlaklığı 1 azalt

  analogWrite(PIN_SOKAK_LAMBA, mevcutPwm); // Yeni yumuşak parlaklığı lambaya uygula
  delay(5); // Her adım arası 5 ms bekle ki geçiş gözü yormadan yumuşak olsun
} // loop() biter
