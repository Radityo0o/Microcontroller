const int doPin = 8;
const int anPin = A0;
const int ledPin = 10;
int digitalVal;
int analogVal;

void setup() {
  pinMode(doPin, INPUT);
  pinMode(anPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalVal = digitalRead(doPin);
  analogVal = analogRead(anPin);

  Serial.print("Analog Value: ");
  Serial.print(analogVal);

  Serial.print("\tSensor Status: ");

  if (digitalVal == HIGH) {
    Serial.print("Active\n");
    digitalWrite(ledPin, HIGH);
  }
  else {
    Serial.print("Inactive\n");
    digitalWrite(ledPin, LOW);
  }
}
