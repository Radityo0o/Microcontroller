#define led1 2
#define led2 3
#define led3 4
#define pbPin 7

int val, val1, val2 = 0;

void setup() {
  // put your setup code here, to run once:
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(pbPin, INPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  val1 = digitalRead(pbPin);
  if ((val1 == LOW) && (val2 == HIGH)) {
    val = 1 - val;
    delay(200);
  }

  val2 = val1;

  if (val == 1) {
    digitalWrite(led1, HIGH);
    digitalWrite(led2, HIGH);
    digitalWrite(led3, HIGH);
  } else {
    digitalWrite(led1, LOW);
    digitalWrite(led2, LOW);
    digitalWrite(led3, LOW);
  }
}
