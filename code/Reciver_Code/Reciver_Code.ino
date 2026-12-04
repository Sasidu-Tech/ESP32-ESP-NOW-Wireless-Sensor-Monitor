
#include <WiFi.h>
#include <esp_now.h>

typedef struct {
  float temperature;
  float humidity;
} SensorData;

SensorData receivedData;

// Receive callback
void onDataRecv(
  const esp_now_recv_info_t *info,
  const uint8_t *incomingData,
  int len
) {

  if (len != sizeof(SensorData)) {
    Serial.println("Invalid Data!");
    return;
  }

  memcpy(&receivedData, incomingData,
         sizeof(receivedData));

  Serial.println();
  Serial.println("=== SENSOR DATA RECEIVED ===");

  Serial.print("Temperature: ");
  Serial.print(receivedData.temperature);
  Serial.println(" C");

  Serial.print("Humidity: ");
  Serial.print(receivedData.humidity);
  Serial.println(" %");

  Serial.println("============================");
}

void setup() {

  Serial.begin(115200);

  WiFi.mode(WIFI_STA);

  delay(500);

  Serial.println("ESP32-S3 RECEIVER");
  Serial.print("MAC: ");
  Serial.println(WiFi.macAddress());

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW Init Failed!");
    return;
  }

  esp_now_register_recv_cb(onDataRecv);

  Serial.println("ESP-NOW Receiver Ready!");
  Serial.println("Waiting for sensor data...");
}

void loop() {

  // Data received through callback

}
