/*
  SNAKE – 8×8 LED matrix using 74HC595 for columns, rows directly from Arduino
  ---------------------------------------------------------------------------
  Controls:
    • Arrow keys (via ESC [ A/B/C/D sequence)
    • OR W A S D keys for directional input
    → LEFT/RIGHT are intentionally swapped in arrow mode for challenge
*/

#include <Arduino.h>

// ---------- 74HC595 Shift Register Pins for Columns ---------- //
const uint8_t DATA_PIN  = 11; // Serial Data Input (DS)
const uint8_t CLOCK_PIN = 13; // Shift Clock (SH_CP)
const uint8_t LATCH_PIN = 10; // Storage Clock (ST_CP)

// ---------- Row Pins (directly connected to Arduino) ---------- //
const uint8_t rowPins[8] = {2, 3, 4, 5, 6, 7, 8, 9}; // Controls each row (anode)

// ---------- Display Buffer ---------- //
uint8_t frame[8]; // Each byte is a row, each bit is a column (1 = LED off, 0 = ON)

// ---------- Snake State ---------- //
struct Segment { int8_t x; int8_t y; }; // One snake block (x,y)
Segment snake[64]; // Max snake size = full grid
uint8_t snakeLen = 3; // Initial length

int8_t dirX = 1, dirY = 0; // Initial direction: RIGHT
Segment food; // Current food position

// ---------- Timing ---------- //
const uint16_t ROW_TIME_US = 120;   // Delay per row (controls brightness)
const uint16_t STEP_MS     = 250;   // Snake speed (lower = faster)
uint32_t lastStep = 0;              // For timing snake movement

/* -----------------------------------------------------------
   Function to randomly place food on an empty grid location
----------------------------------------------------------- */
void placeFood() {
  while (true) {
    food.x = random(0, 8);
    food.y = random(0, 8);
    bool clash = false;
    for (uint8_t i = 0; i < snakeLen; ++i) {
      if (snake[i].x == food.x && snake[i].y == food.y) {
        clash = true; break;
      }
    }
    if (!clash) break; // Valid food position
  }
}

/* -----------------------------------------------------------
   Read input from serial:
     – Arrow keys → ESC [ A/B/C/D
     – WASD keys also supported
----------------------------------------------------------- */
void readSerial() {
  static uint8_t escState = 0; // 0: idle, 1: got ESC, 2: got '['
  while (Serial.available()) {
    char c = Serial.read();

    if (escState == 0) {
      if (c == 0x1B) escState = 1; // ESC received
      else {
        // Handle ASCII input
        if ((c == 'w' || c == 'W') && dirY == 0) { dirX =  0; dirY = -1; } // UP
        else if ((c == 's' || c == 'S') && dirY == 0) { dirX =  0; dirY =  1; } // DOWN
        else if ((c == 'a' || c == 'A') && dirX == 0) { dirX =  1; dirY =  0; } // RIGHT
        else if ((c == 'd' || c == 'D') && dirX == 0) { dirX = -1; dirY =  0; } // LEFT
      }
    }
    else if (escState == 1) {
      if (c == '[') escState = 2;  // ESC followed by [
      else escState = 0;           // Invalid, reset
    }
    else if (escState == 2) {
      // Interpret arrow key direction (LEFT/RIGHT intentionally swapped)
      if (c == 'A' && dirY == 0) { dirX =  0; dirY = -1; } // UP
      else if (c == 'B' && dirY == 0) { dirX =  0; dirY =  1; } // DOWN
      else if (c == 'C' && dirX == 0) { dirX = -1; dirY =  0; } // LEFT
      else if (c == 'D' && dirX == 0) { dirX =  1; dirY =  0; } // RIGHT
      escState = 0;
    }
  }
}

/* -----------------------------------------------------------
   Move snake one step; return false if collision occurred
----------------------------------------------------------- */
bool stepSnake() {
  // Compute new head position with wrap-around
  Segment newHead = {
    int8_t((snake[0].x + dirX + 8) & 7),
    int8_t((snake[0].y + dirY + 8) & 7)
  };

  // Check collision with self
  for (uint8_t i = 0; i < snakeLen; ++i)
    if (snake[i].x == newHead.x && snake[i].y == newHead.y)
      return false; // Collision!

  // Move body forward
  for (int i = snakeLen; i > 0; --i)
    snake[i] = snake[i - 1];
  snake[0] = newHead; // New head

  // Check if food is eaten
  if (newHead.x == food.x && newHead.y == food.y) {
    if (snakeLen < 64) ++snakeLen;
    placeFood();
  }

  return true; // Valid move
}

/* -----------------------------------------------------------
   Render the snake and food into the display buffer
----------------------------------------------------------- */
void renderFrame() {
  memset(frame, 0, 8); // Clear buffer

  // Set food pixel
  frame[food.y] |= (1 << (7 - food.x));

  // Set snake pixels
  for (uint8_t i = 0; i < snakeLen; ++i)
    frame[snake[i].y] |= (1 << (7 - snake[i].x));
}

/* -----------------------------------------------------------
   Refresh the display using row-scanning (multiplexing)
----------------------------------------------------------- */
void refreshDisplay() {
  for (uint8_t row = 0; row < 8; ++row) {
    uint8_t columns = ~frame[row]; // LOW = LED ON (inverted)
    digitalWrite(LATCH_PIN, LOW);
    shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, columns); // Send column bits
    digitalWrite(LATCH_PIN, HIGH);

    digitalWrite(rowPins[row], HIGH);   // Turn on current row
    delayMicroseconds(ROW_TIME_US);     // Hold briefly
    digitalWrite(rowPins[row], LOW);    // Turn off row
  }
}

/* -----------------------------------------------------------
   Arduino setup
----------------------------------------------------------- */
void setup() {
  // Set control pins as output
  pinMode(DATA_PIN , OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  // Set row pins as output and LOW initially
  for (uint8_t i = 0; i < 8; ++i) {
    pinMode(rowPins[i], OUTPUT);
    digitalWrite(rowPins[i], LOW);
  }

  Serial.begin(9600); // Enable serial control

  // Initialize snake
  snake[0] = {4, 4};
  snake[1] = {3, 4};
  snake[2] = {2, 4};
  placeFood(); // Place first food
}

/* -----------------------------------------------------------
   Main game loop
----------------------------------------------------------- */
void loop() {
  readSerial(); // Check for user input

  uint32_t now = millis();
  if (now - lastStep >= STEP_MS) {
    lastStep = now;
    if (!stepSnake()) {
      // Collision: reset game
      snakeLen = 3;
      snake[0] = {4, 4};
      snake[1] = {3, 4};
      snake[2] = {2, 4};
      dirX = 1; dirY = 0;
      placeFood();
    }
  }

  renderFrame();     // Update display buffer
  refreshDisplay();  // Draw it
}
