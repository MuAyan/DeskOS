#include "ServoManager.h"

void ServoManager::begin() {
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(angle);
}

void ServoManager::update() {
  servo.write(angle);
}

void ServoManager::setAngle(int value) {
  angle = constrain(value, 0, 180);
  servo.write(angle);

  Serial.print("Servo angle: ");
  Serial.println(angle);
}

void ServoManager::increase(int step) {
  setAngle(angle + step);
}

void ServoManager::decrease(int step) {
  setAngle(angle - step);
}

int ServoManager::getAngle() {
  return angle;
}