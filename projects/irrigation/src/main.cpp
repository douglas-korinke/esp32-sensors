#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include "config.h"
#include "secrets.h"
#include "mqtt_client.h"

// Soil moisture sensor pin
const int soilMoisturePin = SOIL_MOISTURE_PIN;

// Relay control pin
const int relayPin = 23;

MQTTClient mqtt(MQTT_SERVER, MQTT_PORT, "irrigation_controller");

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("Irrigation Controller - Starting...");
    
    // Initialize pins
    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, HIGH); // Start with valve closed
    
    // Initialize WiFi
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("WiFi connected");
    
    // Initialize MQTT
    mqtt.begin();
    mqtt.subscribe("sensors/irrigation/command");
    
    // Set MQTT callback
    mqtt.setCallback([](char* topic, uint8_t* payload, unsigned int length) {
        String message;
        for (unsigned int i = 0; i < length; i++) {
            message += (char)payload[i];
        }
        
        if (String(topic) == "sensors/irrigation/command") {
            if (message == "ON") {
                digitalWrite(relayPin, LOW); // Turn on valve
                Serial.println("Valve opened");
            } else if (message == "OFF") {
                digitalWrite(relayPin, HIGH); // Turn off valve
                Serial.println("Valve closed");
            }
        }
    });
}

void loop() {
    // Read soil moisture
    int moistureValue = analogRead(soilMoisturePin);
    int moisturePercent = map(moistureValue, 0, 4095, 100, 0); // Invert for moisture
    
    // Create JSON payload
    StaticJsonDocument<200> doc;
    doc["moisture"] = moisturePercent;
    doc["raw"] = moistureValue;
    
    char payload[200];
    serializeJson(doc, payload);
    
    // Publish to MQTT
    mqtt.publish(TOPIC_IRRIGATION, payload);
    
    Serial.printf("Soil Moisture: %d%% (Raw: %d)\n", moisturePercent, moistureValue);
    
    // MQTT loop
    mqtt.loop();
    
    delay(60000); // Publish every minute
}