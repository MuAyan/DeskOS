#include "RfidManager.h"

void RfidManager::begin() {
  SPI.begin(18, 19, 23, RFID_SS_PIN);
  rfid.PCD_Init();
}

void RfidManager::update() {
  newCard = false;
  authorized = false;

  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  lastUID = readUID();
  newCard = true;

  if (AUTHORIZED_UID.length() > 0 && lastUID == AUTHORIZED_UID) {
    authorized = true;
  }

  Serial.print("RFID UID: ");
  Serial.println(lastUID);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

bool RfidManager::hasNewCard() {
  return newCard;
}

bool RfidManager::isAuthorized() {
  return authorized;
}

String RfidManager::getLastUID() {
  return lastUID;
}

String RfidManager::readUID() {
  String uid = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) {
      uid += "0";
    }

    uid += String(rfid.uid.uidByte[i], HEX);

    if (i < rfid.uid.size - 1) {
      uid += " ";
    }
  }

  uid.toUpperCase();
  return uid;
}