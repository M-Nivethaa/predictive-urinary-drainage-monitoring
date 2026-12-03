# Predictive Non-Invasive Urinary Drainage Monitoring System

## Project Overview
The Predictive Non-Invasive Urinary Drainage Monitoring System is an IoT-based prototype designed to monitor urine collection bottle levels without interfering with the urine drainage path.

The system uses an ESP32 microcontroller and an ultrasonic sensor to measure the distance between the sensor and the liquid level. The measured distance is displayed on an LCD, and a buzzer provides alerts when the bottle reaches a predefined threshold.

## Objectives
- Monitor urine collection bottle levels in real time.
- Detect different bottle filling levels.
- Provide visual updates through an LCD display.
- Generate buzzer alerts when the bottle reaches the configured threshold.
- Support safer and more efficient urine drainage monitoring.

## Hardware Components
- ESP32 Microcontroller
- HC-SR04 Ultrasonic Sensor
- 16×2 LCD Display
- Buzzer
- Connecting wires
- Power supply

## Software and Technologies
- Arduino IDE
- Embedded C/C++
- ESP32
- Ultrasonic sensing

## Working Principle
1. The ultrasonic sensor measures the distance to the urine surface.
2. ESP32 receives the sensor readings.
3. The system compares the measured distance with predefined thresholds.
4. The LCD displays the distance and bottle status.
5. The buzzer activates when the configured full-level threshold is reached.

## Monitoring Levels

| Distance | Status |
|---|---|
| Above 10 cm | Bottle Low |
| 5–10 cm | Warning: Medium |
| Below 5 cm | Alert: Full |

The system also displays a sensor error message when no valid echo is detected.

## Project Implementation
The prototype demonstrates non-invasive liquid-level monitoring using ultrasonic sensing, real-time display updates and audible alerts.

## Future Enhancements
- Urine accumulation rate calculation.
- Predictive time-to-threshold estimation.
- Wireless monitoring through an IoT dashboard.
- Multi-patient monitoring.
- Advanced abnormal drainage detection.

## Note
This is an academic prototype and is not intended to replace clinical monitoring equipment.

## Project Domain
Internet of Things (IoT) | Embedded Systems | Healthcare Technology
