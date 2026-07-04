# NTC Thermal Sensor Monitor (ESP32)

## Overview
A hardware project exploring analog temperature measurements using an NTC thermistor. The system reads voltage variations across a voltage divider, calculates the corresponding temperature using the Beta parameter equation, and triggers a visual LED warning system based on predefined temperature thresholds.

## Features
- **Accurate Mathematical Modeling:** Implements the Beta equation optimized for a 100kΩ NTC (Beta = 3950K) to convert non-linear 12-bit ADC readings into accurate temperature values (Celsius and Kelvin).
- **Conditional Alert System:** Provides immediate visual feedback through a solid tri-color LED setup representing different temperature states (Cold, Optimal, Hot).

## Sensor Specifications
- **Type:** NTC Thermistor (THT package)
- **Nominal Resistance:** 100kΩ at 25°C
- **Beta Constant (B-value):** 3950K
- **Operating Range:** -55°C to 125°C
- **Power Rating:** 3.5 mW

## Hardware & Pinout Mapping
- **Microcontroller:** ESP32 (Developed in PlatformIO)
- **Components:** 1x 100kΩ NTC Thermistor, 1x 100kΩ Resistor (for voltage divider), 3x LEDs (Red, Yellow, Green), Resistors

| ESP32 Pin | Connection | Description |
| :--- | :--- | :--- |
| `GPIO 34` (ADC1) | Thermistor Divider | Point between the NTC and the 100kΩ series resistor |
| `GPIO 25` | Green LED | Turns on when temperature is < 18.0°C |
| `GPIO 26` | Yellow LED | Turns on when temperature is between 18.0°C and 25.0°C |
| `GPIO 27` | Red LED | Turns on when temperature is > 25.0°C |
| `3V3` | NTC VCC | Power to the top of the voltage divider (Do NOT use 5V) |
| `GND` | Common Ground | Connected to the bottom of the voltage divider and LEDs |

## Known Hardware Limitations & Calibration
During physical testing, a deviation of approximately +4.5°C was observed compared to a high-precision reference thermometer. This is a common and expected hardware behavior caused by two main factors:

1. **ESP32 ADC Non-Linearity:** The internal Analog-to-Digital Converter of the ESP32 is highly non-linear, especially at the extremes of its measurement range, requiring physical multi-point calibration for absolute precision.
2. **Component Tolerance:** Standard resistors often have a 5% tolerance. A nominal 100kΩ resistor may physically measure 95kΩ or 105kΩ, which shifts the voltage divider output and distorts the Beta parameter calculations.

**Recommendation for re-use:** The code provides the pure mathematical model. If absolute precision is required in your specific circuit, it is recommended to implement a software offset tailored to your individual hardware components.