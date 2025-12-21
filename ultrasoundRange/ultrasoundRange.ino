// Ultrasonic Sensor HC-SR04 - Fixed and Verified Version

const int trigPin = 9;   // Trigger pin
const int echoPin = 10;  // Echo pin

long duration;
float distance;

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Serial.println("Ultrasonic Sensor Ready...");
  delay(1000);
}

void loop() {
  // Ensure trigger pin is LOW for at least 2 µs
  digitalWrite(trigPin, LOW);
  delayMicroseconds(5);

  // Send a 10 µs HIGH pulse to trigger
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure the echo pulse duration
  duration = pulseIn(echoPin, HIGH, 30000); // 30 ms timeout (~5 m range)

  if (duration == 0) {
    Serial.println("Out of range or check wiring!");
  } else {
    // Calculate distance in cm
    distance = duration * 0.0343 / 2;

    Serial.print("Distance: ");
    Serial.print(distance, 2);
    Serial.println(" cm");
  }

  delay(500);
}
