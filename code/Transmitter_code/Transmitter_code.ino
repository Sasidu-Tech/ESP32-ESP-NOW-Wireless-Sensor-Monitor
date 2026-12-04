#include <WiFi.h>
#include <esp_now.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ESP32-S3 Receiver MAC Address
uint8_t receiverAddress[] = {
  0x7C, 0xE8, 0xB1,
  0xB2, 0x58, 0x68
};

// Data structure
typedef struct {
  float temperature;
  float humidity;
} SensorData;

SensorData sensorData;

void setup() {

  Serial.begin(115200);

  dht.begin();

  WiFi.mode(WIFI_STA);

  Serial.println("ESP32 TRANSMITTER");
  Serial.println(WiFi.macAddress());

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  // Register Receiver
  esp_now_peer_info_t peerInfo = {};

  memcpy(peerInfo.peer_addr, receiverAddress, 6);

  peerInfo.channel = 0;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add receiver!");
    return;
  }

  Serial.println("ESP-NOW Ready!");
}

void loop() {

  sensorData.temperature = dht.readTemperature();
  sensorData.humidity = dht.readHumidity();

  if (isnan(sensorData.temperature) ||
      isnan(sensorData.humidity)) {

    Serial.println("DHT11 Read Failed!");

    delay(2000);
    return;
  }

  esp_err_t result = esp_now_send(
    receiverAddress,
    (uint8_t *)&sensorData,
    sizeof(sensorData)
  );

  Serial.println("--------------------");

  Serial.print("Temperature: ");
  Serial.print(sensorData.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(sensorData.humidity);
  Serial.println(" %");

  if (result == ESP_OK) {
    Serial.println("Packet submitted!");
  } else {
    Serial.println("Send Error!");
  }

  delay(2000);
}