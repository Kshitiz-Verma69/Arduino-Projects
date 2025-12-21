/* Digital Safe with Membrane Keypad
   - 4x4 keypad input
   - Green LED on correct password (unlock)
   - Red LED + buzzer on wrong password
   - 3 wrong attempts => lockout for LOCKOUT_TIME_MS
   - Optional LOCK_PIN to drive a relay/solenoid (use driver)
*/

#include <Keypad.h>

// ---- Configuration ----
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// change these pin numbers to match your wiring
byte rowPins[ROWS] = {9, 8, 7, 6};    // R1, R2, R3, R4
byte colPins[COLS] = {5, 4, 3, 2};    // C1, C2, C3, C4

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// pins for LEDs and buzzer
const int GREEN_LED = 13;
const int RED_LED   = 12;
const int BUZZER    = 11;
const int LOCK_PIN  = A0;   // optional: drives relay or transistor for lock

// password (4 digits). Change here:
const char correctPassword[] = "1234"; // must be 4 chars + '\0'

const int PASSWORD_LENGTH = 4;
char entered[PASSWORD_LENGTH + 1]; // buffer for input, plus null
int enteredIndex = 0;

int wrongAttempts = 0;
const int MAX_ATTEMPTS = 3;

// timings
const unsigned long UNLOCK_TIME_MS = 5000;       // unlock duration on success (5s)
const unsigned long WRONG_ALARM_MS = 3000;       // buzzer duration for a wrong attempt (3s)
const unsigned long LOCKOUT_TIME_MS = 30000;     // lockout after MAX_ATTEMPTS (30s)

unsigned long lockoutEndMillis = 0;

// helper to beep buzzer (non-blocking simple)
void beep(unsigned long ms) {
  tone(BUZZER, 2000); // 2kHz tone
  delay(ms);
  noTone(BUZZER);
}

// call to indicate wrong attempt
void wrongAttemptFeedback() {
  digitalWrite(RED_LED, HIGH);
  // beep repeatedly small pulses
  unsigned long start = millis();
  while (millis() - start < WRONG_ALARM_MS) {
    tone(BUZZER, 1500);
    delay(150);
    noTone(BUZZER);
    delay(100);
  }
  digitalWrite(RED_LED, LOW);
}

// call when password is correct
void correctPasswordAction() {
  // reset attempts
  wrongAttempts = 0;
  digitalWrite(GREEN_LED, HIGH);
  // drive lock pin to open (active HIGH assumed)
  digitalWrite(LOCK_PIN, HIGH);
  // short unlock beep
  tone(BUZZER, 2500, 150);
  delay(150);
  delay(UNLOCK_TIME_MS); // keep unlocked - change to non-blocking if needed
  digitalWrite(LOCK_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
}

// check if currently in lockout
bool isLockoutActive() {
  if (lockoutEndMillis == 0) return false;
  if (millis() >= lockoutEndMillis) {
    lockoutEndMillis = 0;
    wrongAttempts = 0; // reset attempts after lockout
    return false;
  }
  return true;
}

void setup() {
  Serial.begin(9600);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LOCK_PIN, OUTPUT);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
  digitalWrite(LOCK_PIN, LOW);

  enteredIndex = 0;
  entered[0] = '\0';

  Serial.println(F("Digital Safe ready. Enter password."));
}

void loop() {
  // show lockout state on RED led blinking if active
  if (isLockoutActive()) {
    // blink red slowly
    digitalWrite(RED_LED, (millis() / 500) % 2);
    // still need to read keypad to clear any accidental presses (but ignore)
    char k = keypad.getKey();
    if (k) {
      // optionally give short beep to indicate locked out
      tone(BUZZER, 1000, 50);
      delay(60);
    }
    return;
  } else {
    digitalWrite(RED_LED, LOW);
  }

  char key = keypad.getKey();
  if (!key) return;

  // special keys: '#' = enter, '*' = clear
  if (key == '*') {
    // clear input
    enteredIndex = 0;
    entered[0] = '\0';
    Serial.println(F("Cleared"));
    tone(BUZZER, 1000, 80);
    return;
  }

  if (key == '#') {
    // process entered password
    entered[enteredIndex] = '\0'; // ensure null terminated
    Serial.print(F("Entered: "));
    Serial.println(entered);

    if (enteredIndex != PASSWORD_LENGTH) {
      // incomplete
      Serial.println(F("Password must be 4 digits."));
      tone(BUZZER, 1000, 150);
      // do not increment wrongAttempts for incomplete entry
    } else {
      if (strcmp(entered, correctPassword) == 0) {
        Serial.println(F("Password correct! Unlocking..."));
        correctPasswordAction();
      } else {
        Serial.println(F("Wrong password!"));
        wrongAttempts++;
        wrongAttemptFeedback();
        // if reached max attempts, start lockout
        if (wrongAttempts >= MAX_ATTEMPTS) {
          lockoutEndMillis = millis() + LOCKOUT_TIME_MS;
          Serial.print(F("Too many attempts. Locked out until (ms): "));
          Serial.println(lockoutEndMillis);
          // indicate with longer alarm
          for (int i = 0; i < 4; ++i) {
            tone(BUZZER, 1200, 120);
            delay(140);
          }
        }
      }
    }

    // clear buffer after pressing enter
    enteredIndex = 0;
    entered[0] = '\0';
    return;
  }

  // other keys: collect digits only (0-9)
  if (key >= '0' && key <= '9') {
    if (enteredIndex < PASSWORD_LENGTH) {
      entered[enteredIndex++] = key;
      // visual feedback: short beep
      tone(BUZZER, 1200, 60);
      delay(70);
      noTone(BUZZER);
    } else {
      // buffer full - ignore further digits until cleared or enter
      tone(BUZZER, 800, 80);
      delay(90);
      noTone(BUZZER);
    }
  } else {
    // ignore letters A-D (or use them for extra features)
    tone(BUZZER, 600, 80);
    delay(90);
    noTone(BUZZER);
  }
}
