const int ledPin = LED_BUILTIN;

// Morse Code Dictionary (A-Z and 0-9)
const char* getMorse(char ch) {
  switch (toupper(ch)) {
    case 'A': return ".-";
    case 'B': return "-...";
    case 'C': return "-.-.";
    case 'D': return "-..";
    case 'E': return ".";
    case 'F': return "..-.";
    case 'G': return "--.";
    case 'H': return "....";
    case 'I': return "..";
    case 'J': return ".---";
    case 'K': return "-.-";
    case 'L': return ".-..";
    case 'M': return "--";
    case 'N': return "-.";
    case 'O': return "---";
    case 'P': return ".--.";
    case 'Q': return "--.-";
    case 'R': return ".-.";
    case 'S': return "...";
    case 'T': return "-";
    case 'U': return "..-";
    case 'V': return "...-";
    case 'W': return ".--";
    case 'X': return "-..-";
    case 'Y': return "-.--";
    case 'Z': return "--..";
    case '0': return "-----";
    case '1': return ".----";
    case '2': return "..---";
    case '3': return "...--";
    case '4': return "....-";
    case '5': return ".....";
    case '6': return "-....";
    case '7': return "--...";
    case '8': return "---..";
    case '9': return "----.";
    default:  return ""; // Ignore unsupported characters
  }
}

void dot() {
  digitalWrite(ledPin, HIGH);
  delay(200);
  digitalWrite(ledPin, LOW);
  delay(200);
}

void dash() {
  digitalWrite(ledPin, HIGH);
  delay(600);
  digitalWrite(ledPin, LOW);
  delay(200);
}

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Serial.println("UART Morse Code Translator");
  Serial.println("Type a message and press Enter:");
}

void loop() {
  if (Serial.available()) {
    String msg = Serial.readStringUntil('\n');  // Read full line
    Serial.print("Translating: ");
    Serial.println(msg);

    for (int i = 0; i < msg.length(); i++) {
      char ch = msg.charAt(i);

      if (ch == ' ') {
        delay(1400); // Space between words
        continue;
      }

      const char* morse = getMorse(ch);
      if (*morse != '\0') {
        Serial.print(ch);
        Serial.print(" = ");
        Serial.println(morse);

        while (*morse) {
          if (*morse == '.') dot();
          else if (*morse == '-') dash();
          morse++;
        }
        delay(600); // Space between letters
      }
    }

    Serial.println("\nDone. Type next message:");
  }
}
