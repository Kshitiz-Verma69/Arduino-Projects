/* ------------------------------------------------------------------
   8×8 LED MATRIX – 1×74HC595 for columns, Arduino pins for rows
   ------------------------------------------------------------------
   • Columns (cathodes) sink current through 74HC595
   • Rows (anodes) source current directly from digital pins
   • ALL LEDs share one current‑limit resistor per column (8 × 330 Ω)
   ------------------------------------------------------------------ */

// -------- 74HC595 control pins (can be changed) --------
const uint8_t DATA_PIN  = 11;   // DS
const uint8_t CLOCK_PIN = 13;   // SH_CP
const uint8_t LATCH_PIN = 10;   // ST_CP

// -------- Row pin map (left‑to‑right, top‑to‑bottom) --------
const uint8_t rowPins[8] = {2, 3, 4, 5, 6, 7, 8, 9};

// -------- Display pattern: 1 bit = LED ON (before inversion) --------
/* Heart example – edit or swap at runtime */
uint8_t pattern[8] = {
  0b00000000,
  0b01100110,
  0b11111111,
  0b11111111,
  0b11111111,
  0b01111110,
  0b00111100,
  0b00011000
};

// ------------------------------------------------------------------
// setup()
// ------------------------------------------------------------------
void setup()
{
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);

  for (uint8_t i = 0; i < 8; ++i) {
    pinMode(rowPins[i], OUTPUT);
    digitalWrite(rowPins[i], LOW);          // keep rows off for now
  }
}

// ------------------------------------------------------------------
// loop() – continuously refresh the display
// ------------------------------------------------------------------
void loop()
{
  // Multiplex all eight rows as quickly as possible.
  // ≈1 kHz refresh (8 rows × 125 µs each) – rock‑steady, flicker‑free
  const uint16_t ROW_TIME_US = 125;  // per‑row dwell time

  for (uint8_t row = 0; row < 8; ++row) {
    // 1. Load column data for THIS row
    //    Columns = cathodes → need LOW for ON, HIGH for OFF.
    uint8_t columns = ~pattern[row];  // invert to turn 1 bits into LOWs
    digitalWrite(LATCH_PIN, LOW);
    shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, columns);
    digitalWrite(LATCH_PIN, HIGH);

    // 2. Energize the current row (anode HIGH) and wait a moment
    digitalWrite(rowPins[row], HIGH);
    delayMicroseconds(ROW_TIME_US);

    // 3. Blank the row before moving on
    digitalWrite(rowPins[row], LOW);
  }
}

/* ---------- OPTIONAL UTILITIES ---------- */

// Fills the pattern array with a new 8‑byte bitmap and shows it.
void showBitmap(const uint8_t bmp[8])
{
  memcpy(pattern, bmp, 8);
}

// Scrolls one 8‑byte column left and inserts a new col on the right
void scrollLeft(uint8_t newCol)
{
  for (uint8_t r = 0; r < 8; ++r) {
    pattern[r] = (pattern[r] << 1) | ((newCol >> r) & 1);
  }
}

