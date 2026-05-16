# Power Outage Monitor

## Overview
This project monitors mains power availability and reports outages via MQTT. It can run on battery backup to continue reporting during power failures.

## Hardware Requirements
- ESP32 development board
- AC power sense circuit (optocoupler recommended for isolation)
- LED indicator
- Battery backup (optional but recommended)

## Wiring
- Power Sense: GPIO 35 (active low - connects to 0V when power is present)
- LED Indicator: GPIO 2 (built-in LED)

## Configuration
Edit the following files:
- `lib/config/config.h` - General configuration
- `lib/config/secrets.h` - WiFi and MQTT credentials (NOT committed to git)

## MQTT Topics
- **Publish**: `sensors/power/status` - JSON payload with power status and outage information

## Building and Uploading
```bash
# Build the project
pio run -e power_monitor

# Upload to device
pio run -e power_monitor -t upload

# Monitor serial output
pio device monitor -e power_monitor
```

## Power Sense Circuit
For safety, use an optocoupler circuit to isolate the ESP32 from mains voltage:

```
Mains AC -> Step-down transformer -> Rectifier -> Optocoupler -> ESP32 GPIO
```

The circuit should output LOW when power is present and HIGH when power is lost.

## Battery Backup
For continuous monitoring during outages:
- Use a USB power bank or 18650 battery with charging circuit
- Connect to ESP32 USB port
- Ensure deep sleep is disabled

## JSON Payload Examples

**Power Outage Started:**
```json
{
  "status": "outage_started",
  "timestamp": 1234567890
}
```

**Power Restored:**
```json
{
  "status": "power_restored",
  "duration_seconds": 180,
  "timestamp": 1234567950
}
```

**Regular Status:**
```json
{
  "status": "normal",
  "timestamp": 1234568000
}
```

## Troubleshooting
- Ensure proper isolation between mains and ESP32
- Test power sense circuit with multimeter before connecting to ESP32
- Verify WiFi and MQTT connectivity
- Check battery level if using battery backup