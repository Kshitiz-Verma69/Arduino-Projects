
#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

// R307S TX -> Arduino D2
// R307S RX -> Arduino D3 through voltage divider

SoftwareSerial mySerial(2, 3);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

#define MAX_ID 127

uint8_t id;

// =================================================
// SETUP
// =================================================

void setup() {

  Serial.begin(9600);

  // Allow enough time to enter fingerprint ID
  Serial.setTimeout(15000);

  delay(100);

  Serial.println(F("\nR307S FINGERPRINT SYSTEM"));

  finger.begin(57600);

  if (finger.verifyPassword()) {
    Serial.println(F("Fingerprint sensor detected!"));
  }
  else {
    Serial.println(F("Sensor not detected!"));
    while (1);
  }

  finger.getTemplateCount();

  Serial.print(F("Stored fingerprints: "));
  Serial.println(finger.templateCount);

  showMenu();
}

// =================================================
// MAIN LOOP
// =================================================

void loop() {

  if (Serial.available()) {

    char command = Serial.read();

    if (command == '\n' || command == '\r' || command == ' ')
      return;

    switch (command) {

      case 'E':
      case 'e':
        enrollFingerprint();
        break;

      case 'V':
      case 'v':
        verifyFingerprint();
        break;

      case 'L':
      case 'l':
        listFingerprints();
        break;

      case 'D':
      case 'd':
        deleteFingerprint();
        break;

      case 'X':
      case 'x':
        clearDatabase();
        break;

      default:
        Serial.println(F("Invalid command!"));
        break;
    }

    showMenu();
  }
}

// =================================================
// MENU
// =================================================

void showMenu() {

  Serial.println(F("\n========== MENU =========="));
  Serial.println(F("E - Enroll fingerprint"));
  Serial.println(F("V - Verify fingerprint"));
  Serial.println(F("L - List registered IDs"));
  Serial.println(F("D - Delete fingerprint"));
  Serial.println(F("X - Clear entire database"));
  Serial.println(F("=========================="));
  Serial.println(F("Enter command:"));
}

// =================================================
// READ ID
// =================================================

uint8_t readNumber() {

  Serial.setTimeout(15000);

  // parseInt skips leftover Enter characters
  int num = Serial.parseInt();

  // Clear remaining CR/LF characters
  while (Serial.available()) {
    Serial.read();
  }

  if (num < 1 || num > MAX_ID) {
    return 0;
  }

  return (uint8_t)num;
}

// =================================================
// CHECK ID
// =================================================

int checkID(uint8_t check_id) {

  return finger.loadModel(check_id);
}

// =================================================
// ENROLLMENT
// =================================================

void enrollFingerprint() {

  Serial.println(F("\n===== ENROLLMENT MODE ====="));

  Serial.println(F("Enter ID (1-127):"));

  id = readNumber();

  if (id == 0) {
    Serial.println(F("Invalid ID!"));
    return;
  }

  // Check existing ID

  int check = checkID(id);

  if (check == FINGERPRINT_OK) {

    Serial.println(F("ID already registered!"));
    Serial.println(F("Choose another ID."));
    return;
  }

  if (check != FINGERPRINT_DBRANGEFAIL) {

    Serial.println(F("Unable to check ID."));
    Serial.println(F("Check sensor communication."));
    return;
  }

  Serial.print(F("Enrolling ID: "));
  Serial.println(id);

  int p = -1;

  // FIRST CAPTURE

  Serial.println(F("Place finger on sensor..."));

  while (p != FINGERPRINT_OK) {

    p = finger.getImage();

    if (p == FINGERPRINT_NOFINGER) {
      delay(100);
    }

    else if (p == FINGERPRINT_PACKETRECIEVEERR) {
      Serial.println(F("Communication error!"));
      return;
    }

    else if (p == FINGERPRINT_IMAGEFAIL) {
      Serial.println(F("Imaging error!"));
      return;
    }

    else if (p != FINGERPRINT_OK) {
      Serial.println(F("Capture error!"));
      return;
    }
  }

  Serial.println(F("Image taken"));

  p = finger.image2Tz(1);

  if (p != FINGERPRINT_OK) {
    Serial.println(F("First conversion failed!"));
    return;
  }

  Serial.println(F("Image converted"));

  // REMOVE FINGER

  Serial.println(F("Remove finger"));

  delay(2000);

  while (finger.getImage() != FINGERPRINT_NOFINGER) {
    delay(100);
  }

  Serial.println(F("Place SAME finger again"));

  // SECOND CAPTURE

  p = -1;

  while (p != FINGERPRINT_OK) {

    p = finger.getImage();

    if (p == FINGERPRINT_NOFINGER) {
      delay(100);
    }

    else if (p == FINGERPRINT_PACKETRECIEVEERR) {
      Serial.println(F("Communication error!"));
      return;
    }

    else if (p == FINGERPRINT_IMAGEFAIL) {
      Serial.println(F("Imaging error!"));
      return;
    }

    else if (p != FINGERPRINT_OK) {
      Serial.println(F("Capture error!"));
      return;
    }
  }

  Serial.println(F("Second image taken"));

  p = finger.image2Tz(2);

  if (p != FINGERPRINT_OK) {
    Serial.println(F("Second conversion failed!"));
    return;
  }

  Serial.println(F("Second image converted"));

  // CREATE MODEL

  Serial.println(F("Creating fingerprint model..."));

  p = finger.createModel();

  if (p == FINGERPRINT_OK) {
    Serial.println(F("Prints matched!"));
  }

  else if (p == FINGERPRINT_ENROLLMISMATCH) {
    Serial.println(F("Fingerprints did not match!"));
    return;
  }

  else {
    Serial.println(F("Model creation failed!"));
    return;
  }

  // STORE MODEL

  Serial.println(F("Saving fingerprint..."));

  p = finger.storeModel(id);

  if (p == FINGERPRINT_OK) {

    Serial.println(F("\nENROLLMENT SUCCESSFUL!"));

    Serial.print(F("Stored ID: "));
    Serial.println(id);

  }

  else {
    Serial.println(F("Storage failed!"));
    return;
  }

  finger.getTemplateCount();

  Serial.print(F("Total registered: "));
  Serial.println(finger.templateCount);
}

// =================================================
// VERIFICATION
// =================================================

void verifyFingerprint() {

  Serial.println(F("\n===== VERIFICATION MODE ====="));

  Serial.println(F("Place your finger..."));

  int p = -1;

  // CAPTURE

  while (p != FINGERPRINT_OK) {

    p = finger.getImage();

    if (p == FINGERPRINT_NOFINGER) {
      delay(100);
    }

    else if (p == FINGERPRINT_PACKETRECIEVEERR) {
      Serial.println(F("Communication error!"));
      return;
    }

    else if (p == FINGERPRINT_IMAGEFAIL) {
      Serial.println(F("Imaging error!"));
      return;
    }

    else if (p != FINGERPRINT_OK) {
      Serial.println(F("Capture error!"));
      return;
    }
  }

  Serial.println(F("Fingerprint captured!"));

  // CONVERT

  p = finger.image2Tz(1);

  if (p != FINGERPRINT_OK) {
    Serial.println(F("Image conversion failed!"));
    return;
  }

  // SEARCH

  Serial.println(F("Searching database..."));

  p = finger.fingerFastSearch();

  if (p == FINGERPRINT_OK) {

    Serial.println(F("\nACCESS GRANTED!"));

    Serial.print(F("Matched ID: "));
    Serial.println(finger.fingerID);

    Serial.print(F("Confidence: "));
    Serial.println(finger.confidence);

  }

  else if (p == FINGERPRINT_NOTFOUND) {

    Serial.println(F("\nACCESS DENIED!"));
    Serial.println(F("Fingerprint not registered."));

  }

  else {

    Serial.println(F("Search error!"));

  }
}

// =================================================
// LIST REGISTERED IDs
// =================================================

void listFingerprints() {

  Serial.println(F("\n===== REGISTERED IDs ====="));

  int count = 0;

  for (int i = 1; i <= MAX_ID; i++) {

    int p = finger.loadModel(i);

    if (p == FINGERPRINT_OK) {

      Serial.print(F("ID "));
      Serial.print(i);
      Serial.println(F(" : REGISTERED"));

      count++;
    }

    else if (p == FINGERPRINT_DBRANGEFAIL) {
      // Empty location
    }

    else {

      Serial.print(F("Error checking ID: "));
      Serial.println(i);

      Serial.println(F("Stopping database scan."));
      return;
    }
  }

  Serial.println(F("--------------------------"));

  Serial.print(F("Total registered: "));
  Serial.println(count);
}

// =================================================
// DELETE PARTICULAR ID
// =================================================

void deleteFingerprint() {

  Serial.println(F("\n===== DELETE MODE ====="));

  Serial.println(F("Enter ID to delete (1-127):"));

  uint8_t deleteID = readNumber();

  if (deleteID == 0) {
    Serial.println(F("Invalid ID!"));
    return;
  }

  int check = finger.loadModel(deleteID);

  if (check == FINGERPRINT_DBRANGEFAIL) {
    Serial.println(F("ID is not registered!"));
    return;
  }

  if (check != FINGERPRINT_OK) {
    Serial.println(F("Unable to check ID!"));
    return;
  }

  int p = finger.deleteModel(deleteID);

  if (p == FINGERPRINT_OK) {

    Serial.println(F("Fingerprint deleted successfully!"));

  }

  else {

    Serial.println(F("Deletion failed!"));
    return;
  }

  finger.getTemplateCount();

  Serial.print(F("Remaining fingerprints: "));
  Serial.println(finger.templateCount);
}

// =================================================
// CLEAR COMPLETE DATABASE
// =================================================

void clearDatabase() {

  Serial.println(F("\n===== CLEAR DATABASE ====="));

  Serial.println(F("WARNING: ALL fingerprints will be deleted!"));
  Serial.println(F("Type Y to confirm or N to cancel:"));

  char confirm = 0;

  // Ignore leftover Enter characters
  while (confirm == 0) {

    while (!Serial.available());

    char c = Serial.read();

    if (c == '\n' || c == '\r' || c == ' ' || c == '\t') {
      continue;
    }

    confirm = c;
  }

  if (confirm == 'Y' || confirm == 'y') {

    int p = finger.emptyDatabase();

    if (p == FINGERPRINT_OK) {
      Serial.println(F("All fingerprints deleted!"));
    }

    else {
      Serial.println(F("Database clearing failed!"));
    }
  }

  else {
    Serial.println(F("Operation cancelled."));
  }

  finger.getTemplateCount();

  Serial.print(F("Remaining fingerprints: "));
  Serial.println(finger.templateCount);
}
