# DeskOS

DeskOS is a modular ESP32-based embedded smart desk controller designed using professional firmware architecture principles.

Rather than building isolated tutorials, every subsystem is designed to become part of one complete embedded product.

---

## Current Version

**v0.9**

---

## Current Features

### User Interface

- SSD1306 OLED display
- Scrollable menu system
- System status dashboard
- Modular screen rendering
- Professional navigation layout

### Security

- RFID authentication using RC522
- System lock screen
- Authorized UID verification
- Automatic lock after 3 minutes of inactivity

### Hardware Modules

- LED brightness control (ESP32 LEDC PWM)
- Relay control
- SG90 servo position control
- DHT11 temperature & humidity monitoring

### Firmware Architecture

- InputManager
- DisplayManager
- LedManager
- RelayManager
- SensorManager
- ServoManager
- RfidManager

---

## Hardware

- ESP32 Development Board
- SSD1306 OLED
- RC522 RFID Reader
- DHT11 Sensor
- SG90 Servo
- Relay Module
- LED
- Analog Joystick

---

## Project Goals

Upcoming development includes:

- RFID enrollment system
- Persistent storage using ESP32 Preferences
- Wi-Fi connectivity
- Embedded web dashboard
- Raspberry Pi backend
- MQTT communication
- Event logging
- OTA firmware updates
- Home automation integration

---

## Version History

### v0.9

- Added RC522 RFID authentication
- Added lock screen
- Added authorized UID verification
- Added automatic lock after inactivity

### v0.8

- Added system status dashboard
- Improved diagnostics interface

### v0.7

- Added ServoManager
- SG90 position control

### v0.6

- Added SensorManager
- DHT11 monitoring

### v0.5

- Refactored OLED rendering into DisplayManager

### v0.4

- Added RelayManager

### v0.3

- Added menu state machine
- Added scrolling menus

### v0.2

- Added OLED navigation system

### v0.1

- Initial DeskOS prototype