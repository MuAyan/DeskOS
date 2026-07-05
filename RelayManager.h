#pragma once
#include <Arduino.h>
#include "Config.h"

class RelayManager {
public:
  void begin();
  void toggle();
  void setState(bool state);
  void update();

  bool isOn();

private:
  bool relayOn = false;
};