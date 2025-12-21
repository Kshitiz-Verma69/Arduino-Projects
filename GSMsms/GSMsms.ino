#include <SoftwareSerial.h>

SoftwareSerial sim800L(8, 9); // RX, TX

void setup() {
  Serial.begin(9600);
  sim800L.begin(9600);
  
  Serial.println("Initializing SIM800L...");
  delay(1000);
  
  sim800L.println("AT"); // Test communication
  delay(1000);
  sim800L.println("AT+CMGF=1"); // Set SMS mode to text
  delay(1000);
  
  // Replace with your phone number including country code
  sim800L.println("AT+CMGS=\"+919508321211\"");  
  delay(1000);
  
  sim800L.println("Hello! baby i love you , fuck me.");
  delay(500);
  
  sim800L.write(26); // ASCII code of CTRL+Z to send SMS
  delay(5000);
  
  Serial.println("Message Sent Successfully!");
}

void loop() {
  // Nothing to do here
}
