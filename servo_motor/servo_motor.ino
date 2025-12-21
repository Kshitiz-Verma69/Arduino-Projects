#include <Servo.h>

Servo myServo; // create servo object

void setup() {
  myServo.attach(9); // connect servo signal wire to pin 9
}

void loop() {
  // Rotate from 0° to 180°
  for (int angle = 0; angle <= 180; angle++) {
    myServo.write(angle);
    delay(10); // controls speed (adjust if needed)
  }

  delay(500); // pause at end

  // Rotate back from 180° to 0°
  for (int angle = 180; angle >= 0; angle--) {
    myServo.write(angle);
    delay(10);
  }

  delay(500); // pause at end
}
