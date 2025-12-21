#include <SoftwareSerial.h>  // Include software serial for BT communication

#define BT_RX 2          // Connect BT‑05 TXD → Arduino D2 (receive)
#define BT_TX 3       // Connect BT‑05 RXD ← Arduino D3 (transmit)
#define LED_PIN 11       // Output pin (supports PWM)

SoftwareSerial bt(BT_RX, BT_TX); // Create SoftwareSerial object for Bluetooth
String cmd = "";                 // String to store incoming command

void setup() {
  pinMode(LED_PIN, OUTPUT);     // Set LED pin as output
  Serial.begin(9600);           // Serial monitor for debugging
  bt.begin(9600);               // Start Bluetooth serial communication
  Serial.println(F("Debug HC‑05 ready")); // Debug message
}

void loop() {
  // Read Bluetooth characters until newline or carriage return
  while (bt.available()) {
    char c = bt.read();
    if (c == '\r' || c == '\n') {   // End of command
      if (cmd.length()) {
        debugPrint(cmd);           // Print debug info to Serial
        handleCommand(cmd);        // Process the received command
        cmd = "";                  // Clear command buffer
      }
    } else {
      cmd += c;                    // Accumulate characters into command
    }
  }
}

/* ---- Debug helper: Print command as hex and string to Serial monitor ---- */
void debugPrint(const String &s) {
  Serial.print(F("CMD (len="));
  Serial.print(s.length());
  Serial.print(F("): "));
  for (size_t i = 0; i < s.length(); i++) {
    Serial.print(String(s[i], HEX)); // Print hex value of each character
    Serial.print(' ');
  }
  Serial.print(" -> ");
  Serial.println(s);  // Print the interpreted string
}

/* ---- Command handler: Process incoming BT commands ---- */
void handleCommand(String s) {
  s.trim();           // Remove extra whitespace
  s.toUpperCase();    // Convert command to uppercase for uniformity

  if (s == "ON") {
    digitalWrite(LED_PIN, HIGH);    // Turn LED ON
    bt.println(F("LED ON"));        // Respond back over Bluetooth
    Serial.println(F("→ ON recognised")); // Debug info
  }
  else if (s == "OFF") {
    digitalWrite(LED_PIN, LOW);     // Turn LED OFF
    bt.println(F("LED OFF"));
    Serial.println(F("→ OFF recognised"));
  }
  else if (s == "BLINK") {
    // Blink LED 5 times
    for (uint8_t i = 0; i < 5; i++) {
      digitalWrite(LED_PIN, HIGH); delay(200);
      digitalWrite(LED_PIN, LOW);  delay(200);
    }
    bt.println(F("BLINK DONE"));
    Serial.println(F("→ BLINK recognised"));
  }
  else if (s.startsWith("PWM")) {
    // Set PWM value: e.g., "PWM120"
    int val = s.substring(3).toInt();    // Get number after "PWM"
    val = constrain(val, 0, 255);        // Limit to 0–255 range
    analogWrite(LED_PIN, val);           // Set LED brightness
    bt.print(F("PWM ")); bt.println(val); // Confirm over Bluetooth
    Serial.print(F("→ PWM set to ")); Serial.println(val);
  }
  else {
    // Unknown command
    bt.println(F("Unknown cmd"));
    Serial.println(F("→ Unknown cmd"));
  }
}
