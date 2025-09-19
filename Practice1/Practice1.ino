const int ledPin[] = {2, 3, 4};
#define pbPin 7
int val, val1, val2 = 0;

void setup() {
  // put your setup code here, to run once:
  for (int i = 0; i < 3; i++) {
    pinMode(ledPin[i], OUTPUT);
  }
  pinMode(pbPin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  val1 = digitalRead(pbPin);
  if (val1 == HIGH && val2 == LOW) {
    val = 1 - val;
    delay(200);
  }

  val2 = val1;

  if (val == 1) {
    for (int i = 0; i < 3; i++) {
      digitalWrite(ledPin[i], HIGH);
    }
  }
  else {
    for (int i = 0; i < 3; i++) {
      digitalWrite(ledPin[i], LOW);
    }
  }
}
