#include <WiFi.h>
#include <esp_now.h>
#include <LovyanGFX.hpp>

// =====================================
// DISPLAY CONFIGURATION
// =====================================

class LGFX : public lgfx::LGFX_Device {

  lgfx::Panel_ILI9341 panel;
  lgfx::Bus_SPI bus;

public:

  LGFX() {

    auto bcfg = bus.config();

    bcfg.spi_host = SPI2_HOST;
    bcfg.spi_mode = 0;
    bcfg.freq_write = 40000000;
    bcfg.freq_read = 16000000;

    bcfg.pin_sclk = 12;
    bcfg.pin_mosi = 11;
    bcfg.pin_miso = 13;
    bcfg.pin_dc = 46;

    bus.config(bcfg);
    panel.setBus(&bus);

    auto pcfg = panel.config();

    pcfg.pin_cs = 10;
    pcfg.pin_rst = -1;

    pcfg.panel_width = 240;
    pcfg.panel_height = 320;

    pcfg.offset_x = 0;
    pcfg.offset_y = 0;

    pcfg.invert = false;
    pcfg.rgb_order = false;

    panel.config(pcfg);

    setPanel(&panel);
  }
};

LGFX tft;

// =====================================
// ESP-NOW DATA
// =====================================

typedef struct {

  float temperature;
  float humidity;

} SensorData;

SensorData receivedData;

float temperature = 0;
float humidity = 0;

bool sensorOnline = false;

unsigned long lastReceived = 0;

volatile bool newDataAvailable = false;
bool dashboardNeedsUpdate = true;

// =====================================
// COLORS
// =====================================

#define BG       0x0841
#define CARD     0x10A2
#define CYAN     0x07FF
#define BLUE     0x04BF
#define GREEN    0x07E0
#define RED      0xF800
#define WHITE    0xFFFF
#define GREY     0x8410

// =====================================
// HEADER
// =====================================

void drawHeader() {

  tft.fillScreen(BG);

  tft.setTextColor(CYAN);
  tft.setTextSize(2);

  tft.setCursor(15, 12);
  tft.println("SENSOR MONITOR");

  tft.setTextColor(GREY);
  tft.setTextSize(1);

  tft.setCursor(15, 38);
  tft.println("ESP32-S3 WIRELESS IoT");

  tft.drawFastHLine(10, 55, 300, GREY);
}

// =====================================
// TEMPERATURE
// =====================================

void drawTemperature() {

  tft.fillRoundRect(10, 70, 145, 100, 10, CARD);
  tft.drawRoundRect(10, 70, 145, 100, 10, CYAN);

  tft.setTextColor(CYAN);
  tft.setTextSize(2);

  tft.setCursor(20, 82);
  tft.print("TEMP");

  tft.setTextColor(WHITE);
  tft.setTextSize(3);

  tft.setCursor(20, 120);

  if (sensorOnline) {
    tft.printf("%.1f", temperature);
  } else {
    tft.print("--.-");
  }

  tft.setTextSize(2);
  tft.print(" C");
}

// =====================================
// HUMIDITY
// =====================================

void drawHumidity() {

  tft.fillRoundRect(165, 70, 145, 100, 10, CARD);
  tft.drawRoundRect(165, 70, 145, 100, 10, BLUE);

  tft.setTextColor(BLUE);
  tft.setTextSize(2);

  tft.setCursor(175, 82);
  tft.print("HUMIDITY");

  tft.setTextColor(WHITE);
  tft.setTextSize(3);

  tft.setCursor(175, 120);

  if (sensorOnline) {
    tft.printf("%.1f", humidity);
  } else {
    tft.print("--.-");
  }

  tft.setTextSize(2);
  tft.print(" %");
}

// =====================================
// CONNECTION STATUS
// =====================================

void drawStatus() {

  tft.fillRoundRect(10, 185, 300, 65, 10, CARD);

  tft.setTextColor(WHITE);
  tft.setTextSize(2);

  tft.setCursor(20, 195);
  tft.print("ESP-NOW STATUS");

  tft.setCursor(20, 222);

  if (sensorOnline) {

    tft.setTextColor(GREEN);
    tft.print("CONNECTED");

  } else {

    tft.setTextColor(RED);
    tft.print("DISCONNECTED");

  }
}

// =====================================
// FOOTER
// =====================================

void drawFooter() {

  tft.drawFastHLine(10, 265, 300, GREY);

  tft.setTextColor(GREY);
  tft.setTextSize(1);

  tft.setCursor(15, 275);
  tft.print("ESP32-S3 | ESP-NOW");

  tft.setCursor(15, 292);
  tft.print("DHT11 SENSOR MONITOR");
}

// =====================================
// DASHBOARD UPDATE
// =====================================

void updateDashboard() {

  drawTemperature();
  drawHumidity();
  drawStatus();
  drawFooter();

}

// =====================================
// ESP-NOW RECEIVE CALLBACK
// =====================================

void onDataRecv(
  const esp_now_recv_info_t *info,
  const uint8_t *incomingData,
  int len
) {

  if (len != sizeof(SensorData)) {
    return;
  }

  memcpy(
    &receivedData,
    incomingData,
    sizeof(receivedData)
  );

  newDataAvailable = true;
}

// =====================================
// SETUP
// =====================================

void setup() {

  Serial.begin(115200);

  // Backlight ON
  pinMode(45, OUTPUT);
  digitalWrite(45, HIGH);

  // Initialize display
  tft.init();
  tft.setRotation(1);

  tft.fillScreen(BG);

  drawHeader();
  updateDashboard();

  // Initialize WiFi
  WiFi.mode(WIFI_STA);

  Serial.println("ESP32-S3 DASHBOARD");

  Serial.print("MAC: ");
  Serial.println(WiFi.macAddress());

  // ESP-NOW initialization
  if (esp_now_init() != ESP_OK) {

    Serial.println("ESP-NOW INIT FAILED!");

    return;
  }

  esp_now_register_recv_cb(onDataRecv);

  Serial.println("ESP-NOW READY!");
  Serial.println("Waiting for data...");

}

// =====================================
// LOOP
// =====================================

void loop() {

  if (newDataAvailable) {

    noInterrupts();

    SensorData dataCopy = receivedData;
    newDataAvailable = false;

    interrupts();

    temperature = dataCopy.temperature;
    humidity = dataCopy.humidity;

    lastReceived = millis();

    sensorOnline = true;

    dashboardNeedsUpdate = true;

    Serial.println("Sensor Data Received!");

    Serial.print("Temperature: ");
    Serial.println(temperature);

    Serial.print("Humidity: ");
    Serial.println(humidity);

  }

  // Connection timeout
  if (
    sensorOnline &&
    millis() - lastReceived > 6000
  ) {

    sensorOnline = false;

    dashboardNeedsUpdate = true;

    Serial.println("Sensor Disconnected!");

  }

  // Update only when necessary
  if (dashboardNeedsUpdate) {

    updateDashboard();

    dashboardNeedsUpdate = false;

  }

  delay(20);
}
