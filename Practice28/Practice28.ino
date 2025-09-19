#include <Servo.h>

Servo servo;

void setup() {
  Serial.begin(9600);
  servo.attach(8);
}

void loop() {
  int potVal = analogRead(A0);
  int angle = map(potVal, 0, 1023, 0, 180);
  servo.write(angle);

  Serial.print("Analog: ");
  Serial.print(potVal);
  Serial.print(", Angle: ");
  Serial.println(angle);
  delay(5);
}
