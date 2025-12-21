int sensorPin = 2;   // Magnetic sensor output pin
int ledPin = 13;     // Built-in LED
int sensorValue = 0; // Variable to store sensor value

void setup() {
  pinMode(sensorPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("Magnetic Sensor Test Started...");
}

void loop() {
  sensorValue = digitalRead(sensorPin); // Read sensor value

  if (sensorValue == LOW) {             // Magnet detected
    digitalWrite(ledPin, HIGH);
    Serial.println("Magnet detected!");
  } else {
    digitalWrite(ledPin, LOW);
    Serial.println("No magnet.");
  }

  delay(300); // Small delay for stability
}
