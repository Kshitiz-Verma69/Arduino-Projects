#include <Servo.h>  // Include Servo library to control servo motor

// Define ultrasonic sensor pins
const int trigPin = 9;
const int echoPin = 10;

// Variables for timing and distance
long duration;
int distance;

// Create servo object
Servo myServo;

void setup() {
  // Set pin modes
  pinMode(trigPin, OUTPUT);  // Trig pin will send ultrasonic pulses
  pinMode(echoPin, INPUT);   // Echo pin will receive reflected pulses

  // Initialize serial monitor
  Serial.begin(9600);

  // Attach servo to digital pin 10
  myServo.attach(10);
}

void loop() {
  // Sweep servo from 15° to 165°, simulating radar scan
  for (int i = 15; i <= 165; i++) {  
    myServo.write(i);       // Move servo to angle i
    delay(30);              // Wait for servo to reach position

    distance = calculateDistance();  // Measure distance at this angle

    // Print angle and distance in format: angle,distance.
    Serial.print(i); 
    Serial.print(","); 
    Serial.print(distance); 
    Serial.print(".");
  }

  // Sweep servo back from 165° to 15°
  for (int i = 165; i > 15; i--) {  
    myServo.write(i);
    delay(30);
    
    distance = calculateDistance();  // Measure distance again
    Serial.print(i);
    Serial.print(",");
    Serial.print(distance);
    Serial.print(".");
  }
}

// Function to calculate distance using ultrasonic sensor
int calculateDistance() {
  // Clear trigPin to LOW for 2 µs
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);

  // Send 10 µs HIGH pulse on trigPin
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Read the time duration of echo pulse
  duration = pulseIn(echoPin, HIGH); 

  // Calculate distance in cm (speed of sound = 343 m/s = 0.034 cm/µs)
  distance = duration * 0.034 / 2;

  return distance;  // Return the measured distance
}
