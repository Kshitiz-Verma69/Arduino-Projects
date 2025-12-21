#include <TinyGPS++.h>
#include <SoftwareSerial.h>

// Define GPS module pins
static const int RXPin = 4, TXPin = 3;
static const uint32_t GPSBaud = 9600;

// Create GPS and serial objects
TinyGPSPlus gps;
SoftwareSerial gpsSerial(RXPin, TXPin);

void setup() {
  Serial.begin(9600);
  gpsSerial.begin(GPSBaud);

  Serial.println(F("📡 GPS Module Test"));
  Serial.println(F("Waiting for GPS signal..."));
  Serial.println(F("-------------------------------------"));
}

void loop() {
  // Continuously read data from GPS module
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());

    // Once new data is available
    if (gps.location.isUpdated()) {
      Serial.println(F("✅ Location Updated"));
      Serial.print(F("Latitude:  ")); Serial.println(gps.location.lat(), 6);
      Serial.print(F("Longitude: ")); Serial.println(gps.location.lng(), 6);

      if (gps.altitude.isValid()) {
        Serial.print(F("Altitude:  ")); Serial.print(gps.altitude.meters());
        Serial.println(F(" meters"));
      }

      if (gps.date.isValid() && gps.time.isValid()) {
        Serial.print(F("Date: "));
        Serial.print(gps.date.day()); Serial.print('/');
        Serial.print(gps.date.month()); Serial.print('/');
        Serial.println(gps.date.year());

        Serial.print(F("Time (UTC): "));
        Serial.print(gps.time.hour()); Serial.print(':');
        Serial.print(gps.time.minute()); Serial.print(':');
        Serial.println(gps.time.second());
      }

      Serial.println(F("-------------------------------------"));
    }
  }

  // Optional delay (can be small)
  delay(500);
}
