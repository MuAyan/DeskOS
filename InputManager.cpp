#include "InputManager.h"

void InputManager::begin() {
  pinMode(JOY_SW_PIN, INPUT_PULLUP);
}

InputEvent InputManager::read() {
  int joyX = analogRead(JOY_X_PIN);
  int joyY = analogRead(JOY_Y_PIN);
  int buttonState = digitalRead(JOY_SW_PIN);

  unsigned long now = millis();

  if (now - lastInputTime < inputCooldown) {
    return INPUT_NONE;
  }

  if (joyX < 1000) {
    lastInputTime = now;
    return INPUT_DOWN;
  }

  if (joyX > 3000) {
    lastInputTime = now;
    return INPUT_UP;
  }

  if (joyY < 1000) {
    lastInputTime = now;
    return INPUT_LEFT;
  }

  if (joyY > 3000) {
    lastInputTime = now;
    return INPUT_RIGHT;
  }

  if (buttonState == LOW) {
    lastInputTime = now;
    return INPUT_PRESS;
  }

  return INPUT_NONE;
}