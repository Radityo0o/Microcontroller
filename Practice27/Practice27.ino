#include <Servo.h>

Servo ser;
int pos = 0;

void setup() {
  ser.attach(8);
}

void loop() {
  for(pos; pos <= 180; pos++){
    ser.write(pos);
    delay(5);
  }
  for(pos = 180; pos >= 0; pos--){
    ser.write(pos);
    delay(5);
  }
}
