#include "EcolutionDevice.h"
#include <Arduino.h>

EcolutionDevice::EcolutionDevice(
  ICommunication* communication,
  int echoPin,
  int triggerPin,
  int buzzerPin,
  int txPin,
  int rxPin
  ) 
  : 
    comm(communication),
    actuator(buzzerPin, this), 
    sensor1(triggerPin, echoPin, this),
    sensor2(txPin, rxPin, this)  {}

void EcolutionDevice::sendData(){
  if (!comm) return;

  float lat = sensor2.getLatitude();
  float lon = sensor2.getLongitude();
  float volume = (confirmedVolume < 0) ? 0.0 : confirmedVolume;
  float fillPercentage = (volume / CONTAINER_TOTAL_VOLUME_LITERS) * 100.0;

  String json = "{";
  json += "\"topic\": \"sensor/reading\",";
          
  json += "\"data\": {"; 
  json += "\"lat\": " + String(lat, 6) + ",";
  json += "\"lon\": " + String(lon, 6) + ",";
  json += "\"vol\": " + String(volume, 2) + ",";
  json += "\"pct\": " + String(fillPercentage, 1) + ",";
  json += "\"ale\": " + String(alert); 
  json += "}"; 
  json += "}";

  comm->sendData(json);
}

void EcolutionDevice::processIncomingCommand(String jsonCommand) {
  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, jsonCommand);

  if (error) {
    Serial.print("Error parseando JSON recibido: ");
    Serial.println(error.c_str());
    return;
  }

  if (!doc.containsKey("topic")) {
      return; 
  }

  const char* topic = doc["topic"];
  
  //Ping pong command for pairing
  if (strcmp(topic, "command/ping") == 0) {
    String pongJson = "{\"topic\": \"command/pong\", \"device\": \"Ecolution\", \"status\": \"online\"}";
    if (comm) {
      comm->sendData(pongJson);
    }
    Serial.println("Ping recibido -> Pong enviado.");
    return;
  }

  //returns current reading for verification
  if (strcmp(topic, "request/current_reading") == 0) {
    float lat = sensor2.getLatitude();
    float lon = sensor2.getLongitude();
    float volume = (confirmedVolume < 0) ? 0.0 : confirmedVolume;
    float fillPercentage = (volume / CONTAINER_TOTAL_VOLUME_LITERS) * 100.0;

    String json = "{";
    json += "\"topic\": \"response/current_reading\",";
          
    json += "\"data\": {"; 
    json += "\"lat\": " + String(lat, 6) + ",";
    json += "\"lon\": " + String(lon, 6) + ",";
    json += "\"vol\": " + String(volume, 2) + ",";
    json += "\"pct\": " + String(fillPercentage, 1) + ",";
    json += "\"ale\": " + String(alert); 
    json += "}"; 
    json += "}";
    if (comm) {
      comm->sendData(json);
    }
    Serial.println("Enviando lectura actual");
  }


  if (strcmp(topic, "config/threshold") == 0) {
    if (doc["data"].is<JsonObject>() && doc["data"].containsKey("value")) {
      float newValue = doc["data"]["value"];

      // Validamos rango lógico (0% a 100%)
      if (newValue > 0 && newValue <= 100) {
        container_max_volume_threshold = newValue;
            
        Serial.print("UMBRAL ACTUALIZADO A: ");
        Serial.println(container_max_volume_threshold);
      } else {
        Serial.println("Error: Valor de umbral fuera de rango (0-100)");
      }
    }
  }

  if (strcmp(topic, "config/interval") == 0) {
    if (doc["data"].is<JsonObject>() && doc["data"].containsKey("seconds")) {
      int newInterval = doc["data"]["seconds"];

      // Validamos rango lógico (>=1)
      if (newInterval <= 1) {
        //data_send_time = newInterval;
            
        Serial.print("Intervalo de envio de datos actualizado A: ");
        //Serial.println(data_send_time);
      } else {
        Serial.println("Error: Valor de umbral fuera de rango (0-100)");
      }
    }
  }

  //remote reset
  if (strcmp(topic, "command/reset") == 0) {
    Serial.println("Reiniciando");
    delay(1000);
    ESP.restart();
  }



}


void EcolutionDevice::on(Event event) {
  if (event == UltrasonicSensor::DISTANCE_CHANGED_EVENT) {
      float volume = sensor1.getVolume();
      if (abs(volume - pendingVolume) > 1.5) {
        pendingVolume = volume; 
        stabilityTimer = millis();
        Serial.println("Cambio detectado... esperando estabilidad.");
      }
  }

  if(event == GPSSensor::LOCATION_CHANGED_EVENT){
    float latitude = sensor2.getLatitude();
    float longitud = sensor2.getLongitude();
    //Serial.print("Latitud: ");
    //Serial.println(latitude, 6);
    //Serial.print("Longitud: ");
    //Serial.println(longitud, 6);
    //Serial.println("---------------");
    //String jsonGPS = "{\"sensor\": \"gps\", \"lat\": " + String(latitude, 6) + ", \"lon\": " + String(longitud, 6) + "}";
    //this->sendData();

  }

}

void EcolutionDevice::handle(Command command) {
    if (command == BuzzerActuator::OFF_ALERT_COMMAND) {
      Serial.printf("Buzzer state: OFF");
    }
    else if (command == BuzzerActuator::ON_ALERT_COMMAND) {
      Serial.printf("Buzzer state: ON");
    }
}

void EcolutionDevice::confirmVolume(){
  if (pendingVolume != confirmedVolume) {
    if (millis() - stabilityTimer >= STABILITY_TIME) {  
      confirmedVolume = pendingVolume;
            
      Serial.print("Volumen CONFIRMADO: ");
      Serial.println(confirmedVolume);

      float volumePercent = (confirmedVolume / CONTAINER_TOTAL_VOLUME_LITERS) * 100.0;

      Serial.print("Nivel de basura: ");
      Serial.print(volumePercent);
      Serial.println("%");


      if (volumePercent >= container_max_volume_threshold) {
        alert = true;
        actuator.handle(BuzzerActuator::ON_ALERT_COMMAND);
      } 
      else if (volumePercent < (container_max_volume_threshold - 5.0)) {
        alert = false;
        actuator.handle(BuzzerActuator::OFF_ALERT_COMMAND);
      }
      this->sendData();
            
    }
  }
}

void EcolutionDevice::update() {
  if (comm->available()) {
    String jsonReceived = comm->readData();
    Serial.print("Comando recibido: ");
    Serial.println(jsonReceived);
    this->processIncomingCommand(jsonReceived);
  }
  sensor2.update();
  sensor1.update();
  this->confirmVolume();
}