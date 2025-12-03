#include "UltrasonicSensor.h"

const Event UltrasonicSensor::DISTANCE_CHANGED_EVENT = Event(DISTANCE_CHANGED_EVENT_ID);

UltrasonicSensor::UltrasonicSensor(int trigPin, int echoPin, EventHandler* eventHandler)
    : Sensor(trigPin, eventHandler), trigPin(trigPin), echoPin(echoPin) {
    pinMode(trigPin, OUTPUT);
    pinMode(echoPin, INPUT);
}

float UltrasonicSensor::getVolume() {
  return volume;
}

void UltrasonicSensor::update() {

  if (millis() - lastRead < interval) {

    return;
  }

  lastRead = millis();

  // Container metrics
  float containerHeight = 16.0;       // cm
  float containerArea  = 294.0;       // cm²
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 10000 micros = espera máxima de 10ms (aprox 1.7 metros).
  long duration = pulseIn(echoPin, HIGH, 10000);

  // 6000 micros aprox 100 cm si sobrepasa está midiendo fuera del tacho (ignoramos).
  if (duration == 0 || duration > 6000) return;  

  float distance = duration * 0.034 / 2; // in cm
  
  //Serial.print("Distancia: ");
  //Serial.println(distance);
  
  float trashHeight = containerHeight - distance;

  //Serial.print("Altura de basura: ");
  //Serial.println(trashHeight);

  // Lecturas imposibles (ruido negativo o mayor al tanque)
  if (trashHeight < 0) trashHeight = 0;
  if (trashHeight > containerHeight) trashHeight = containerHeight;

  float newVolume = trashHeight * containerArea / 1000.0; // Litros

  float umbral = 0.1; 

  if (abs(newVolume - volume) > umbral) {
      volume = newVolume;
      if (handler) {
         handler->on(DISTANCE_CHANGED_EVENT);
      }
  }

  
}