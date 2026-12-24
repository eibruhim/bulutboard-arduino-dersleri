/**
 * Ders 02 — Buzzer ile Sesler, Frekanslar ve Melodiler
 *
 * Dahili Buzzer (D2) kullanarak önce frekans taraması (siren),
 * ardından nota dizilerinden oluşan "Neşe'ye Övgü" (Ode to Joy)
 * melodisinin girişini çalar.
 *
 * Donanım: Yalnızca Bulut Board ana kart.
 * Pin:     D2 (PCB baskısı: "2 Buzzer")
 */

constexpr uint8_t PIN_BUZZER = 2;

// Standart müzik nota frekansları (Hz)
#define NOTA_SUS   0
#define NOTA_DO4   262
#define NOTA_RE4   294
#define NOTA_MI4   330
#define NOTA_FA4   349
#define NOTA_SOL4  392
#define NOTA_LA4   440
#define NOTA_SI4   494
#define NOTA_DO5   523

// "Neşe'ye Övgü" melodisi ve her notanın vuruş süresi (ms)
const int melodi[] = {
  NOTA_MI4, NOTA_MI4, NOTA_FA4, NOTA_SOL4,
  NOTA_SOL4, NOTA_FA4, NOTA_MI4, NOTA_RE4,
  NOTA_DO4, NOTA_DO4, NOTA_RE4, NOTA_MI4,
  NOTA_MI4, NOTA_RE4, NOTA_RE4
};

// 4 = dörtlük nota, 2 = ikilik nota, 8 = sekizlik nota
const int vurus[] = {
  4, 4, 4, 4,
  4, 4, 4, 4,
  4, 4, 4, 4,
  3, 8, 2
};

constexpr int TEMPO_MS = 1400; // Birlik nota süresi (küçülünce hızlanır)

void melodiCal() {
  const int notaSayisi = sizeof(melodi) / sizeof(melodi[0]);

  for (int i = 0; i < notaSayisi; i++) {
    int sureMs = TEMPO_MS / vurus[i];

    if (melodi[i] == NOTA_SUS) {
      noTone(PIN_BUZZER);
    } else {
      tone(PIN_BUZZER, melodi[i], sureMs);
    }

    // İki nota arasında nefes payı bırak (%25 daha uzun bekle)
    delay(sureMs * 1.25);
    noTone(PIN_BUZZER);
  }
}

void polisSireni(int tekrar) {
  for (int t = 0; t < tekrar; t++) {
    for (int f = 550; f <= 1100; f += 25) {
      tone(PIN_BUZZER, f);
      delay(12);
    }
    for (int f = 1100; f >= 550; f -= 25) {
      tone(PIN_BUZZER, f);
      delay(12);
    }
  }
  noTone(PIN_BUZZER);
}

void setup() {
  pinMode(PIN_BUZZER, OUTPUT);
  Serial.begin(9600);
  Serial.println(F("Ders 02: Buzzer (D2) - Melodi ve Siren"));
}

void loop() {
  Serial.println(F("Melodi caliniyor..."));
  melodiCal();
  delay(1200);

  Serial.println(F("Siren caliniyor..."));
  polisSireni(2);
  delay(2000);
}
