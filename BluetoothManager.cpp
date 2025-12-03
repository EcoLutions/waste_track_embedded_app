#include "BluetoothManager.h"

BluetoothManager::BluetoothManager(const char* name) 
    : deviceName(name) {}

void BluetoothManager::begin() {
  SerialBT.begin(deviceName);
  Serial.print("Bluetooth ENCENDIDO. Esperando cliente en: ");
  Serial.println(deviceName);
}

void BluetoothManager::handle() {
  if (!SerialBT.hasClient()) { 
    //5000ms (5 segundos)
    if (millis() - lastLogTime >= 5000) {  
      lastLogTime = millis();
      Serial.println("Esperando cliente BT...");
    }
  }
}

bool BluetoothManager::isConnected() {
  return SerialBT.hasClient(); 
}

String BluetoothManager::getAddress() {
  //Bluetooth has no ip address, so device name is returned
  return String(deviceName);
}

bool BluetoothManager::sendData(const String& data) {
  if (!isConnected()) {
    Serial.println("Nadie escucha el Bluetooth...");
    return false; 
  }
  SerialBT.println(data);
  return true;
}

bool BluetoothManager::available() {
    return SerialBT.available() > 0;
}

String BluetoothManager::readData() {
  if (SerialBT.available()) {
    // Leemos hasta encontrar un salto de línea (que marca el fin del mensaje)
    String data = SerialBT.readStringUntil('\n');
    data.trim();
    return data;
  }
  return "";
}