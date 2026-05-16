#ifndef ULTRASONIC_H
#define ULTRASONIC_H

class UltrasonicSensor {
public:
    UltrasonicSensor(int triggerPin, int echoPin);
    
    void begin();
    float readDistanceCm();
    float readDistanceIn();
    
private:
    int _triggerPin;
    int _echoPin;
};

#endif // ULTRASONIC_H