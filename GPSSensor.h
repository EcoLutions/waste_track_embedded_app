#ifndef GPS_SENSOR_H
#define GPS_SENSOR_H

#include "Sensor.h"
#include <TinyGPS++.h>

class GPSSensor : public Sensor {
private:
  int TXPin; //RX of the GPS
  int RXPin; //TX of the GPS
  TinyGPSPlus gps;   
  float latitude;
  float longitude;
public:
    static const int LOCATION_CHANGED_EVENT_ID = 0;
    static const Event LOCATION_CHANGED_EVENT;
    const double MIN_DISTANCE_METERS = 50.0;
    GPSSensor(int TXPin, int RXPin, EventHandler* eventHandler = nullptr);
    float getLatitude();
    float getLongitude();
    float getSpeed();
    void update();
};

#endif