#define entrySensor 2
#define exitSensor 3
#define totalSlots 5   // total parking capacity

int carCount = 0;

void setup() {
  pinMode(entrySensor, INPUT);
  pinMode(exitSensor, INPUT);
  
  Serial.begin(9600);
  Serial.println("=== CAR PARKING SYSTEM ===");
  Serial.print("Total Slots: ");
  Serial.println(totalSlots);
  Serial.print("Available: ");
  Serial.println(totalSlots - carCount);
}

void loop() {
  // Check for car entry
  if (digitalRead(entrySensor) == LOW) {
    if (carCount < totalSlots) {
      carCount++;
      updateStatus();
      delay(1500); // debounce delay
    } else {
      Serial.println("Parking Full! No available slots.");
      delay(1500);
    }
  }

  // Check for car exit
  if (digitalRead(exitSensor) == LOW) {
    if (carCount > 0) {
      carCount--;
      updateStatus();
      delay(1500); // debounce delay
    } else {
      Serial.println("No cars in parking.");
      delay(1500);
    }
  }
}

void updateStatus() {
  Serial.println("---------------------------");
  Serial.print("Cars Parked: ");
  Serial.println(carCount);
  Serial.print("Available Slots: ");
  Serial.println(totalSlots - carCount);
  Serial.println("---------------------------");
}
