#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Use the correct address detected by I2C scanner
LiquidCrystal_I2C lcd(0x3F, 16, 2);  // (address, columns, rows)

void setup() {
  lcd.init();            // Initialize the LCD
  lcd.backlight();       // Turn on backlight
  lcd.setCursor(0, 0);   // First row, column 0
  lcd.print("Hello, World!");
  lcd.setCursor(0, 1);   // Second row, column 0
  lcd.print("I2C LCD WORKS!");
}

void loop() {
  // You can add text scrolling, sensor values, etc. here
}
