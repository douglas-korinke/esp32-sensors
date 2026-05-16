#include <Arduino.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include "config.h"
#include "secrets.h"
#include "mqtt_client.h"

// Power sense pin
const int powerSensePin = POWER_SENSE_PIN;

// LED indicator
const int ledPin = 2;

MQTTClient mqtt(MQTT_SERVER, MQTT_PORT, "power_monitor");

bool powerOutageDetected = false;
unsigned long outageStartTime = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("Power Monitor - Starting...");
    
    // Initialize pins
    pinMode(ledPin, OUTPUT);
    digitalWrite(ledPin, LOW);
    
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
}

void loop() {
    // Read power sense (assuming active low - 0 = power, 1 = no power)
    int powerStatus = digitalRead(powerSensePin);
    bool hasPower = (powerStatus == LOW);
    
    // Detect power outage
    if (!hasPower && !powerOutageDetected) {
        powerOutageDetected = true;
        outageStartTime = millis();
        digitalWrite(ledPin, HIGH); // Turn on LED indicator
        
        StaticJsonDocument<200> doc;
        doc["status"] = "outage_started";
        doc["timestamp"] = millis() / 1000;
        
        char payload[200];
        serializeJson(doc, payload);
        mqtt.publish(TOPIC_POWER, payload);
        
        Serial.println("Power outage detected!");
    }
    
    // Detect power restoration
    if (hasPower && powerOutageDetected) {
        powerOutageDetected = false;
        unsigned long outageDuration = (millis() - outageStartTime) / 1000;
        digitalWrite(ledPin, LOW); // Turn off LED indicator
        
        StaticJsonDocument<200> doc;
        doc["status"] = "power_restored";
        doc["duration_seconds"] = outageDuration;
        doc["timestamp"] = millis() / 1000;
        
        char payload[200];
        serializeJson(doc, payload);
        mqtt.publish(TOPIC_POWER, payload);
        
        Serial.printf("Power restored after %lu seconds\n", outageDuration);
    }
    
    // Regular status update (every 5 minutes)
    static unsigned long lastUpdate = 0;
    if (millis() - lastUpdate > 300000) {
        lastUpdate = millis();
        
        StaticJsonDocument<200> doc;
        doc["status"] = hasPower ? "normal" : "outage";
        doc["timestamp"] = millis() / 1000;
        
        if (!hasPower) {
            doc["outage_duration"] = (millis() - outageStartTime) / 1000;
        }
        
        char payload[200];
        serializeJson(doc, payload);
        mqtt.publish(TOPIC_POWER, payload);
        
        Serial.println("Status update sent");
    }
    
    // MQTT loop
    mqtt.loop();
    
    delay(1000);
}