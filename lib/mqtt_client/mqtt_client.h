#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <PubSubClient.h>
#include <WiFiClient.h>
#include <functional>

class MQTTClient {
public:
    MQTTClient(const char* server, int port, const char* clientId);
    
    void begin();
    void loop();
    bool publish(const char* topic, const char* payload);
    void subscribe(const char* topic);
    
    void setCallback(std::function<void(char*, uint8_t*, unsigned int)> callback);
    
private:
    const char* _server;
    int _port;
    const char* _clientId;
    WiFiClient _wifiClient;
    PubSubClient _mqttClient;
    std::function<void(char*, uint8_t*, unsigned int)> _callback;
    
    void reconnect();
};

#endif // MQTT_CLIENT_H