#include <Arduino.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "HX711.h"

// OLED (SPI)
#define OLED_MOSI   23
#define OLED_CLK    18
#define OLED_CS     5
#define OLED_DC     4
#define OLED_RESET  15

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT,
                         &SPI, OLED_DC, OLED_RESET, OLED_CS);

// HX711 + load cell
#define HX711_DT_PIN   32
#define HX711_SCK_PIN  33

HX711 scale;
float calibration_factor = 4.23f;

// NTC thermistor divider
#define NTC_PIN   34
const float R_FIXED         = 10000.0f;
const float THERMISTOR_BETA = 3435.0f;
const float THERMISTOR_R0   = 10000.0f;
const float T0_K            = 298.15f;
const float TEMP_OFFSET_C   = 60.0f;   

// Bi‑color LED (common cathode)
#define LED_RED_PIN    26
#define LED_GREEN_PIN  27

float tempThresholdC = 120.0f;   // °C

float readTemperatureC()
{
  int adc = analogRead(NTC_PIN);
  if (adc <= 0)   adc = 1;
  if (adc >= 4095) adc = 4094;

  float v = 3.3f * adc / 4095.0f;
  float r_ntc = R_FIXED * (3.3f / v - 1.0f);

  float invT = (1.0f / T0_K) +
               (1.0f / THERMISTOR_BETA) * log(r_ntc / THERMISTOR_R0);
  float tempK = 1.0f / invT;
  float tempC = tempK - 273.15f;

  tempC += TEMP_OFFSET_C;
  return tempC;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  SPI.begin(OLED_CLK, -1, OLED_MOSI, OLED_CS);

  if (!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println("OLED init failed");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Init...");
  display.display();

  scale.begin(HX711_DT_PIN, HX711_SCK_PIN);
  scale.set_scale(calibration_factor);
  scale.tare(10);

  analogReadResolution(12);

  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(LED_GREEN_PIN, OUTPUT);

  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Weight");
  display.display();
  delay(1000);
}

void loop() {
  float weight = 0.0f;
  if (scale.is_ready()) {
    weight = scale.get_units(10);
  } else {
    Serial.println("HX711 not ready");
  }

  float tempC = readTemperatureC();

  if (tempC >= tempThresholdC) {
    digitalWrite(LED_RED_PIN, HIGH);
    digitalWrite(LED_GREEN_PIN, LOW);
  } else {
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, HIGH);
  }

  Serial.print("Weight: ");
  Serial.print(weight, 1);
  Serial.print(" g  |  Motor Temp: ");
  Serial.print(tempC, 1);
  Serial.println(" C");

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Weight");

  display.setTextSize(2);
  display.setCursor(0, 16);
  display.print(weight, 1);
  display.println(" g");

  display.display();

  delay(200);
}
