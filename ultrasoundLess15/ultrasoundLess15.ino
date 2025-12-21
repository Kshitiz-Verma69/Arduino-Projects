// Ultrasonic Distance Sensor with Buzzer + LED Alert
// Works with HC-SR04 and Arduino UNO

const int trigPin = 9;
const int echoPin = 10;
const int buzzer = 11;
const int led = 7;

long duration;
float distance;
int threshold = 15; // distance threshold in cm

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(led, OUTPUT);
  Serial.println("Ultrasonic Sensor with Alarm Ready...");
}

void loop() {
  // --- Trigger pulse ---
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // --- Measure echo duration ---
  duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout

  if (duration == 0) {
    Serial.println("⚠️ No Echo Detected!");
    digitalWrite(buzzer, LOW);
    digitalWrite(led, LOW);
  } else {
    // Calculate distance in cm
    distance = duration * 0.0343 / 2.0;

    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");

    if (distance <= threshold) {
      digitalWrite(buzzer, HIGH);  // Turn buzzer ON
      digitalWrite(led, HIGH);     // LED ON
    } else {
      digitalWrite(buzzer, LOW);   // Turn buzzer OFF
      digitalWrite(led, LOW);      // LED OFF
    }
  }

  delay(200);
}
