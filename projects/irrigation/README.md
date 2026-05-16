# Irrigation Controller

## Overview
This project monitors soil moisture and controls irrigation valves based on MQTT commands.

## Hardware Requirements
- ESP32 development board
- Capacitive soil moisture sensor
- 5V relay module
- 12V irrigation valve
- Power supply (USB or 12V battery)

## Wiring
- Soil Moisture Sensor: GPIO 34 (ADC1_CH6)
- Relay Control: GPIO 23
- Valve: Connect to relay normally-open contacts

## Configuration
Edit the following files:
- `lib/config/config.h` - General configuration
- `lib/config/secrets.h` - WiFi and MQTT credentials (NOT committed to git)

## MQTT Topics
- **Publish**: `sensors/irrigation/moisture` - JSON payload with moisture data
- **Subscribe**: `sensors/irrigation/command` - Commands: "ON" (open valve), "OFF" (close valve)

## Building and Uploading
```bash
# Build the project
pio run -e irrigation

# Upload to device
pio run -e irrigation -t upload

# Monitor serial output
pio device monitor -e irrigation
```

## Calibration
Soil moisture sensors may need calibration. Adjust the mapping in `main.cpp`:

```cpp
int moisturePercent = map(moistureValue, 0, 4095, 100, 0);
```

Test your sensor in dry and wet conditions to determine the correct range.

## Automation
You can automate irrigation by subscribing to the MQTT topic and sending commands based on moisture levels or schedules.

## Safety Features
- The system starts with the valve closed
- Manual override via MQTT commands
- Regular status updates