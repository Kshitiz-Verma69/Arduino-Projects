#include <SoftwareSerial.h>

SoftwareSerial sim800L(8, 9); // RX, TX

void setup() {
  Serial.begin(9600);
  sim800L.begin(9600);
  
  Serial.println("Initializing SIM800L...");
  delay(2000);
  
  // Test communication
  sim800L.println("AT");
  delay(1000);
  
  // Dial the number (replace with your number including country code)
  Serial.println("Dialing number...");
  sim800L.println("ATD+919335086282;"); // Example: +919876543210
  delay(10000); // Wait 20 seconds during call
  
  // Hang up the call
  sim800L.println("ATH");
  Serial.println("Call Ended.");
}

void loop() {
  // Read responses from SIM800L
  if (sim800L.available()) {
    Serial.write(sim800L.read());
  }
}
