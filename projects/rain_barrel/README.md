# Rain Barrel Water Level Monitor

## Overview
This project monitors the water level in a rain barrel using an ultrasonic sensor and publishes the data via MQTT.

## Hardware Requirements
- ESP32 development board
- HC-SR04 Ultrasonic Sensor
- Power supply (USB or battery)

## Wiring
- Ultrasonic Trigger: GPIO 5
- Ultrasonic Echo: GPIO 18

## Configuration
Edit the following files:
- `lib/config/config.h` - General configuration
- `lib/config/secrets.h` - WiFi and MQTT credentials (NOT committed to git)

## MQTT Topics
- **Publish**: `sensors/rain_barrel/level` - Water level percentage (0-100%)

## Building and Uploading
```bash
# Build the project
pio run -e rain_barrel

# Upload to device
pio run -e rain_barrel -t upload

# Monitor serial output
pio device monitor -e rain_barrel
```

## Calibration
The water level calculation assumes a 50cm maximum height. Adjust the formula in `main.cpp` if your barrel has different dimensions:

```cpp
float waterLevel = 100.0 - (distanceCm / MAX_HEIGHT_CM * 100.0);
```

## Troubleshooting
- Ensure the ultrasonic sensor is properly aligned and not obstructed
- Check WiFi and MQTT connectivity
- Verify MQTT broker is running and accessible