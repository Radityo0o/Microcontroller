#include <AccelStepper.h>

// Define motor interface type
#define MOTOR_INTERFACE_TYPE 4  // 4 pins in full-step mode

// Create an instance of AccelStepper
// Pins: IN1=2, IN2=4, IN3=3, IN4=5 (same as your original)
AccelStepper stepper(MOTOR_INTERFACE_TYPE, 2, 4, 3, 5);

int Pval = 0;
int potVal = 0;

void setup() {
  Serial.begin(9600);
  stepper.setMaxSpeed(1500.0);  // Set max speed (steps per second)
  stepper.setAcceleration(500.0); // Set acceleration (steps per second^2)
}

void loop() {
  potVal = map(analogRead(A0), 0, 1023, 0, 500);

  if (potVal > Pval) {
    stepper.move(10);
  } else if (potVal < Pval) {
    stepper.move(-10);
  }

  Pval = potVal;

  // Run the motor to execute the move
  stepper.run();

  Serial.println(Pval); // for debugging
}
