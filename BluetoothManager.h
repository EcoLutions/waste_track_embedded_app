#ifndef BLUETOOTH_MANAGER_H
#define BLUETOOTH_MANAGER_H

#include "ICommunication.h"
#include <BluetoothSerial.h>

class BluetoothManager : public ICommunication {
private:
  BluetoothSerial SerialBT;
  const char* deviceName;
  unsigned long lastLogTime = 0; 

public:
  BluetoothManager(const char* name);

  void begin() override;
  void handle() override;
  bool isConnected() override;
  String getAddress() override; // Retorna el nombre o MAC
  bool sendData(const String& data) override;
  bool available() override;
  String readData() override;
};

#endif