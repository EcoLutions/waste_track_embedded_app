#include "GPSSensor.h"

const Event GPSSensor::LOCATION_CHANGED_EVENT = Event(LOCATION_CHANGED_EVENT_ID);

GPSSensor::GPSSensor(int TXPin, int RXPin, EventHandler* eventHandler)
    : Sensor(RXPin, eventHandler), TXPin(TXPin), RXPin(RXPin) {
    Serial2.begin(9600, SERIAL_8N1, RXPin, TXPin);
}

float GPSSensor::getLatitude() {
  return latitude;
}

float GPSSensor::getLongitude() {
  return longitude;
}


void GPSSensor::update() {
  while (Serial2.available() > 0) {
    gps.encode(Serial2.read());
  }

  if (gps.location.isUpdated() && gps.location.isValid()) {
      
      double currentLat = gps.location.lat();
      double currentLng = gps.location.lng();
      
      double distanceChange = gps.distanceBetween(
          latitude, longitude, 
          currentLat, currentLng
      );

      if (distanceChange > MIN_DISTANCE_METERS) {

          latitude = currentLat;
          longitude = currentLng;

          // Disparamos el evento
          if (handler) {
             handler->on(LOCATION_CHANGED_EVENT);
          }
      }
  }
}
