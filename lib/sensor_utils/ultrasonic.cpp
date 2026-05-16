#include "ultrasonic.h"
#include <Arduino.h>

UltrasonicSensor::UltrasonicSensor(int triggerPin, int echoPin)
    : _triggerPin(triggerPin), _echoPin(echoPin) {
    
}

void UltrasonicSensor::begin() {
    pinMode(_triggerPin, OUTPUT);
    pinMode(_echoPin, INPUT);
}

float UltrasonicSensor::readDistanceCm() {
    digitalWrite(_triggerPin, LOW);
    delayMicroseconds(2);
    digitalWrite(_triggerPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(_triggerPin, LOW);
    
    long duration = pulseIn(_echoPin, HIGH);
    return duration * 0.034 / 2;
}

float UltrasonicSensor::readDistanceIn() {
    return readDistanceCm() * 0.393701;
}