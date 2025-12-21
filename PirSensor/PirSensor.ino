int pirPin = 2;      // PIR sensor output pin
int ledPin = 13;     // LED pin
int pirState = LOW;  // Start assuming no motion
int val = 0;         // Variable for sensor reading

void setup() {
  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("PIR Sensor Test Started...");
}

void loop() {
  val = digitalRead(pirPin); // Read PIR output

  if (val == HIGH) {         // If motion is detected
    digitalWrite(ledPin, HIGH);
    if (pirState == LOW) {
      Serial.println("Motion detected!");
      pirState = HIGH;
    }
  } else {
    digitalWrite(ledPin, LOW);
    if (pirState == HIGH) {
      Serial.println("Motion ended!");
      pirState = LOW;
    }
  }
}
