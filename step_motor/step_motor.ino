#include <Stepper.h>

// 2048 steps per revolution (depends on stepper)
const int stepsPerRevolution = 2048;

// IN1-IN4 connected to D8-D11
Stepper myStepper(stepsPerRevolution, 8, 10, 9, 11);  // Note: 2nd and 3rd are swapped

void setup() {
  myStepper.setSpeed(15);  // 15 RPM
}

void loop() {
  myStepper.step(stepsPerRevolution);   // One full rotation
  delay(1000);
  myStepper.step(-stepsPerRevolution);  // One full reverse rotation
  delay(1000);
}
