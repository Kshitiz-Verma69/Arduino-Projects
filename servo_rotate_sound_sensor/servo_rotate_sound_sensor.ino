/*
  Clap‑controlled Servo
  ─────────────────────
  • Sound‑sensor D0  → Arduino D2   (INT0)
  • VCC              → 5 V
  • GND              → GND

  • Servo signal     → D9           (PWM pin)
  • Servo V+         → 5 V (preferably a separate 5 V/1 A source)
  • Servo GND        → GND  ← tie grounds together

  One clap  = servo moves to 90°  (“ON”)
  Next clap = servo returns to 0° (“OFF”)
*/

#include <Servo.h>

const byte soundPin  = 2;    // D0 from sound sensor
const byte servoPin  = 9;    // PWM pin for hobby servo
const unsigned long debounce = 200;   // ignore spikes within 200 ms

Servo myServo;
bool  servoOn = false;       // current state: OFF at start

volatile bool clapFlag  = false;      // set by ISR
unsigned long lastClap  = 0;          // time‑stamp for debounce

// ---------- Interrupt Service Routine ----------
void onClap()              // no IRAM_ATTR on AVR boards
{
  unsigned long now = millis();
  if (now - lastClap > debounce) {
    clapFlag = true;
    lastClap = now;
  }
}

void setup()
{
  pinMode(soundPin, INPUT);         // sensor already drives a clean HIGH/LOW
  attachInterrupt(digitalPinToInterrupt(soundPin), onClap, RISING);

  myServo.attach(servoPin);
  myServo.write(0);                 // start at 0°  (OFF position)
}

void loop()
{
  if (clapFlag) {                   // handled in main loop (not in ISR)
    clapFlag = false;

    servoOn = !servoOn;             // toggle state
    if (servoOn) {
      myServo.write(90);            // ON position (adjust angle as needed)
    } else {
      myServo.write(0);             // OFF position
    }
  }
}
