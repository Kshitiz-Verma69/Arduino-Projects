int ldrPin = A0;     // LDR connected to analog pin A0
int ledPin = 13;     // LED to indicate light/dark
int ldrValue = 0;    // Variable to store LDR reading

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("LDR Sensor Test Started...");
}

void loop() {
  ldrValue = analogRead(ldrPin);   // Read the LDR value (0–1023)
  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  // You can adjust the threshold as needed
  if (ldrValue < 500) {   // Dark environment
    digitalWrite(ledPin, HIGH);
    Serial.println("It's DARK! LED ON");
  } else {                // Bright environment
    digitalWrite(ledPin, LOW);
    Serial.println("It's BRIGHT! LED OFF");
  }

  delay(500); // Small delay to make readings readable
}
