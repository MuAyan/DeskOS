#pragma once
#include <Arduino.h>
#include <DHT.h>
#include "Config.h"

class SensorManager {
public:
  void begin();
  void update();

  float getTemperature();
  float getHumidity();
  bool hasValidReading();

private:
  DHT dht = DHT(DHT_PIN, DHT11);

  float temperature = 0;
  float humidity = 0;
  bool validReading = false;

  unsigned long lastReadTime = 0;
  const unsigned long readInterval = 2000;
};