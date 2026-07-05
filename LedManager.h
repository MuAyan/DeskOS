#pragma once
#include <Arduino.h>
#include "Config.h"

class LedManager {
public:
  void begin();
  void setBrightness(int value);
  void increase(int step);
  void decrease(int step);
  void update();

  int getBrightness();
  int getBrightnessPercent();

private:
  int brightness = 128;
};