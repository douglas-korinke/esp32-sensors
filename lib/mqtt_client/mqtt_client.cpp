#include "mqtt_client.h"

MQTTClient::MQTTClient(const char* server, int port, const char* clientId)
    : _server(server), _port(port), _clientId(clientId), _mqttClient(_wifiClient) {
    
}

void MQTTClient::begin() {
    _mqttClient.setServer(_server, _port);
    _mqttClient.setClient(_wifiClient);
}

void MQTTClient::loop() {
    if (!_mqttClient.connected()) {
        reconnect();
    }
    _mqttClient.loop();
}

void MQTTClient::reconnect() {
    while (!_mqttClient.connected()) {
        Serial.print("Attempting MQTT connection...");
        if (_mqttClient.connect(_clientId)) {
            Serial.println("connected");
        } else {
            Serial.print("failed, rc=");
            Serial.print(_mqttClient.state());
            Serial.println(" try again in 5 seconds");
            delay(5000);
        }
    }
}

bool MQTTClient::publish(const char* topic, const char* payload) {
    return _mqttClient.publish(topic, payload);
}

void MQTTClient::subscribe(const char* topic) {
    _mqttClient.subscribe(topic);
}

void MQTTClient::setCallback(std::function<void(char*, uint8_t*, unsigned int)> callback) {
    _mqttClient.setCallback(callback);
}