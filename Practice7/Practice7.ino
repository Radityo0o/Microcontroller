#define BUZZER_PIN 11

#define NOTE_C4  262
#define NOTE_D4  294
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_D5  587
#define NOTE_E5  659
#define NOTE_G5  784

int nada[] = {
  NOTE_E4, NOTE_E4, NOTE_G4, NOTE_A4,
  NOTE_G4, NOTE_E4, NOTE_E4, NOTE_D4,
  NOTE_G4, NOTE_A4, NOTE_B4, NOTE_A4
};

int durasi[] = {
  4, 4, 4, 4, 
  4, 4, 4, 4,
  4, 4, 4, 4
};

int total_nada = sizeof(nada) / sizeof(nada[0]);

void setup() {
}

void loop() {
  for (int i = 0; i < total_nada; i++) {
    int noteDuration = 1000 / durasi[i];
    tone(BUZZER_PIN, nada[i], noteDuration);
    delay(noteDuration * 1.3);
    noTone(BUZZER_PIN);
  }

  delay(2000);
}
