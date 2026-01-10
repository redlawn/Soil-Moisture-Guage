#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Pins
const int MOISTURE_ANALOG_PIN = A0; // Analog output (AO) of the sensor board
const int MOISTURE_DIGITAL_PIN = 2; // Digital output (DO) of the LM393 comparator board

// Calibration values for analog percentage mapping
const int DRY_VALUE = 1024; // replace with measured dry reading
const int WET_VALUE = 0;    // replace with measured wet reading

// Sample Interval
const unsigned long SAMPLE_INTERVAL_MS = 10000;

// Sample Identifier
unsigned long sample_id = 0;

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // LM393/Comparator boards use an open-collector output — enable pull-up.
  pinMode(MOISTURE_DIGITAL_PIN, INPUT_PULLUP);

  Serial.println("Soil Moisture Reader (analog + digital + SSD1306)");
  Serial.println("Wiring: VCC->3.3V, GND->GND, SDA->SDA, SCL->SCL, AO->A0, DO->digital pin");

  // Init OLED (common address 0x3C)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  int raw = analogRead(MOISTURE_ANALOG_PIN);
  int d = digitalRead(MOISTURE_DIGITAL_PIN);

  // Map analog reading to percentage using calibration values
  float percent;
  if (WET_VALUE == DRY_VALUE) {
    percent = 0.0f;
  } else if (WET_VALUE > DRY_VALUE) {
    percent = (raw - DRY_VALUE) * 100.0f / (WET_VALUE - DRY_VALUE);
  } else {
    percent = (DRY_VALUE - raw) * 100.0f / (DRY_VALUE - WET_VALUE);
  }
  if (percent < 0.0f) percent = 0.0f;
  if (percent > 100.0f) percent = 100.0f;

  float voltage = raw * 3.3f / 1023.0f;

  // Serial output
  Serial.print("Sample "); Serial.print(sample_id); Serial.print(": ");
  Serial.print("Raw: "); Serial.print(raw);
  Serial.print("  Moisture: "); Serial.print(percent, 1);
  Serial.print("%  Digital: "); Serial.print(d == LOW ? "LOW (active)" : "HIGH (inactive)");
  Serial.println();

  // OLED: two-line display
  char line1[32];
  char line2[32];
  snprintf(line1, sizeof(line1), "Moist: %3.0f%%  Raw:%4d", percent, raw);
  snprintf(line2, sizeof(line2), "V: %.2f  D:%s", voltage, (d == LOW) ? "ACT" : "INA");

  display.clearDisplay();
  display.setCursor(0, 0);
  display.print(line1);
  display.setCursor(0, 16);
  display.print(line2);
  display.display();

  delay(SAMPLE_INTERVAL_MS);
  sample_id++;
}