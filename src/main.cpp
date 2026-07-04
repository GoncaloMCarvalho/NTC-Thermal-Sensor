#include <Arduino.h>

// ESP32 pin definition (safe on ADC1)
const int greenLEDPin = 25;
const int yellowLEDPin = 26;
const int redLEDPin = 27;
const int thermistorPin = 34; 

// Thermistor specifications (NTC 100kOhm, Beta 3950K)
const float R_NOMINAL = 100000.0; // 100k ohms at 25°C
const float T_NOMINAL = 298.15;   // 25°C in Kelvin
const float BETA = 3950.0;        // Beta parameter

// Fixed series resistor value (must physically be 100k ohms)
const float R1 = 100000.0; 

void setup() {
  pinMode(greenLEDPin, OUTPUT);
  pinMode(yellowLEDPin, OUTPUT);
  pinMode(redLEDPin, OUTPUT);
  
  // ESP32 default baudrate
  Serial.begin(115200);
}

void loop() {
  int rawADC = analogRead(thermistorPin);
  
  // Prevent division by zero if ADC reads 0
  if (rawADC == 0) rawADC = 1;

  // Calculate NTC resistance
  // ESP32 ADC has 12-bit resolution (0 to 4095)
  float R_NTC = R1 * (4095.0 / (float)rawADC - 1.0);
  
  // Temperature calculation using the Beta equation
  float temperatureKelvin = 1.0 / ( (1.0 / T_NOMINAL) + (1.0 / BETA) * log(R_NTC / R_NOMINAL) );
  float temperatureCelsius = temperatureKelvin - 273.15;

  // Debugging output on Serial Monitor
  Serial.print("Raw ADC (12-bit): "); Serial.print(rawADC);
  Serial.print(" | Resistance: "); Serial.print(R_NTC);
  Serial.print(" | Temp: "); 
  Serial.print(temperatureCelsius); Serial.println(" °C");

  // Clear previous LED state
  digitalWrite(redLEDPin, LOW);
  digitalWrite(greenLEDPin, LOW);
  digitalWrite(yellowLEDPin, LOW);

  // Temperature threshold logic
  if (temperatureCelsius < 18.0)
    digitalWrite(greenLEDPin, HIGH);

  else if (temperatureCelsius >= 18.0 && temperatureCelsius <= 25.0)
    digitalWrite(yellowLEDPin, HIGH);
    
  else
    digitalWrite(redLEDPin, HIGH);
  
  // Small delay to prevent overload
  delay(500);
}