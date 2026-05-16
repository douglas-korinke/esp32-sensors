#ifndef CONFIG_H
#define CONFIG_H

// WiFi Configuration
#define WIFI_SSID "your_ssid"
#define WIFI_PASSWORD "your_password"

// MQTT Configuration
#define MQTT_SERVER "your_mqtt_server"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "esp32_sensor"

// Sensor Pins
#define TRIGGER_PIN 5
#define ECHO_PIN 18
#define SOIL_MOISTURE_PIN 34
#define POWER_SENSE_PIN 35

// Topics
#define TOPIC_RAIN_BARREL "sensors/rain_barrel/level"
#define TOPIC_IRRIGATION "sensors/irrigation/moisture"
#define TOPIC_POWER "sensors/power/status"

#endif // CONFIG_H