#include <Arduino.h>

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

void setup() {
  Serial.begin(115200);
  while (!Serial);

  // LM393/Comparator boards use an open-collector output — enable pull-up.
  // If your board has a jumper to enable onboard pull-up, you can use
  // INPUT instead of INPUT_PULLUP. Using INPUT_PULLUP is safe for testing.
  pinMode(MOISTURE_DIGITAL_PIN, INPUT_PULLUP);

  Serial.println("Soil Moisture Reader (analog + digital)");
  Serial.println("Wiring: VCC->3.3/5V, GND->GND, AO->A0, DO->digital pin");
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

  Serial.print("Sample ");Serial.print(sample_id);Serial.print(": ");
  Serial.print("Raw: ");
  Serial.print(raw);
  Serial.print("  Moisture: ");
  Serial.print(percent, 1);
  Serial.print("%  Digital: ");
  Serial.print(d == LOW ? "LOW (active)" : "HIGH (inactive)");
  Serial.println();

  delay(SAMPLE_INTERVAL_MS);
  sample_id++;
}