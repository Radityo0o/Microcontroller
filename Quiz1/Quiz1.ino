#define ledGreen  2
#define ledYellow 3
#define ledRed    4
#define pbA       8
#define pbRS      9
#define pbB       10

int valRS, val1, val2, valA, valB;

void setup() {
  pinMode(ledGreen, OUTPUT);
  pinMode(ledYellow, OUTPUT);
  pinMode(ledRed, OUTPUT);

  pinMode(pbA, INPUT);
  pinMode(pbRS, INPUT);
  pinMode(pbB, INPUT);
}

void loop() {
  val1 = digitalRead(pbRS);

  if ((val1 == HIGH) && (val2 == LOW)) {
    valRS = 1 - valRS;
  }

  val2 = val1;

  if (valRS == 1) {
    digitalWrite(ledRed, HIGH);
    delay(200);
    digitalWrite(ledRed, LOW);
    delay(200);
    digitalWrite(ledYellow, HIGH);
    delay(200);
    digitalWrite(ledYellow, LOW);
    delay(200);
    digitalWrite(ledGreen, HIGH);
    delay(200);
    digitalWrite(ledGreen, LOW);
    delay(200);
  } else {
    digitalWrite(ledRed, LOW);
    digitalWrite(ledYellow, LOW);
    digitalWrite(ledGreen, LOW);
  }
}
