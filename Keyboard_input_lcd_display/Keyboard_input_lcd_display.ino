#include <Wire.h>                  // Include Wire library for I2C communication
#include <LiquidCrystal_I2C.h>    // Include LCD I2C library

// Initialize the LCD with I2C address 0x3F, and 16 columns × 2 rows
LiquidCrystal_I2C lcd(0x3F, 16, 2);  

String inputText = "";  // String buffer to hold incoming typed characters

void setup() {
  lcd.init();            // Initialize the LCD
  lcd.backlight();       // Turn on the LCD backlight
  lcd.setCursor(0, 0);   // Set cursor to first row, first column
  lcd.print("Type below:");  // Initial prompt

  Serial.begin(9600);    // Start serial communication at 9600 baud
}

void loop() {
  // Check if any data is available from the Serial Monitor (e.g., keyboard input)
  while (Serial.available() > 0) {
    char c = Serial.read();  // Read a single character

    // If Enter is pressed (newline or carriage return)
    if (c == '\n' || c == '\r') {
      lcd.clear();               // Clear LCD
      lcd.setCursor(0, 0);       
      lcd.print("Type below:");  // Re-display the prompt
      inputText = "";            // Clear input buffer
    }
    else {
      inputText += c;  // Append character to the input buffer

      // Limit input buffer to 32 characters (16x2 LCD)
      if (inputText.length() > 32) {
        inputText = inputText.substring(inputText.length() - 32);  // Keep only last 32 chars
      }

      // Display the updated inputText on LCD
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print(inputText.substring(0, 16));  // First line of LCD
      lcd.setCursor(0, 1);
      lcd.print(inputText.substring(16));    // Second line (if applicable)
    }
  }
}
