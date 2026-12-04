## ESP32 ESP-NOW Wireless Sensor Monitoring System




## 🎥 Demo

[![Watch Demo on YouTube](https://img.shields.io/badge/Watch%20Demo-YouTube-red?logo=youtube)](https://youtu.be/_sQol250fcQ)

<table>
  <tr>
    <td align="center">
      <img src="https://github.com/Sasidu-Tech/ESP32-ESP-NOW-Wireless-Sensor-Monitor/blob/main/images/Dashboard/Dashboard%20(3).jpg" width="400">
    </td>
    <td align="center">
      <img src="https://github.com/Sasidu-Tech/ESP32-ESP-NOW-Wireless-Sensor-Monitor/blob/main/images/Hardware/hardware%20(2).jpg" width="400">
    </td>
  </tr>
</table>

A wireless IoT sensor monitoring system using ESP32, ESP32-S3, DHT11, ESP-NOW, and LovyanGFX.

Project Overview

This project uses two ESP32 microcontrollers to wirelessly monitor temperature and humidity.

- Transmitter: ESP32 DevKit V1 + DHT11
- Receiver: ESP32-S3 + 2.8-inch ILI9341 TFT Display
- Wireless Communication: ESP-NOW
- Display Library: LovyanGFX

The transmitter reads temperature and humidity values from the DHT11 sensor and sends the data wirelessly to the ESP32-S3 receiver.

The receiver displays the sensor readings through a TFT dashboard.

System Architecture

DHT11 Sensor
     |
     v
ESP32 DevKit V1
  (Transmitter)
     |
     | ESP-NOW
     |
     v
ESP32-S3
  (Receiver)
     |
     v
ILI9341 TFT Display
     |
     v
Temperature & Humidity Dashboard

Hardware Components

Component| Quantity
ESP32 DevKit V1| 1
ESP32-S3 2.8-inch TFT Display| 1
DHT11 Sensor Module| 1
Jumper Wires| As required

Software & Libraries

- Arduino IDE
- ESP32 Arduino Core
- LovyanGFX
- DHT Sensor Library
- Adafruit Unified Sensor
- ESP-NOW

DHT11 Wiring

DHT11| ESP32 DevKit V1
VCC| 3.3V
DATA| GPIO 4
GND| GND

ESP32-S3 Display Pin Configuration

Display Signal| GPIO
CS| 10
DC| 46
SCLK| 12
MOSI| 11
MISO| 13
Backlight| 45
RST| -1

Dashboard Features

- Real-time temperature monitoring
- Real-time humidity monitoring
- ESP-NOW wireless communication
- Connection status monitoring
- Sensor disconnection detection
- TFT graphical dashboard

Project Structure

Transmitter/
    ESP32_DHT11_Transmitter.ino

Receiver/
    ESP32_S3_Dashboard_Receiver.ino

Documentation/
Images/
README.md
LICENSE

How It Works

1. DHT11 measures temperature and humidity.
2. ESP32 DevKit V1 reads the sensor values.
3. ESP-NOW transmits the sensor data wirelessly.
4. ESP32-S3 receives the data.
5. LovyanGFX updates the TFT dashboard.
6. The dashboard indicates the sensor connection status.

Future Improvements

- Animated temperature gauges
- Humidity progress indicator
- Wireless signal monitoring
- Touchscreen controls
- Additional environmental sensors

Developer

Sasidu Wishshanka

BICT Undergraduate | Rajarata University of Sri Lanka

GitHub: "Sasidu-Tech" (https://github.com/Sasidu-Tech)

LinkedIn: "Sasidu Wishshanka" (https://www.linkedin.com/in/sasidu-wishshanka-434938428)

License

This project is licensed under the MIT License.
