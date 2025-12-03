#ifndef ECOLUTION_DEVICE_H
#define ECOLUTION_DEVICE_H

#include "Device.h"
#include "BuzzerActuator.h"
#include "UltrasonicSensor.h"
#include "GPSSensor.h"
#include "ICommunication.h"
#include <ArduinoJson.h>



class EcolutionDevice : public Device {
private:
  ICommunication* comm;
  BuzzerActuator actuator;
  UltrasonicSensor sensor1;
  GPSSensor sensor2;
  void confirmVolume(); //Confirmar cambio de volumen del contenedor
  void sendData();

public:
  static const int BUZZER_PIN = 21;
  static const int ULTRASONIC_TRIGGER_PIN = 26;
  static const int ULTRASONIC_ECHO_PIN = 25;
  static const int GPS_SENSOR_TX_PIN = 17; // Va al RX del GPS
  static const int GPS_SENSOR_RX_PIN = 16; // Va al TX del GPS
  static constexpr float CONTAINER_HEIGHT_CM = 16.0;       // cm
  static constexpr float CONTAINER_AREA_CM2 = 294.0;       // cm²
  static constexpr float CONTAINER_TOTAL_VOLUME_LITERS = (CONTAINER_HEIGHT_CM * CONTAINER_AREA_CM2) / 1000.0;
  // VARIABLES DE ESTABILIDAD
  float pendingVolume = -1.0;          // Volumen que estamos evaluando
  float confirmedVolume = -1.0;        // Volumen oficial confirmado
  unsigned long stabilityTimer = 0;    // Timer
  const unsigned long STABILITY_TIME = 500; // 3 segundos
  bool alert = false;
  float container_max_volume_threshold = 30.0;

  EcolutionDevice(
    ICommunication* communication,
    int echoPin = ULTRASONIC_ECHO_PIN,
    int triggerPin = ULTRASONIC_TRIGGER_PIN,
    int buzzerPin = BUZZER_PIN,
    int txPin = GPS_SENSOR_TX_PIN,
    int rxPin = GPS_SENSOR_RX_PIN
  );

  void on(Event event) override; // Sensores
  void handle(Command command) override; // Actuadores
  void update(); // Actualizar info de sensores
  void processIncomingCommand(String jsonCommand);

};

#endif