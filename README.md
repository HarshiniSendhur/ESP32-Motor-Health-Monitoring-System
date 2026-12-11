# ESP32-Based Motor Health Monitoring System

An IoT-based motor health monitoring system designed to monitor motor operating conditions using ESP32, temperature, vibration, and current sensors with the Blynk IoT platform.

## 1. Project Overview

The ESP32-Based Motor Health Monitoring System aims to monitor important motor parameters such as temperature, vibration, and current.

The system uses multiple sensors connected to an ESP32 microcontroller to collect motor-related data. The collected readings are intended to be displayed through the Blynk IoT platform for remote monitoring.

The project aims to support early identification of abnormal motor operating conditions.

## 2. Objectives

- Monitor motor temperature.
- Measure motor vibration.
- Monitor motor current consumption.
- Display sensor readings through the Blynk IoT platform.
- Identify abnormal operating conditions.
- Provide motor ON/OFF control through a relay module.

## 3. Hardware Components

| Component | Purpose |
|---|---|
| ESP32 Dev Module | Main microcontroller |
| DS18B20 Temperature Sensor | Temperature monitoring |
| MPU6050 | Vibration measurement |
| INA219 | Current measurement |
| Relay Module | Motor switching control |
| DC Motor | Motor under monitoring |
| Breadboard | Circuit connections |
| Jumper Wires | Hardware interfacing |

## 4. Software and Technologies

- Arduino IDE
- Embedded C/C++
- ESP32 Board Package
- Blynk IoT Platform
- Arduino Libraries:
  - WiFi
  - BlynkSimpleEsp32
  - OneWire
  - DallasTemperature
  - Adafruit MPU6050
  - Adafruit Sensor
  - Adafruit INA219

## 5. Pin Configuration

| Component | ESP32 Pin |
|---|---|
| DS18B20 Data | GPIO 4 |
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| INA219 SDA | GPIO 21 |
| INA219 SCL | GPIO 22 |
| Relay IN | GPIO 23 |

## 6. Working Principle

1. ESP32 acts as the main controller.
2. DS18B20 measures temperature.
3. MPU6050 measures acceleration for vibration estimation.
4. INA219 measures current consumption.
5. ESP32 processes the sensor readings.
6. Sensor values are configured to be sent to the Blynk dashboard.
7. A relay module is used for motor ON/OFF control.
8. Threshold values are defined in the program to identify possible abnormal conditions.

## 7. Blynk Virtual Pin Configuration

| Virtual Pin | Parameter |
|---|---|
| V0 | Temperature |
| V1 | Vibration |
| V2 | Motor Current |
| V3 | Motor Health Status |
| V4 | Motor ON/OFF Control |

## 8. Threshold Values

| Parameter | Configured Threshold |
|---|---|
| Temperature | 70 °C |
| Vibration | 2.0 g |
| Current | 2.0 A |

These are initial software thresholds and require hardware testing and calibration.

## 9. Project Status

**Status: Hardware Integration and Testing**

The ESP32 firmware has been uploaded to the development board, and the relay module has been connected to the hardware setup.

An initial Blynk IoT dashboard demonstration has been captured, displaying motor temperature, vibration, current and motor status.

### Completed Activities
- ESP32 hardware setup.
- Sensor interfacing and circuit development.
- Arduino firmware development and upload.
- Relay module hardware connection.
- Initial Blynk IoT dashboard setup.
- Project documentation and image uploads.

### Ongoing Activities
- Verification of individual sensor readings.
- Relay switching functionality testing.
- Sensor calibration and threshold validation.
- Complete system integration testing.
- Motor health monitoring validation.

Full system performance and fault detection are still subject to further testing.

## 10. Future Enhancements

- Real-time motor condition monitoring.
- Improved vibration analysis.
- Automatic fault detection.
- Mobile notifications for abnormal conditions.
- Historical sensor data analysis.
- Improved motor protection.

## 11. Repository Structure

```text
ESP32-Motor-Health-Monitoring-System/
│
├── Motor_Health_Monitoring.ino
├── README.md
├── docs/
└── images/
```

## 12. Safety Note

Hardware testing should be performed with suitable electrical protection. Mains-powered motor connections should only be handled under qualified supervision.

## 13. Author

**Harshini**

Project: ESP32-Based Motor Health Monitoring System

---

*This repository is maintained for academic and educational purposes. Hardware validation and further improvements are in progress.*

::writing{variant="document" id="73192"}

## Project Images

### 1. Circuit Diagram
![Circuit Diagram](images/circuit_diagram.jpg)

### 2. Hardware Setup
![Hardware Setup](images/hardware_setup.jpg)

### 3. Blynk IoT Dashboard – Online
![Blynk Online](images/blynk_online.jpg)

### 4. Blynk IoT Dashboard – Offline
![Blynk Offline](images/blynk_offline.jpg)


:::
