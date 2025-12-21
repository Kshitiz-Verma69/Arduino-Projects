#include "DHT.h"

#define DHTPIN 2        // Pin connected to the DHT11 data pin
#define DHTTYPE DHT11   // Define DHT 11 Sensor

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println("DHT11 Sensor Test Started...");
  dht.begin();
}

void loop() {
  float humidity = dht.readHumidity();     // Read humidity (%)
  float temperature = dht.readTemperature(); // Read temperature (°C)

  // Check if readings are valid
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT11 sensor!");
    return;
  }

  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");

  delay(2000); // Wait 2 seconds between readings
}
