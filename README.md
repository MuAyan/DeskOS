# DeskOS

DeskOS is an ESP32-based smart desk controller and embedded systems 
project.

Current version: v0.8

## Features

- OLED user interface
- Scrollable menu system
- Modular firmware architecture
- LED brightness control using ESP32 LEDC PWM
- Relay control
- DHT11 temperature and humidity sensing
- SG90 servo control
- System status dashboard
- Hardware manager structure

## Architecture

DeskOS is organized into separate firmware modules:

- InputManager
- DisplayManager
- LedManager
- RelayManager
- SensorManager
- ServoManager

The main sketch coordinates system state, screen navigation, and module 
updates.

## Hardware

- ESP32 development board
- SSD1306 I2C OLED
- Joystick module
- LED
- Relay module
- DHT11 temperature/humidity sensor
- SG90 servo motor

## Version History

### v0.8
- Added system status dashboard
- Integrated LED, relay, servo, and DHT11 status reporting
- Fixed ESP32 LEDC PWM conflict between LED dimming and servo control

### v0.7
- Added servo control module

### v0.6
- Added DHT11 sensor module

### v0.5
- Refactored OLED rendering into DisplayManager

### v0.4
- Added relay control

### v0.3
- Added screen state machine and scrollable menus

### v0.2
- Added joystick-controlled OLED menu

### v0.1
- Added OLED and LED brightness control
