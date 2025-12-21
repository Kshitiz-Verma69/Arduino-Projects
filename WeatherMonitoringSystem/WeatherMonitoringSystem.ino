// Include DHT library
#include <DHT.h>

// DHT11 Sensor Configuration
#define DHTPIN 2          // DHT11 data pin connected to digital pin 2
#define DHTTYPE DHT11     // DHT sensor type
DHT dht(DHTPIN, DHTTYPE);

// Rain Sensor Configuration
#define RAIN_SENSOR_POWER 7   // Power pin to control rain sensor (reduces corrosion)
#define RAIN_SENSOR_DO 8      // Digital output from rain sensor  
#define RAIN_SENSOR_AO A1     // Analog output from rain sensor

// LDR Sensor Configuration
#define LDR_PIN A0            // LDR connected to analog pin A0

// LED Indicators
#define LED_RAIN 13           // LED to indicate rain detection
#define LED_LIGHT 12          // LED controlled by LDR (turns on when dark)

// LDR threshold for LED control
#define LIGHT_THRESHOLD 500   // Adjust this value based on your environment

void setup() {
  // Initialize serial communication
  Serial.begin(9600);
  Serial.println("Weather Monitoring System Starting...");
  Serial.println("=====================================");
  
  // Initialize DHT11 sensor
  dht.begin();
  
  // Configure Rain Sensor pins
  pinMode(RAIN_SENSOR_POWER, OUTPUT);
  pinMode(RAIN_SENSOR_DO, INPUT);
  digitalWrite(RAIN_SENSOR_POWER, LOW);  // Keep rain sensor off initially
  
  // Configure LDR pin
  pinMode(LDR_PIN, INPUT);
  
  // Configure LED indicators
  pinMode(LED_RAIN, OUTPUT);
  pinMode(LED_LIGHT, OUTPUT);
  digitalWrite(LED_RAIN, LOW);
  digitalWrite(LED_LIGHT, LOW);
  
  delay(2000);  // Wait for sensors to stabilize
  Serial.println("System Ready!\n");
}

void loop() {
  // === DHT11 - Temperature and Humidity ===
  float temperature = dht.readTemperature();    // Read temperature in Celsius
  float humidity = dht.readHumidity();          // Read humidity
  
  // === Rain Sensor ===
  // Power on the rain sensor only when reading (extends sensor life)
  digitalWrite(RAIN_SENSOR_POWER, HIGH);
  delay(10);  // Short delay for sensor to stabilize
  
  int rainDigital = digitalRead(RAIN_SENSOR_DO);  // Digital reading (0 = rain detected)
  int rainAnalog = analogRead(RAIN_SENSOR_AO);    // Analog reading (0-1023)
  
  digitalWrite(RAIN_SENSOR_POWER, LOW);  // Power off rain sensor
  
  // === LDR - Light Intensity ===
  int lightLevel = analogRead(LDR_PIN);  // Read light level (0-1023)
  
  // === LDR LED Control ===
  // Turn LED ON when it's DARK, OFF when it's BRIGHT
  if (lightLevel < LIGHT_THRESHOLD) {
    digitalWrite(LED_LIGHT, HIGH);  // Turn LED ON (Dark condition)
  } else {
    digitalWrite(LED_LIGHT, LOW);   // Turn LED OFF (Bright condition)
  }
  
  // === Display Readings ===
  Serial.println("=====================================");
  Serial.println("       WEATHER MONITORING DATA       ");
  Serial.println("=====================================");
  
  // Temperature and Humidity
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("DHT11: Failed to read from sensor!");
  } else {
    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");
    
    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  }
  
  Serial.println("-------------------------------------");
  
  // Rain Status
  Serial.print("Rain Sensor (Digital): ");
  if (rainDigital == LOW) {
    Serial.println("RAIN DETECTED!");
    digitalWrite(LED_RAIN, HIGH);  // Turn on LED
  } else {
    Serial.println("No Rain");
    digitalWrite(LED_RAIN, LOW);   // Turn off LED
  }
  
  Serial.print("Rain Sensor (Analog): ");
  Serial.print(rainAnalog);
  Serial.print(" - ");
  
  // Interpret analog rain value
  if (rainAnalog < 300) {
    Serial.println("(Heavy Rain)");
  } else if (rainAnalog < 600) {
    Serial.println("(Moderate Rain)");
  } else if (rainAnalog < 900) {
    Serial.println("(Light Rain)");
  } else {
    Serial.println("(Dry)");
  }
  
  Serial.println("-------------------------------------");
  
  // Light Level
  Serial.print("Light Level: ");
  Serial.print(lightLevel);
  Serial.print(" - ");
  
  // Interpret light level
  if (lightLevel < 200) {
    Serial.println("(Dark) - LED AUTO ON");
  } else if (lightLevel < 500) {
    Serial.println("(Dim) - LED AUTO ON");
  } else if (lightLevel < 800) {
    Serial.println("(Bright) - LED AUTO OFF");
  } else {
    Serial.println("(Very Bright) - LED AUTO OFF");
  }
  
  Serial.println("-------------------------------------");
  
  // LED Status Display
  Serial.print("Rain LED Status: ");
  Serial.println(digitalRead(LED_RAIN) ? "ON" : "OFF");
  
  Serial.print("Light-Controlled LED Status: ");
  Serial.println(digitalRead(LED_LIGHT) ? "ON" : "OFF");
  
  Serial.println("=====================================\n");
  
  // Wait before next reading
  delay(3000);  // Read every 3 seconds
}
