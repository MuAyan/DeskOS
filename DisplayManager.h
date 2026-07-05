#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Config.h"

class DisplayManager {
public:
  void begin(Adafruit_SSD1306* displayRef);

  void renderMenu(
    const char* title,
    const char* items[],
    int itemCount,
    int index,
    int scroll
  );

  void renderBrightnessEditor(int brightness, int percent);
  void renderRelayControl(bool relayOn);
  void renderPlaceholder(const char* title);
  void renderEnvironment(float temperature, float humidity, bool validReading);
  void renderServoPosition(int angle);
  void renderStatus(int ledPercent, bool relayOn, int servoAngle, float temperature, float humidity, bool sensorValid);
  void renderLocked(String uid, bool accessDenied);
  void renderUnlocked();

  void clear();
  void show();

private:
  Adafruit_SSD1306* display;
};