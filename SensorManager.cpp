#include "SensorManager.h"

void SensorManager::begin() {
  dht.begin();
}

void SensorManager::update() {
  unsigned long now = millis();

  if (now - lastReadTime < readInterval) {
    return;
  }

  lastReadTime = now;

  float newHumidity = dht.readHumidity();
  float newTemperature = dht.readTemperature();

  if (isnan(newHumidity) || isnan(newTemperature)) {
    validReading = false;
    return;
  }

  humidity = newHumidity;
  temperature = newTemperature;
  validReading = true;
}

float SensorManager::getTemperature() {
  return temperature;
}

float SensorManager::getHumidity() {
  return humidity;
}

bool SensorManager::hasValidReading() {
  return validReading;
}