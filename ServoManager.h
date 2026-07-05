#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "Config.h"

class ServoManager {
public:
  void begin();
  void update();

  void setAngle(int value);
  void increase(int step);
  void decrease(int step);

  int getAngle();

private:
  Servo servo;
  int angle = 90;
};