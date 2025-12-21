void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  // S = · · ·
  dot(); dot(); dot();
  delay(600);

  // O = – – –
  dash(); dash(); dash();
  delay(600);

  // S = · · ·
  dot(); dot(); dot();
  delay(1400); // wait before repeating
}

// Helper functions
void dot() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(200);
  digitalWrite(LED_BUILTIN, LOW);
  delay(200);
}

void dash() {
  digitalWrite(LED_BUILTIN, HIGH);
  delay(600);
  digitalWrite(LED_BUILTIN, LOW);
  delay(200);
}
