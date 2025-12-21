#define RAIN_SENSOR A0   // Analog pin connected to sensor
#define BUZZER 11
#define LED 8

int rainValue = 0;  // Variable to store sensor reading
int threshold = 500; // Adjust this threshold as needed

void setup() {
  pinMode(RAIN_SENSOR, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
  Serial.println("Rain Detector System Initialized");
}

void loop() {
  rainValue = analogRead(RAIN_SENSOR);
  Serial.print("Rain Sensor Value: ");
  Serial.println(rainValue);

  if (rainValue < threshold) {   // Low value means water detected
    digitalWrite(BUZZER, HIGH);
    digitalWrite(LED, HIGH);
    Serial.println("Rain Detected!");
  } else {
    digitalWrite(BUZZER, LOW);
    digitalWrite(LED, LOW);
    Serial.println("No Rain");
  }

  delay(500);
}
