#pragma once
#include <Arduino.h>
#include "Config.h"

enum InputEvent {
  INPUT_NONE,
  INPUT_UP,
  INPUT_DOWN,
  INPUT_LEFT,
  INPUT_RIGHT,
  INPUT_PRESS
};

class InputManager {
public:
  void begin();
  InputEvent read();

private:
  unsigned long lastInputTime = 0;
  const unsigned long inputCooldown = 170;
};