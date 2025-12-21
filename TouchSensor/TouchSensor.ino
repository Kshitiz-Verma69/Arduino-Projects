int touchPin = 2;    // Touch sensor output pin
int ledPin = 13;     // Built-in LED or external LED
int touchState = 0;  // Variable to store sensor value

void setup() {
  pinMode(touchPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Touch Sensor Test Started...");
}

void loop() {
  touchState = digitalRead(touchPin);  // Read sensor value

  if (touchState == HIGH) {            // If sensor is touched
    digitalWrite(ledPin, HIGH);
    Serial.println("Touched!");
  } else {
    digitalWrite(ledPin, LOW);
    Serial.println("Not touched");
  }

  delay(200); // Small delay for stability
}
