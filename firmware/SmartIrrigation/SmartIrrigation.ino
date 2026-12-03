#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// Initialize the LCD (address 0x27, 16 columns and 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define the DHT11 sensor
#define DHTPIN 2     // Pin where the DHT11 is connected
#define DHTTYPE DHT11   // DHT 11
DHT dht(DHTPIN, DHTTYPE);

const int buzzerPin = 9;          // Pin connected to the piezo buzzer
const int potPin = A0;            // Pin connected to the potentiometer
const int ledPin = 10;            // Pin connected to the LED
const int soilMoisturePin = A1;   // Pin connected to the soil moisture sensor
const int relayPin = 8;            // Pin connected to the relay module
const int waterLevelSensorPin = A2; // Pin connected to the water level sensor

void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(relayPin, OUTPUT); // Set relay pin as output
  
  // Initialize the LCD
  lcd.begin(16, 2);
  lcd.backlight(); // Turn on the backlight
  // Start the DHT sensor
  dht.begin();
}

void loop() {
  int potValue = analogRead(potPin); // Read the potentiometer value (0-1023)
  int volume = map(potValue, 0, 1023, 0, 125); // Map to PWM range (0-125)
  int ledBrightness = map(potValue, 0, 1023, 0, 255); // Map to LED brightness (0-255)
  
  int soilMoistureValue = analogRead(soilMoisturePin); // Read soil moisture value
  int moistureLevel = map(soilMoistureValue, 0, 1023, 100, 0); // Inverted mapping to percentage (100-0)

  // Read temperature and humidity from DHT11
  float t = dht.readTemperature(); // Celsius

  // Check if any reads failed and exit early (to try again).
  if (isnan(t)) {
    lcd.setCursor(0, 0);
    lcd.print("DHT11 Error     "); // Display error message
  } else {
    // Display temperature and humidity
    lcd.setCursor(9, 0);
    lcd.print("T: ");
    lcd.print((int)t);
    lcd.print("C");
  }

  // Read water level from the water level sensor
  int waterLevelValue = analogRead(waterLevelSensorPin); // Read water level value
  int waterLevel = map(waterLevelValue, 0, 1023, 0, 100); // Inverted mapping to percentage (100-0)

  // Display the water level
  lcd.setCursor(0, 0); // Move to the second line
  lcd.print("W: ");
  lcd.print(waterLevel);
  lcd.print("%"); // Extra spaces to clear previous values

  // Control the buzzer, LED, and relay based on moisture level
  if (moistureLevel < 30) { // Threshold for dry soil
    // Soil is dry, turn on the pump
    digitalWrite(relayPin, HIGH); // Activate the relay to turn on the pump

    // Blink the buzzer and LED as an alert
    for (int i = 0; i < 5; i++) { // Blink 5 times
      if (potValue > 0) { // Check if the potentiometer value is greater than 0
        analogWrite(buzzerPin, volume); // Set the volume on the buzzer
        analogWrite(ledPin, ledBrightness); // Set the brightness of the LED 
        // Display the moisture level
        lcd.setCursor(0, 1); // Move to the second line
        lcd.print("Moisture: ");
        lcd.print(moistureLevel);
        lcd.print("%   "); // Extra spaces to clear previous values
      } else {
        analogWrite(buzzerPin, 0); // Ensure the buzzer is off if potValue is 0
        analogWrite(ledPin, 0); // Ensure the LED is off if potValue is 0
      }
      delay(500); // Wait for 500 ms
      analogWrite(buzzerPin, 0); // Turn off the buzzer
      analogWrite(ledPin, 0); // Turn the LED off
    }

    // Update the LCD with alert message
    lcd.setCursor(0, 1); // Move to the second line
    lcd.print("ALERT: Dry Soil! "); // Print alert message
    delay(2000); // Wait for 2 seconds to display the alert

    // Clear the alert message
    lcd.setCursor(0, 1); // Move to the second line
    lcd.print("                "); // Print spaces to clear the line
  } else {
    // Soil is moist, turn everything off
    digitalWrite(relayPin, LOW); // Ensure the relay is off
    analogWrite(buzzerPin, 0); // Ensure the buzzer is off
    analogWrite(ledPin, 0); // Ensure the LED is off

    // Display the moisture level
    lcd.setCursor(0, 1); // Move to the second line
    lcd.print("Moisture: ");
    lcd.print(moistureLevel);
    lcd.print("%   "); // Extra spaces to clear previous values
  }

  delay(500); // Delay before the next loop iteration
}