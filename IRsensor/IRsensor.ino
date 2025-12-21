int irPin = 2;     // IR sensor output pin
int ledPin = 13;   // Built-in LED
int irValue = 0;   // Variable to store sensor value

void setup() {
  pinMode(irPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("IR Sensor Test Started...");
}

void loop() {
  irValue = digitalRead(irPin); // Read IR sensor output

  if (irValue == LOW) {         // Obstacle detected
    digitalWrite(ledPin, HIGH);
    Serial.println("Obstacle detected!");
  } else {                      // No obstacle
    digitalWrite(ledPin, LOW);
    Serial.println("No obstacle.");
  }

  delay(200); // Small delay for stability
}
