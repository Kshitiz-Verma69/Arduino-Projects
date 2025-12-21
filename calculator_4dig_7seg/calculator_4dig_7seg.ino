/* ---------------------------------------------------------------
   4‑digit 7‑segment SERIAL CALCULATOR
   ---------------------------------------------------------------
   ‑ Uses Timer‑1 for ~1 kHz display refresh.
   ‑ Supports + − * / or keywords add sub mul div.
   ‑ Displays 0‑9999, otherwise shows "Err".
----------------------------------------------------------------- */

// ---------- Display Configuration ----------
#define COM_CATHODE 0 // 0 = common-anode display, 1 = common-cathode

const int segPin[8] = {2, 3, 4, 5, 6, 7, 8, 9};   // Segment pins: a, b, c, d, e, f, g, dp
const int digPin[4] = {10, 11, 12, 13};           // Digit control pins: D1 to D4
// -------------------------------------------

// Font map for digits 0–9 and special characters
// Format: gfedcba
const byte font[] = {
  0b1111110, 0b0110000, 0b1101101, 0b1111001, 0b0110011,
  0b1011011, 0b1011111, 0b1110000, 0b1111111, 0b1111011,
  0b0000001, // '-' (index 10)
  0b1001111, // 'E' (index 11)
  0b1001110  // 'r' (index 12)
};
#define GLYPH_MINUS 10
#define GLYPH_E     11
#define GLYPH_r     12

volatile uint16_t showValue = 0;   // Value to display (0–9999)
volatile bool showError = false;   // True to display "Err"

// ─────────── TIMER INTERRUPT: Display Refresh (1ms) ───────────
ISR(TIMER1_COMPA_vect) {
  static uint8_t digit = 0; // Current digit (0–3)

  // Turn off all digits before switching
  for (byte i = 0; i < 4; i++)
    digitalWrite(digPin[i], COM_CATHODE ? HIGH : LOW);

  byte glyph;
  if (showError) {
    // If error, display "Err " using glyphs
    byte err[4] = {GLYPH_E, GLYPH_r, GLYPH_r, 0};
    glyph = font[err[digit]];
  } else {
    // Convert showValue into 4-digit array
    uint16_t v = showValue;
    byte dig[4] = { (v / 1000) % 10, (v / 100) % 10, (v / 10) % 10, v % 10 };
    glyph = font[dig[digit]];

    // Blank leading zeros for better readability
    if (digit < 3 && showValue < (uint16_t)(1000 / pow(10, digit)))
      glyph = 0;
  }

  // Light up corresponding segments
  for (byte s = 0; s < 7; s++) {
    bool on = glyph & (1 << (6 - s)); // MSB first
    digitalWrite(segPin[s], (on ^ !COM_CATHODE) ? HIGH : LOW);
  }

  // Turn off decimal point
  digitalWrite(segPin[7], COM_CATHODE ? LOW : HIGH);

  // Turn on current digit
  digitalWrite(digPin[digit], COM_CATHODE ? LOW : HIGH);

  // Move to next digit for next ISR call
  digit = (digit + 1) & 0x03;
}

// ─────────── Setup Timer-1 for 1ms ISR ───────────
void setupTimer() {
  TCCR1A = 0;
  TCCR1B = 0;
  TCCR1B |= (1 << WGM12);   // CTC mode (Clear Timer on Compare Match)
  TCCR1B |= (1 << CS10);    // No prescaler (16 MHz clock)
  OCR1A = 15999;            // Match at 16000 cycles → 1ms
  TIMSK1 |= (1 << OCIE1A);  // Enable Timer1 Compare A interrupt
}

// ─────────── Setup: Init Serial and Display ───────────
void setup() {
  Serial.begin(9600);
  for (byte p : segPin) pinMode(p, OUTPUT);  // Set segment pins as output
  for (byte p : digPin) pinMode(p, OUTPUT);  // Set digit pins as output
  setupTimer();                              // Start timer for display refresh

  Serial.println(F("4-digit serial calculator ready."));
  Serial.println(F("Type expressions like: 23+17 or 12 mul 3"));
}

// ─────────── Main Loop: Handle Serial Commands ───────────
void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');  // Read user input line
    line.trim();  // Remove whitespace
    if (line.length() == 0) return;

    Serial.print("> "); Serial.println(line);

    long a = 0, b = 0; char op = 0;
    bool ok = parseLine(line, a, b, op);  // Try to parse the input
    if (!ok) { showError = true; Serial.println(F("Err")); return; }

    long res;
    // Perform the operation
    switch (op) {
      case '+': res = a + b; break;
      case '-': res = a - b; break;
      case '*': res = a * b; break;
      case '/': 
        if (b == 0) { showError = true; Serial.println(F("Err")); return; } 
        res = a / b; 
        break;
      default : showError = true; Serial.println(F("Err")); return;
    }

    // Check result range (0 to 9999)
    if (res < 0 || res > 9999) {
      showError = true; Serial.println(F("Err")); return;
    }

    // Display result
    showValue = res;
    showError = false;
    Serial.print("= "); Serial.println(res);
  }
}

// ─────────── Parse Input Expression ───────────
bool parseLine(String s, long &a, long &b, char &op) {
  s.toLowerCase();  // Make lowercase for keyword matching

  // Replace keywords with symbols
  s.replace("add", " + ");
  s.replace("sub", " - ");
  s.replace("mul", " * ");
  s.replace("div", " / ");
  s.trim();

  int idx;
  // Identify operator
  if      ((idx = s.indexOf('+')) > 0) op = '+';
  else if ((idx = s.indexOf('-')) > 0) op = '-';
  else if ((idx = s.indexOf('*')) > 0) op = '*';
  else if ((idx = s.indexOf('/')) > 0) op = '/';
  else return false;  // Invalid operator

  // Extract operands
  String lhs = s.substring(0, idx); lhs.trim();
  String rhs = s.substring(idx + 1); rhs.trim();
  if (!lhs.length() || !rhs.length()) return false;

  a = lhs.toInt();
  b = rhs.toInt();
  return true;
}
