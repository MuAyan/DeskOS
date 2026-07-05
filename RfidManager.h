#pragma once
#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>
#include "Config.h"

class RfidManager {
public:
  void begin();
  void update();

  bool hasNewCard();
  bool isAuthorized();
  String getLastUID();

private:
  MFRC522 rfid = MFRC522(RFID_SS_PIN, RFID_RST_PIN);

  String lastUID = "";
  bool newCard = false;
  bool authorized = false;

  String readUID();
};