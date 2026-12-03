#include <ArduinoBLE.h>
#include "Adafruit_DRV2605.h"

BLEService ledService("19B10000-E8F2-537E-4F6C-D104768A1214");
BLEByteCharacteristic switchChar("19B10001-E8F2-537E-4F6C-D104768A1214", BLERead | BLEWrite);

Adafruit_DRV2605 drv;

void setup() {
  Serial.begin(115200);


  if (!drv.begin()) {
    Serial.println("Starting drv failed!");
    while (1);
  }

  if (!BLE.begin()) {
    Serial.println("Starting BLE failed!");
    while (1);
  }
  
  drv.setMode(DRV2605_MODE_REALTIME);

  drv.setRealtimeValue(0);

  BLE.setLocalName("CLAWS-Haptic");
  BLE.setAdvertisedService(ledService);

  ledService.addCharacteristic(switchChar);
  BLE.addService(ledService);

  BLE.setEventHandler(BLEConnected, bleConnectHandler);
  BLE.setEventHandler(BLEDisconnected, bleDisconnectHandler);
  switchChar.setEventHandler(BLEWritten, switchCharacteristicWritten);

  switchChar.writeValue((byte)0x00);
  BLE.advertise();
  Serial.println("BLE advertising started for external LED");
}

void loop() {
  BLE.poll();

  if (switchChar.value() == 1)
  {
    drv.setRealtimeValue(100);
    delay(250);
    drv.setRealtimeValue(0);
    delay(250);
  }
  else
  {
    drv.setRealtimeValue(0);
  }
}

void bleConnectHandler(BLEDevice central) {
  Serial.print("Connected to central: ");
  Serial.println(central.address());
}

void bleDisconnectHandler(BLEDevice central) {
  Serial.print("Disconnected from central: ");
  Serial.println(central.address());
  BLE.advertise();
}

// void switchCharacteristicWritten(BLEDevice central, BLECharacteristic characteristic) {
//   byte value = switchChar.value();
//   Serial.print("Received byte: ");
//   Serial.println(value);

//   // External LEDs wired to GND are active-HIGH:
//   isPulsing = value;
// }
