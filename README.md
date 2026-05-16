# ESP32 Sensors Monorepo

A PlatformIO-based monorepo for managing multiple ESP32 sensor projects with shared libraries and configuration.

## 📁 Structure

```
esp32-sensors/
├── .gitignore                  # Ignore build files, IDE configs, secrets
├── README.md                   # This file
│
├── lib/                        # Shared libraries (reusable across projects)
│   ├── mqtt_client/            # Custom MQTT wrapper (PubSubClient + WiFi)
│   ├── sensor_utils/           # Common sensor helpers (ultrasonic, etc.)
│   └── config/                 # Shared configuration
│
├── platforms/                  # PlatformIO configuration
│   └── platformio.ini          # Global PlatformIO settings
│
├── projects/                   # Individual sensor projects
│   ├── rain_barrel/            # Rain barrel water level monitor
│   ├── irrigation/             # Soil moisture/irrigation controller
│   ├── power_monitor/          # Power outage detector
│   └── ...                     # Add more projects as needed
│
└── scripts/                    # Helper scripts
    ├── deploy.py              # Script to flash all ESP32s via OTA
    └── test_sensors.py         # Python script to validate sensor data
```

## 🚀 Getting Started

### Prerequisites
- [PlatformIO](https://platformio.org/) installed
- Python 3.7+
- ESP32 development boards

### Setup

1. **Clone the repository:**
   ```bash
   git clone https://github.com/yourusername/esp32-sensors.git
   cd esp32-sensors
   ```

2. **Install dependencies:**
   ```bash
   pio pkg install
   ```

3. **Configure your secrets:**
   ```bash
   cp lib/config/secrets.h.example lib/config/secrets.h
   # Edit the file with your WiFi and MQTT credentials
   ```

## 🔧 Configuration

### Shared Configuration
Edit `lib/config/config.h` for common settings:
- WiFi SSID and password placeholders
- MQTT server and port
- Sensor pin assignments
- MQTT topics

### Project-Specific Configuration
Each project has its own `platformio.ini` that extends the global configuration:
- `projects/rain_barrel/platformio.ini`
- `projects/irrigation/platformio.ini`
- `projects/power_monitor/platformio.ini`

## 📦 Shared Libraries

### MQTT Client
- Location: `lib/mqtt_client/`
- Features: Automatic reconnection, callback support, simplified API
- Usage: See example projects

### Sensor Utilities
- Location: `lib/sensor_utils/`
- Includes: Ultrasonic sensor helper, soil moisture utilities
- Add more sensors as needed

### Configuration
- Location: `lib/config/`
- `config.h`: Shared configuration (commit this)
- `secrets.h`: Sensitive credentials (add to .gitignore)

## 🏗️ Building Projects

### Build All Projects
```bash
pio run
```

### Build Specific Project
```bash
pio run -e rain_barrel
pio run -e irrigation
pio run -e power_monitor
```

### Upload to Device
```bash
pio run -e rain_barrel -t upload
```

### Monitor Serial Output
```bash
pio device monitor -e rain_barrel
```

## 📡 MQTT Topics

| Project | Topic | Direction | Payload Format |
|---------|-------|-----------|----------------|
| Rain Barrel | `sensors/rain_barrel/level` | Publish | Float (percentage) |
| Irrigation | `sensors/irrigation/moisture` | Publish | JSON `{moisture: int, raw: int}` |
| Irrigation | `sensors/irrigation/command` | Subscribe | String `"ON"` or `"OFF"` |
| Power Monitor | `sensors/power/status` | Publish | JSON `{status: string, ...}` |

## 🔄 OTA Updates

The monorepo supports Over-The-Air updates:

1. **Set device IP** in each project's `platformio.ini`:
   ```ini
   upload_port = 192.168.1.101
   ```

2. **Upload via OTA:**
   ```bash
   pio run -e rain_barrel -t upload
   ```

## 📈 Testing and Validation

### Validate Sensor Data
```bash
python scripts/test_sensors.py --broker your_mqtt_broker --duration 60
```

### Deployment Script
```bash
# List available projects
python scripts/deploy.py --list

# Build all projects
python scripts/deploy.py --build

# Upload all projects
python scripts/deploy.py --upload

# Monitor specific project
python scripts/deploy.py --monitor rain_barrel
```

## 🆕 Adding New Projects

1. **Create project directory:**
   ```bash
   mkdir -p projects/my_new_sensor/src
   ```

2. **Create main.cpp:**
   ```cpp
   #include <Arduino.h>
   #include "config.h"
   #include "mqtt_client.h"
   
   MQTTClient mqtt(MQTT_SERVER, MQTT_PORT, "my_sensor");
   
   void setup() {
       Serial.begin(115200);
       // Your setup code
   }
   
   void loop() {
       // Your main loop
       mqtt.loop();
   }
   ```

3. **Create platformio.ini:**
   ```ini
   [env:my_new_sensor]
extends = ../platforms/platformio.ini
   
   board = esp32dev
   upload_port = 192.168.1.104
   ```

4. **Add to global platformio.ini:**
   Add your environment to the `default_envs` list if you want it built by default.

## 🔌 Hardware Wiring

### Rain Barrel Monitor
- **Ultrasonic Sensor:** Trigger → GPIO 5, Echo → GPIO 18
- **Power:** USB or 5V/3.3V

### Irrigation Controller
- **Soil Moisture:** Analog → GPIO 34
- **Relay Control:** Digital → GPIO 23
- **Power:** USB or 12V with relay

### Power Monitor
- **Power Sense:** Digital → GPIO 35 (active low)
- **LED Indicator:** GPIO 2 (built-in)
- **Power:** USB with battery backup recommended

## 📝 License

MIT License - see LICENSE file for details.

## 🤝 Contributing

1. Fork the repository
2. Create your feature branch (`git checkout -b feature/amazing-feature`)
3. Commit your changes (`git commit -m 'Add some amazing feature'`)
4. Push to the branch (`git push origin feature/amazing-feature`)
5. Open a Pull Request

## 📞 Support

For issues and questions, please use the GitHub issue tracker.

---

**Happy sensing!** 🚀
