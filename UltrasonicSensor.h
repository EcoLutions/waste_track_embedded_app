#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include "Sensor.h"
#include <Arduino.h>

class UltrasonicSensor : public Sensor {
private:
  int trigPin;
  int echoPin;
  float volume;
  unsigned long lastRead = 0;
  const unsigned long interval = 100;
public:
    static const int DISTANCE_CHANGED_EVENT_ID = 0;
    static const Event DISTANCE_CHANGED_EVENT;
    UltrasonicSensor(int trigPin, int echoPin, EventHandler* eventHandler = nullptr);
    float getVolume();
    void update();
};

#endif