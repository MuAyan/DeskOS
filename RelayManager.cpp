#include "RelayManager.h"

void RelayManager::begin() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);
}

void RelayManager::toggle() {
  relayOn = !relayOn;
}

void RelayManager::setState(bool state) {
  relayOn = state;
}

void RelayManager::update() {
  digitalWrite(RELAY_PIN, relayOn ? HIGH : LOW);
}

bool RelayManager::isOn() {
  return relayOn;
}