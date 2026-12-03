#include <ArduinoBLE.h>
#include "Adafruit_DRV2605.h"
bool pressed = false;

// put your setup code here, to run once:
int buttonPin = D7;
Adafruit_DRV2605 drv;

void setup() {
  Serial.begin(115200);


  if (!drv.begin()) {
    while (1);
  }

  // if (!BLE.begin()) {
  //   Serial.println("Starting BLE failed!");
  //   while (1);
  // }
  
  drv.setMode(DRV2605_MODE_INTTRIG);

  pinMode(buttonPin, INPUT_PULLDOWN);


  // BLE.setLocalName("CLAWS-Haptic");
  // BLE.setAdvertisedService(ledService);

  // ledService.addCharacteristic(switchChar);
  // BLE.addService(ledService);

  // BLE.setEventHandler(BLEConnected, bleConnectHandler);
  // BLE.setEventHandler(BLEDisconnected, bleDisconnectHandler);
  // switchChar.setEventHandler(BLEWritten, switchCharacteristicWritten);

  // switchChar.writeValue((byte)0x00);
  // BLE.advertise();
  // Serial.println("BLE advertising started for external LED");
}

void loop() {
  // put your main code here, to run repeatedly:
    int state = digitalRead(buttonPin);

    if (state && !pressed)
    {
      drv.setWaveform(0, 14);  // Slot 0: Effect #4 (Strong Click - 100%)
      drv.setWaveform(1, 0);  // Slot 1: 0 signals the end of the sequence
      drv.go();
                    // Trigger the playback
    }
    pressed = state;

    delay (100);
}
