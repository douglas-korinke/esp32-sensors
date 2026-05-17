# ESP32 Rain Barrel Sensor

A simplified PlatformIO project for monitoring rain barrel water levels using an ultrasonic sensor.

## 📁 Project Structure

```
esp32-sensors/
├── src/                  # Main source code
│   └── main.cpp          # Arduino sketch
├── lib/                  # Libraries
│   ├── config/           # Configuration files
│   │   ├── config.h      # General configuration
│   │   └── secrets.h      # Sensitive credentials (gitignored)
│   ├── mqtt_client/      # Custom MQTT wrapper
│   │   ├── mqtt_client.h
│   │   └── mqtt_client.cpp
│   └── sensor_utils/     # Sensor helpers
│       ├── ultrasonic.h
│       └── ultrasonic.cpp
├── platformio.ini        # PlatformIO configuration
└── README.md             # This file
```

## 🚀 Getting Started

### Prerequisites
- [PlatformIO](https://platformio.org/) installed
- ESP32 development board
- HC-SR04 Ultrasonic Sensor
- WiFi connection

### Installation

1. **Clone the repository:**
   ```bash
   git clone https://github.com/douglas-korinke/esp32-sensors.git
   cd esp32-sensors
   ```

2. **Install dependencies:**
   ```bash
   pio pkg install
   ```

3. **Configure your secrets:**
   ```bash
   cp lib/config/secrets.h.example lib/config/secrets.h
   # Edit secrets.h with your WiFi and MQTT credentials
   ```

## 🔧 Configuration

Edit `lib/config/config.h` to set:
- WiFi SSID and password
- MQTT server and port
- Sensor pin assignments
- MQTT topics

## 🏗️ Building and Uploading

### Build the project
```bash
pio run
```

### Upload to ESP32
```bash
pio run --target upload
```

### Monitor serial output
```bash
pio device monitor
```

### Upload via OTA (after first USB upload)
```bash
pio run --target upload --upload-port 192.168.1.101
```

## 📡 MQTT Topics

- **Publish**: `sensors/rain_barrel/level` - Water level percentage (0-100%)

## 🔌 Hardware Wiring

- **Ultrasonic Sensor**: Trigger → GPIO 5, Echo → GPIO 18
- **Power**: USB or 5V/3.3V

## 📝 Calibration

The water level calculation assumes a 50cm maximum height. Adjust in `src/main.cpp`:

```cpp
float waterLevel = 100.0 - (min(distanceCm, 50) / 50.0 * 100.0);
```

## 🔄 Expanding to Monorepo

This is currently a single project, but you can expand it back to a monorepo by:

1. Creating separate directories for each sensor project
2. Using PlatformIO workspaces
3. Creating individual platformio.ini files for each project
4. Using a root platformio.ini to tie them together

## 📈 Troubleshooting

- **Build errors**: Run `pio run --target clean` then rebuild
- **Library issues**: Run `pio pkg update`
- **Upload failures**: Check USB connection and board selection
- **WiFi issues**: Verify credentials in secrets.h
- **MQTT issues**: Check broker availability and topics

## 📝 License

MIT License

---

**Happy sensing!** 🚀