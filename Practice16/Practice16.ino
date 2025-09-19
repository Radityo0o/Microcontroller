#define ledPin 2
int data1;
int data2;

void setup() {
  Serial.begin(9600);

  pinMode(ledPin, OUTPUT);
}

void loop() {
  data1 = analogRead(A0);

  data2 = map(data1, 0, 1023, 0, 255);

  Serial.print("data 1: ");
  Serial.print(data1);
  Serial.print(", data 2: ");
  Serial.println(data2);

  analogWrite(2, data2);
}
