#include "ModestIoT.h"
#include "EcolutionDevice.h"
#include "BluetoothManager.h"

const char* deviceName = "Ecolution_Device";

BluetoothManager btManager(deviceName);
EcolutionDevice device(&btManager);  

void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);
  delay(1000);
  Serial.println("Ecolutions");
  Serial.println("Developer: Eric Ernesto Hernandez Tuiro");
  btManager.begin(); 
}

void loop() {
  btManager.handle();
  device.update(); 
}