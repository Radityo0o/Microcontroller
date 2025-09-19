const int buzzer = 7;
int i = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(buzzer, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  while (i < 2) {
    tone(buzzer, 1000);
    delay(85);
    noTone(buzzer);
    delay(85);
    i++;
  }
}
