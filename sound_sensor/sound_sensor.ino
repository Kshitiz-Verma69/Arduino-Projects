/*
  Clap‑to‑toggle LED  —  DIGITAL D0 version
  Works on Uno / Nano / Mega / Leonardo, etc.

  ┌─ Sound‑Sensor ─┐   ┌─ Arduino ─┐
  │   VCC  ────────┼──► 5 V
  │   GND  ────────┼──► GND
  │   D0   ────────┼──► D2   (INT0)   <‑‑ this sketch uses the digital output
  └────────────────┘

  An LED is driven from pin 13 (built‑in LED on most boards).
*/

const byte soundPin = 2;        // D0 from KY‑038 / KY‑037, etc.
const byte ledPin   = 11;       // built‑in LED or external LED +‑‑220 Ω‑‑GND

bool ledState = false;          // current LED state

volatile bool clapFlag = false; // set by ISR, checked in loop()
unsigned long lastClap = 0;     // for basic “debounce”
const unsigned long debounce = 200;  // ms to ignore extra spikes

// ---------- Interrupt Service Routine ----------
void onClap()                   
{
  unsigned long now = millis();
  if (now - lastClap > debounce) {
    clapFlag = true;             // mark that a valid clap occurred
    lastClap = now;
  }
}

void setup()
{
  pinMode(soundPin, INPUT);      // digital output of module is already push‑pull
  pinMode(ledPin, OUTPUT);

  attachInterrupt(digitalPinToInterrupt(soundPin), onClap, RISING);
}

void loop()
{
  if (clapFlag) {                // responded to outside the ISR
    clapFlag = false;
    ledState = !ledState;        // toggle LED
    digitalWrite(ledPin, ledState);
  }
}
