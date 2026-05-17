#include <Arduino.h>
#include <WiFi.h>
#include <NewPing.h>
#include "config.h"
#include "secrets.h"
#include "mqtt_client.h"

#define MAX_DISTANCE 200 // Maximum distance in cm
NewPing ultrasonic(TRIGGER_PIN, ECHO_PIN, MAX_DISTANCE);
MQTTClient mqtt(MQTT_SERVER, MQTT_PORT, "rain_barrel_sensor");

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("Rain Barrel Monitor - Starting...");
    
    // Initialize WiFi
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: " + WiFi.localIP().toString());
    
    // Initialize MQTT
    mqtt.begin();
    
    Serial.println("Setup complete!");
}

void loop() {
    // Read sensor using NewPing
    unsigned int distanceCm = ultrasonic.ping_cm();
    
    // Handle invalid readings (0 means out of range)
    if (distanceCm == 0) {
        distanceCm = MAX_DISTANCE; // Treat out of range as full distance
    }
    
    // Calculate water level percentage (invert distance)
    // Assuming 50cm max height for the barrel
    float waterLevel = 100.0 - (min(distanceCm, 50) / 50.0 * 100.0);
    waterLevel = max(0.0, min(100.0, waterLevel)); // Clamp to 0-100%
    
    // Publish to MQTT
    char payload[50];
    snprintf(payload, sizeof(payload), "%.2f", waterLevel);
    mqtt.publish(TOPIC_RAIN_BARREL, payload);
    
    Serial.printf("Distance: %u cm, Water Level: %.2f%%\n", distanceCm, waterLevel);
    
    // MQTT loop
    mqtt.loop();
    
    delay(30000); // Publish every 30 seconds
}