#pragma once

// OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// I2C
const int OLED_SDA_PIN = 21;
const int OLED_SCL_PIN = 22;

// Outputs
const int LED_PIN = 4;
const int RELAY_PIN = 26;
const int DHT_PIN = 27;
const int SERVO_PIN = 13;

// Joystick
const int JOY_X_PIN = 35;
const int JOY_Y_PIN = 32;
const int JOY_SW_PIN = 33;

// PWM
const int PWM_FREQ = 5000;
const int PWM_RESOLUTION = 8;

// UI
const int VISIBLE_ROWS = 4;
const int MENU_START_Y = 16;
const int ROW_HEIGHT = 11;

// DHT
const int DHT_TYPE = 11;

// RFID RC522
const int RFID_SS_PIN = 5;
const int RFID_RST_PIN = 17;

const String AUTHORIZED_UID = "89 51 AC 9F";