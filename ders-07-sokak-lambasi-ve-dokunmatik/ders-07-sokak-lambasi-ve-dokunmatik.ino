/**
 * Ders 07 — Dokunmatik Bulutcuk ile Sokak Lambası ve PWM Dimmer
 *
 * Dokunmatik Bulutcuk sensörüne her dokunduğunuzda (yükselen kenar algılama)
 * Sokak Lambası Bulutcuk 4 kademe arasında geçiş yapar:
 *   Kademe 0: KAPALI      (PWM = 0)
 *   Kademe 1: LOŞ / GECE  (PWM = 45)
 *   Kademe 2: ORTA        (PWM = 130)
 *   Kademe 3: TAM PARLAK  (PWM = 255)
 *
 * Bağlantılar:
 *  - Dokunmatik Bulutcuk    -> Port A (Yeşil, D4)
 *  - Sokak Lambası Bulutcuk -> Port D (Sarı,  D5 - PWM destekli)
 */

constexpr uint8_t PIN_DOKUNMATIK   = 4;  // Port A (Yeşil, D4)
constexpr uint8_t PIN_SOKAK_LAMBA  = 5;  // Port D (Sarı,  D5~ PWM)
constexpr uint8_t PIN_LED_MAVI     = 13;

// Kademelerin PWM parlaklık değerleri (0 - 255)
constexpr uint8_t KADEMELER[4]     = {0, 45, 130, 255};
const char* const KADEME_ADLARI[4] = {"KAPALI", "LOS (%18)", "ORTA (%51)", "TAM (%100)"};

uint8_t aktifKademe = 0;
uint8_t mevcutPwm = 0;
bool oncekiDokunma = false;
unsigned long sonKademeDegisimMs = 0;

void setup() {
  Serial.begin(9600);
  pinMode(PIN_DOKUNMATIK, INPUT);
  pinMode(PIN_SOKAK_LAMBA, OUTPUT);
  pinMode(PIN_LED_MAVI, OUTPUT);

  analogWrite(PIN_SOKAK_LAMBA, 0);
  Serial.println(F("Ders 07: Dokunmatik PWM Sokak Lambasi hazir!"));
  Serial.println(F("Her dokunusta parlaklik degisir: Kapali -> Los -> Orta -> Tam"));
}

void loop() {
  bool simdiDokunma = (digitalRead(PIN_DOKUNMATIK) == HIGH);

  // Yükselen kenar (false -> true): parmağı basılı tutsanız bile tek dokunuş sayar!
  if (simdiDokunma && !oncekiDokunma && (millis() - sonKademeDegisimMs >= 180)) {
    sonKademeDegisimMs = millis();
    aktifKademe = (aktifKademe + 1) % 4;

    Serial.print(F("Kademe: "));
    Serial.print(aktifKademe);
    Serial.print(F(" -> "));
    Serial.print(KADEME_ADLARI[aktifKademe]);
    Serial.print(F(" (PWM="));
    Serial.print(KADEMELER[aktifKademe]);
    Serial.println(')');
  }
  oncekiDokunma = simdiDokunma;

  // Dahili mavi LED dokunma anını anlık göstersin
  digitalWrite(PIN_LED_MAVI, simdiDokunma ? HIGH : LOW);

  // Yumuşak parlaklık geçişi (fade) — gözü yormaz!
  uint8_t hedefPwm = KADEMELER[aktifKademe];
  if (mevcutPwm < hedefPwm) mevcutPwm++;
  else if (mevcutPwm > hedefPwm) mevcutPwm--;

  analogWrite(PIN_SOKAK_LAMBA, mevcutPwm);
  delay(5);
}
