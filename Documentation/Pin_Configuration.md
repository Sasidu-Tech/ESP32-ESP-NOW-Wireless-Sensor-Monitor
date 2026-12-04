Pin Configuration

1. Introduction

This document describes the hardware pin connections used in the ESP32 ESP-NOW Wireless Sensor Monitor project.

The system contains two units:

1. ESP32 DevKit V1 – Sensor Transmitter
2. ESP32-S3 – Wireless Receiver and Display

---

2. Transmitter – ESP32 DevKit V1

DHT11 Sensor Connections

DHT11 Pin| ESP32 DevKit V1
VCC| 3.3V
DATA| GPIO 4
GND| GND

Connection Diagram

       DHT11 SENSOR
      ┌─────────────┐
      │             │
      │   VCC ──────┼──── 3.3V
      │   DATA ─────┼──── GPIO 4
      │   GND ──────┼──── GND
      │             │
      └─────────────┘

Transmitter Pin Summary

Component| ESP32 Pin
DHT11 DATA| GPIO 4
Sensor VCC| 3.3V
Sensor GND| GND

---

3. Receiver – ESP32-S3

The receiver uses a 2.8-inch TFT LCD display with an ILI9341 display controller and FT6336G touch controller.

3.1 ILI9341 TFT Display Connections

Display Signal| ESP32-S3 Pin
CS| GPIO 10
DC| GPIO 46
SCLK| GPIO 12
MOSI| GPIO 11
MISO| GPIO 13
Backlight (BL)| GPIO 45
RST| Not connected (configured as -1)

3.2 FT6336G Touch Controller Connections

Touch Signal| ESP32-S3 Pin
SDA| GPIO 16
SCL| GPIO 15
RST| GPIO 18
INT| GPIO 17
I2C Address| 0x38

Receiver Pin Summary

Component| ESP32-S3 Pin
TFT CS| GPIO 10
TFT DC| GPIO 46
TFT SCLK| GPIO 12
TFT MOSI| GPIO 11
TFT MISO| GPIO 13
TFT Backlight| GPIO 45
TFT Reset| -1
Touch SDA| GPIO 16
Touch SCL| GPIO 15
Touch Reset| GPIO 18
Touch Interrupt| GPIO 17

---

4. Display Configuration

The display uses the following configuration:

Setting| Value
Display Controller| ILI9341
Display Resolution| 320 × 240 (Landscape)
Display Library| LovyanGFX
SPI Host| SPI2_HOST
SPI Write Frequency| 40 MHz
SPI Read Frequency| 16 MHz
Display Rotation| 1
Backlight Control| GPIO 45 – HIGH

Important: The backlight must be enabled in the receiver program.

pinMode(45, OUTPUT);
digitalWrite(45, HIGH);

---

5. Hardware Notes

- Connect all GND pins to the appropriate common ground.
- Use a stable power supply for the ESP32-S3 display board.
- Check the display and touch pin configuration before uploading code.
- Avoid applying 5V signals directly to ESP32 GPIO pins.
- The transmitter and receiver must use compatible ESP-NOW communication settings.

6. Conclusion

This pin configuration document provides the hardware connection details for the ESP32 wireless sensor monitoring system. Follow these connections when assembling or troubleshooting the project.
