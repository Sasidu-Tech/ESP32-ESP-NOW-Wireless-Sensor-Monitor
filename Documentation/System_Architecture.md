System Architecture

1. Introduction

This project is an ESP32-based wireless sensor monitoring system that uses ESP-NOW communication to transmit temperature and humidity data from an ESP32 DevKit V1 to an ESP32-S3 display module.

The received sensor values are displayed on a 2.8-inch TFT LCD using the LovyanGFX library.

2. System Overview

The system consists of two main devices:

1. Transmitter Unit

- ESP32 DevKit V1
- DHT11 Temperature and Humidity Sensor
- ESP-NOW wireless communication

2. Receiver Unit

- ESP32-S3
- 2.8-inch ILI9341 TFT LCD Touch Display
- LovyanGFX display library
- ESP-NOW wireless communication

3. System Architecture Diagram

       TRANSMITTER UNIT
  ┌─────────────────────────┐
  │      ESP32 DevKit V1    │
  │                         │
  │     ┌─────────────┐     │
  │     │    DHT11    │     │
  │     │ Temperature │     │
  │     │  Humidity   │     │
  │     └──────┬──────┘     │
  │            │            │
  │      Read Sensor Data   │
  │            │            │
  │       ESP-NOW TX        │
  └────────────┬────────────┘
               │
               │ Wireless
               │ Communication
               ▼
       RECEIVER UNIT
  ┌─────────────────────────┐
  │        ESP32-S3         │
  │                         │
  │       ESP-NOW RX        │
  │            │            │
  │     Process Sensor Data │
  │            │            │
  │      LovyanGFX Library  │
  │            │            │
  │            ▼            │
  │     ┌──────────────┐    │
  │     │  TFT Display │    │
  │     │              │    │
  │     │ Temperature  │    │
  │     │ Humidity     │    │
  │     │ Connection   │    │
  │     │ Status       │    │
  │     └──────────────┘    │
  └─────────────────────────┘

4. Working Principle

Step 1 – Sensor Data Collection

The DHT11 sensor measures:

- Temperature (°C)
- Relative Humidity (%)

The ESP32 DevKit V1 reads these values through its GPIO pin.

Step 2 – Data Transmission

The transmitter sends the sensor readings wirelessly using ESP-NOW.

ESP-NOW allows ESP32 devices to communicate directly without requiring a Wi-Fi router or internet connection.

Step 3 – Data Reception

The ESP32-S3 receives the transmitted sensor data through ESP-NOW.

The received temperature and humidity values are processed by the receiver program.

Step 4 – Display Output

The LovyanGFX library controls the ILI9341 TFT display.

The dashboard displays:

- Temperature
- Humidity
- ESP-NOW connection status

5. Communication Technology

ESP-NOW

ESP-NOW is a wireless communication protocol developed by Espressif for ESP32 and other supported devices.

Advantages:

- Direct device-to-device communication
- No Wi-Fi router required
- Low communication overhead
- Suitable for IoT applications

6. Software Architecture

Component| Technology
Transmitter| ESP32 DevKit V1
Sensor| DHT11
Receiver| ESP32-S3
Wireless Protocol| ESP-NOW
Display| ILI9341 TFT LCD
Display Library| LovyanGFX
Development Environment| Arduino IDE
Programming Language| C/C++

7. Future Improvements

- Add additional sensors.
- Display sensor data using graphical charts.
- Add real-time clock functionality.
- Store sensor readings.
- Develop a mobile monitoring application.
- Add IoT cloud connectivity.

8. Conclusion

This project demonstrates wireless sensor data communication using ESP32 and ESP-NOW. It combines sensor integration, embedded programming, wireless communication, and graphical display development in a practical IoT application.
