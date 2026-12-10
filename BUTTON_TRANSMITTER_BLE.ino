#include <ArduinoBLE.h>
#include "Adafruit_DRV2605.h"

bool pressed = false;

// put your setup code here, to run once:
int buttonPin = D7;
Adafruit_DRV2605 drv;

BLEService buttonService("19B10000-E8F2-537E-4F6C-D104768A1214");
BLEByteCharacteristic buttonChar("19B10001-E8F2-537E-4F6C-D104768A1214", BLERead | BLENotify);

void bleConnectHandler(BLEDevice central) {
  Serial.print("Connected to central: ");
  Serial.println(central.address());
}

void bleDisconnectHandler(BLEDevice central) {
  Serial.print("Disconnected from central: ");
  Serial.println(central.address());
  BLE.advertise();
}


void setup() {
  Serial.begin(115200);


  if (!drv.begin()) {
    Serial.println("Starting DRV failed!");
    while (1);
  }           

  if (!BLE.begin()) {
    Serial.println("Starting BLE failed!");
    while (1);
  }
  
  drv.setMode(DRV2605_MODE_INTTRIG);

  pinMode(buttonPin, INPUT_PULLDOWN);


  BLE.setLocalName("CLAWS-Haptic");
  BLE.setAdvertisedService(buttonService);

  buttonService.addCharacteristic(buttonChar);

  BLE.addService(buttonService);

  BLE.setEventHandler(BLEConnected, bleConnectHandler);
  BLE.setEventHandler(BLEDisconnected, bleDisconnectHandler);
  
  buttonChar.writeValue((byte)0x00);

  BLE.advertise();
  Serial.println("BLE advertising started for external LED");
}

void loop() {
  BLE.poll();
  // put your main code here, to run repeatedly:
    int state = digitalRead(buttonPin);

    if (state && !pressed)
    {
      drv.setWaveform(0, 14);  // Slot 0: Effect #4 (Strong Click - 100%)
      drv.setWaveform(1, 0);  // Slot 1: 0 signals the end of the sequence
      drv.go();
                    // Trigger the playback
      buttonChar.writeValue(state);
    }

    pressed = state;

    delay (100);
}
