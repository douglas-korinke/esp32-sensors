#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "secrets.h"
#include "mqtt_client.h"
#include "ultrasonic.h"

// Rain barrel sensor
UltrasonicSensor ultrasonic(TRIGGER_PIN, ECHO_PIN);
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
    
    // Initialize sensors
    ultrasonic.begin();
    
    // Initialize MQTT
    mqtt.begin();
}

void loop() {
    // Read sensor
    float distanceCm = ultrasonic.readDistanceCm();
    float waterLevel = 100.0 - (distanceCm / 50.0 * 100.0); // Assuming 50cm max height
    
    // Publish to MQTT
    char payload[50];
    snprintf(payload, sizeof(payload), "%.2f", waterLevel);
    mqtt.publish(TOPIC_RAIN_BARREL, payload);
    
    Serial.printf("Distance: %.2f cm, Water Level: %.2f%%\n", distanceCm, waterLevel);
    
    // MQTT loop
    mqtt.loop();
    
    delay(30000); // Publish every 30 seconds
}