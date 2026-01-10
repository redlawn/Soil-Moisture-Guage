# Soil Moisture Gauge

> PlatformIO firmware for a simple soil moisture gauge.

## Overview

This repository contains PlatformIO firmware for measuring soil moisture using a moisture sensor and a microcontroller. The project includes example code in `src/main.cpp` and configuration in `platformio.ini`.

## Features

- Reads analog moisture sensor values
- Converts raw ADC readings to a simple moisture percentage
- Prints readings to the serial console for logging or calibration

## Hardware

Suggested components:

- Microcontroller (ESP32 / ESP8266 / Arduino Uno / compatible)
- Soil moisture sensor (capacitive or resistive)
- Jumper wires and breadboard

Wiring (typical):

- Sensor VCC → 3.3V or 5V (match sensor requirements)
- Sensor GND → GND
- Sensor OUT → Analog input (e.g., `A0` or appropriate ADC pin on your board)

Ensure the microcontroller's ADC reference and voltage range match the sensor.

## Software — Build & Flash

Prerequisites:

- PlatformIO (VS Code extension or `platformio` CLI)

Build and upload from the project root:

```bash
# build
pio run

# upload (uses the upload protocol configured in platformio.ini)
pio run -t upload

# open serial monitor (default 115200)
pio device monitor -b 115200
```

See `platformio.ini` for board and build configuration.

## Usage

1. Connect the sensor and power the board.
2. Upload the firmware.
3. Open the serial monitor to view raw ADC values and moisture percentage.

## Calibration

To get reliable moisture percentages:

1. Note the ADC reading for a completely dry sensor (air) — this is your `dry` value.
2. Note the ADC reading for a fully wet sensor (distilled water or saturated soil) — this is your `wet` value.
3. Map readings between `dry` and `wet` to 0–100% (clamp outside range).

## Project Structure

- `platformio.ini` — build configuration
- `src/main.cpp` — main firmware source
- `include/` — project headers
- `lib/` — external or custom libraries

## Troubleshooting

- If readings are noisy, try a smoothing filter or a capacitive sensor.
- Verify wiring and common ground.
- Use the correct ADC reference voltage for your board.

## Contributing

Contributions are welcome. Open issues or pull requests for improvements, bug fixes, or feature requests.

## License

No license is included by default. Add a `LICENSE` file or contact the project owner for licensing terms.
