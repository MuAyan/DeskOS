#include "LedManager.h"

void LedManager::begin() {
  ledcAttachChannel(
    LED_PIN,
    PWM_FREQ,
    PWM_RESOLUTION,
    6
  );

  ledcWrite(LED_PIN, brightness);
}

void LedManager::setBrightness(int value) {
  brightness = constrain(value, 0, 255);
}

void LedManager::increase(int step) {
  setBrightness(brightness + step);
}

void LedManager::decrease(int step) {
  setBrightness(brightness - step);
}

void LedManager::update() {
  ledcWrite(LED_PIN, brightness);
}

int LedManager::getBrightness() {
  return brightness;
}

int LedManager::getBrightnessPercent() {
  return map(brightness, 0, 255, 0, 100);
}