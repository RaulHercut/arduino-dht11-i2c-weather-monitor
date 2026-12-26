#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

namespace {
constexpr uint8_t LCD_ADDR = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;
constexpr uint8_t SENSOR_PIN = 2;
constexpr unsigned long READ_INTERVAL_MS = 2500;
constexpr uint8_t MAX_FAILED_READS = 3;

struct WeatherState {
  float lastTemp = 0.0f;
  float lastHum = 0.0f;
  bool hasValidData = false;
  uint8_t consecutiveErrors = 0;
  unsigned long lastReadAt = 0;
};

LiquidCrystal_I2C display(LCD_ADDR, LCD_COLS, LCD_ROWS);
DHT sensor(SENSOR_PIN, DHT11);
WeatherState state;

void drawLine(uint8_t row, const char* text) {
  char padded[LCD_COLS + 1];
  uint8_t i = 0;
  while (i < LCD_COLS && text[i] != '\0') {
    padded[i] = text[i];
    ++i;
  }
  while (i < LCD_COLS) {
    padded[i++] = ' ';
  }
  padded[LCD_COLS] = '\0';

  display.setCursor(0, row);
  display.print(padded);
}

void showSplash() {
  display.init();
  display.backlight();
  drawLine(0, "Weather Station");
  drawLine(1, "Starting...");
  delay(2000);
  display.clear();
}

void showWeather(float tempC, float humPct) {
  char tBuf[8];
  char hBuf[8];
  char row0[LCD_COLS + 1];
  char row1[LCD_COLS + 1];

  dtostrf(tempC, 4, 1, tBuf);
  dtostrf(humPct, 4, 1, hBuf);

  snprintf(row0, sizeof(row0), "Temp: %s%cC", tBuf, static_cast<char>(223));
  snprintf(row1, sizeof(row1), "Hum : %s %%", hBuf);

  drawLine(0, row0);
  drawLine(1, row1);
}

void showFault() {
  drawLine(0, "Read error!");
  drawLine(1, "Check DHT11");
}

void updateSensor() {
  float hum = sensor.readHumidity();
  float temp = sensor.readTemperature();

  if (isnan(hum) || isnan(temp)) {
    if (state.consecutiveErrors < 255) {
      ++state.consecutiveErrors;
    }
    if (!state.hasValidData || state.consecutiveErrors >= MAX_FAILED_READS) {
      showFault();
    }
    return;
  }

  state.consecutiveErrors = 0;
  state.hasValidData = true;
  state.lastTemp = temp;
  state.lastHum = hum;
  showWeather(state.lastTemp, state.lastHum);
}
}  

void setup() {
  sensor.begin();
  showSplash();
  state.lastReadAt = millis() - READ_INTERVAL_MS;
}

void loop() {
  if (millis() - state.lastReadAt >= READ_INTERVAL_MS) {
    state.lastReadAt = millis();
    updateSensor();
  }
}