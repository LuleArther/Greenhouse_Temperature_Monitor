// Arduino Greenhouse Temperature Monitor
// Author: Lule Arther
// Description: Reads temperature from an LM35 sensor, stores 20 readings,
// and blinks LEDs on pin 13 based on temperature range.

const int sensorPin = A0;   // Analog pin for temperature sensor
const int ledPin = 13;      // LED pin
float temperatureReadings[20];  // (i) Array to store 20 readings

void setup() {
  Serial.begin(9600);
  pinMode(ledPin, OUTPUT);
}

void loop() {
  // (ii) Acquire 20 temperature readings
  for (int i = 0; i < 20; i++) {
    int sensorValue = analogRead(sensorPin);
    float temperature = (sensorValue * 5.0 / 1023.0) * 100;  // Convert ADC to °C
    temperatureReadings[i] = temperature;

    Serial.print("Reading ");
    Serial.print(i + 1);
    Serial.print(": ");
    Serial.print(temperature);
    Serial.println(" °C");
    delay(500); // Wait before next reading
  }

  // (iii) Analyze readings and control LED
  for (int i = 0; i < 20; i++) {
    float temp = temperatureReadings[i];
    Serial.print("Analyzing: ");
    Serial.println(temp);

    if (temp < 18) {
      blinkLED(15, 500);   // Below 18°C
    } 
    else if (temp >= 18 && temp < 25) {
      blinkLED(15, 300);   // Between 18°C and 25°C
    } 
    else if (temp >= 25 && temp < 30) {
      blinkLED(20, 100);   // Between 25°C and 30°C
    } 
    else {
      digitalWrite(ledPin, HIGH);  // Above 30°C
      Serial.println("Temperature exceeds 30°C - LED ON");
      delay(2000);
      digitalWrite(ledPin, LOW);   // optional reset
    }
  }

  delay(2000); // small pause before next loop
}

// Function to blink LED
void blinkLED(int times, int interval) {
  for (int j = 0; j < times; j++) {
    digitalWrite(ledPin, HIGH);
    delay(interval);
    digitalWrite(ledPin, LOW);
    delay(interval);
  }
}
