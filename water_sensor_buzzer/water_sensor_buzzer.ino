// Pin assignments
const int waterSensorPin = A0;  // Analog pin connected to water sensor output
const int ledPin = 8;           // Digital pin connected to LED
const int buzzerPin = 9;        // Digital pin connected to buzzer

// Threshold value to detect presence of water
// Adjust based on your specific sensor's analog range
const int waterThreshold = 500;

void setup() {
  pinMode(ledPin, OUTPUT);       // Set LED pin as output
  pinMode(buzzerPin, OUTPUT);    // Set buzzer pin as output
  Serial.begin(9600);            // Initialize serial communication for debugging
}

void loop() {
  // Read analog value from the water sensor
  int sensorValue = analogRead(waterSensorPin);

  // Print the sensor value to Serial Monitor (for testing/debugging)
  Serial.println(sensorValue);

  // Check if the sensor value exceeds the threshold (i.e., water is detected)
  if (sensorValue > waterThreshold) {
    // If water is detected, turn on LED and buzzer briefly
    digitalWrite(ledPin, HIGH);      // Turn on LED
    digitalWrite(buzzerPin, HIGH);   // Turn on buzzer
    delay(300);                      // Wait 300 milliseconds
    digitalWrite(ledPin, LOW);       // Turn off LED
    digitalWrite(buzzerPin, LOW);    // Turn off buzzer
    delay(300);                      // Wait another 300 milliseconds (blink effect)
  } else {
    // If no water is detected, keep LED and buzzer off
    digitalWrite(ledPin, LOW);
    digitalWrite(buzzerPin, LOW);
  }

  delay(100); // Small delay for stability (reduce loop frequency)
}
