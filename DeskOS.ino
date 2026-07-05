#include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "Config.h"
#include "InputManager.h"
#include "LedManager.h"
#include "RelayManager.h"
#include "DisplayManager.h"
#include "SensorManager.h"
#include "ServoManager.h"
#include "RfidManager.h"

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

InputManager inputManager;
LedManager ledManager;
RelayManager relayManager;
DisplayManager displayManager;
SensorManager sensorManager;
ServoManager servoManager;
RfidManager rfidManager;

enum SystemState {
  SYSTEM_LOCKED,
  SYSTEM_UNLOCKED
};

enum Screen {
  SCREEN_HOME,
  SCREEN_STATUS,
  SCREEN_LED_MENU,
  SCREEN_LED_BRIGHTNESS,
  SCREEN_RELAY_MENU,
  SCREEN_RELAY_CONTROL,
  SCREEN_SENSORS_MENU,
  SCREEN_ENVIRONMENT,
  SCREEN_SERVO_MENU,
  SCREEN_SERVO_POSITION,
  SCREEN_SETTINGS
};

SystemState systemState = SYSTEM_LOCKED;
Screen currentScreen = SCREEN_HOME;

String lastScannedUID = "";
bool accessDenied = false;

unsigned long unlockTime = 0;
unsigned long deniedTime = 0;
unsigned long lastActivityTime = 0;

const unsigned long AUTO_LOCK_TIME = 180000; // 3 minutes

int selectedIndex = 0;
int scrollOffset = 0;

int ledMenuIndex = 0;
int ledMenuScroll = 0;

int relayMenuIndex = 0;
int relayMenuScroll = 0;

int sensorsMenuIndex = 0;
int sensorsMenuScroll = 0;

int servoMenuIndex = 0;
int servoMenuScroll = 0;

const int HOME_ITEM_COUNT = 8;
const char* homeItems[HOME_ITEM_COUNT] = {
  "Status",
  "LED",
  "Relay",
  "Sensors",
  "Servo",
  "Security",
  "Network",
  "Settings"
};

const int LED_ITEM_COUNT = 2;
const char* ledItems[LED_ITEM_COUNT] = {
  "Brightness",
  "Back"
};

const int RELAY_ITEM_COUNT = 3;
const char* relayItems[RELAY_ITEM_COUNT] = {
  "Toggle",
  "Status",
  "Back"
};

const int SENSORS_ITEM_COUNT = 2;
const char* sensorsItems[SENSORS_ITEM_COUNT] = {
  "Environment",
  "Back"
};

const int SERVO_ITEM_COUNT = 2;
const char* servoItems[SERVO_ITEM_COUNT] = {
  "Position",
  "Back"
};

void setup() {
  Serial.begin(115200);

  inputManager.begin();
  ledManager.begin();
  relayManager.begin();
  sensorManager.begin();
  servoManager.begin();

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED failed");
    while (true);
  }

  displayManager.begin(&display);

  rfidManager.begin();

  display.clearDisplay();
  display.display();

  Serial.println("DeskOS v0.9 booted");
  Serial.println("System locked. Tap RFID card.");
}

void loop() {
  InputEvent input = inputManager.read();

  if (systemState == SYSTEM_UNLOCKED && input != INPUT_NONE) {
    lastActivityTime = millis();
  }

  sensorManager.update();
  rfidManager.update();

  updateSystemState(input);
  updateOutputs();
  renderSystem();
}

void updateSystemState(InputEvent input) {
  if (systemState == SYSTEM_LOCKED) {
    handleLockedState();
    return;
  }

  if (systemState == SYSTEM_UNLOCKED) {
    updateState(input);

    if (millis() - lastActivityTime >= AUTO_LOCK_TIME) {
      lockSystem();
    }
  }
}

void handleLockedState() {
  if (rfidManager.hasNewCard()) {
    lastScannedUID = rfidManager.getLastUID();

    if (rfidManager.isAuthorized()) {
      systemState = SYSTEM_UNLOCKED;
      accessDenied = false;
      unlockTime = millis();
      lastActivityTime = millis();
      currentScreen = SCREEN_HOME;

      Serial.println("Access granted");
    } else {
      accessDenied = true;
      deniedTime = millis();

      Serial.print("Access denied UID: ");
      Serial.println(lastScannedUID);
    }
  }

  if (accessDenied && millis() - deniedTime > 2000) {
    accessDenied = false;
  }
}

void lockSystem() {
  systemState = SYSTEM_LOCKED;
  currentScreen = SCREEN_HOME;
  lastScannedUID = "";
  accessDenied = false;

  Serial.println("System auto-locked.");
}

void updateState(InputEvent input) {
  switch (currentScreen) {
    case SCREEN_HOME:
      handleHome(input);
      break;

    case SCREEN_STATUS:
      if (input == INPUT_LEFT || input == INPUT_PRESS) {
        goHome();
      }
      break;

    case SCREEN_LED_MENU:
      handleLedMenu(input);
      break;

    case SCREEN_LED_BRIGHTNESS:
      handleLedBrightness(input);
      break;

    case SCREEN_RELAY_MENU:
      handleRelayMenu(input);
      break;

    case SCREEN_RELAY_CONTROL:
      handleRelayControl(input);
      break;

    case SCREEN_SENSORS_MENU:
      handleSensorsMenu(input);
      break;

    case SCREEN_ENVIRONMENT:
      handleEnvironment(input);
      break;

    case SCREEN_SERVO_MENU:
      handleServoMenu(input);
      break;

    case SCREEN_SERVO_POSITION:
      handleServoPosition(input);
      break;

    case SCREEN_SETTINGS:
      if (input == INPUT_LEFT || input == INPUT_PRESS) {
        goHome();
      }
      break;
  }
}

void handleHome(InputEvent input) {
  if (input == INPUT_UP) {
    moveSelection(selectedIndex, scrollOffset, HOME_ITEM_COUNT, -1);
  }

  else if (input == INPUT_DOWN) {
    moveSelection(selectedIndex, scrollOffset, HOME_ITEM_COUNT, 1);
  }

  else if (input == INPUT_PRESS) {
    if (selectedIndex == 0) {
      currentScreen = SCREEN_STATUS;
    }
    else if (selectedIndex == 1) {
      currentScreen = SCREEN_LED_MENU;
      ledMenuIndex = 0;
      ledMenuScroll = 0;
    }
    else if (selectedIndex == 2) {
      currentScreen = SCREEN_RELAY_MENU;
      relayMenuIndex = 0;
      relayMenuScroll = 0;
    }
    else if (selectedIndex == 3) {
      currentScreen = SCREEN_SENSORS_MENU;
      sensorsMenuIndex = 0;
      sensorsMenuScroll = 0;
    }
    else if (selectedIndex == 4) {
      currentScreen = SCREEN_SERVO_MENU;
      servoMenuIndex = 0;
      servoMenuScroll = 0;
    }
    else if (selectedIndex == 7) {
      currentScreen = SCREEN_SETTINGS;
    }
  }
}

void handleLedMenu(InputEvent input) {
  if (input == INPUT_UP) {
    moveSelection(ledMenuIndex, ledMenuScroll, LED_ITEM_COUNT, -1);
  }

  else if (input == INPUT_DOWN) {
    moveSelection(ledMenuIndex, ledMenuScroll, LED_ITEM_COUNT, 1);
  }

  else if (input == INPUT_LEFT) {
    goHome();
  }

  else if (input == INPUT_PRESS) {
    if (ledMenuIndex == 0) {
      currentScreen = SCREEN_LED_BRIGHTNESS;
    }
    else if (ledMenuIndex == 1) {
      goHome();
    }
  }
}

void handleLedBrightness(InputEvent input) {
  if (input == INPUT_UP) {
    ledManager.increase(8);
  }

  else if (input == INPUT_DOWN) {
    ledManager.decrease(8);
  }

  else if (input == INPUT_LEFT || input == INPUT_PRESS) {
    currentScreen = SCREEN_LED_MENU;
  }
}

void handleRelayMenu(InputEvent input) {
  if (input == INPUT_UP) {
    moveSelection(relayMenuIndex, relayMenuScroll, RELAY_ITEM_COUNT, -1);
  }

  else if (input == INPUT_DOWN) {
    moveSelection(relayMenuIndex, relayMenuScroll, RELAY_ITEM_COUNT, 1);
  }

  else if (input == INPUT_LEFT) {
    goHome();
  }

  else if (input == INPUT_PRESS) {
    if (relayMenuIndex == 0) {
      relayManager.toggle();
      currentScreen = SCREEN_RELAY_CONTROL;
    }
    else if (relayMenuIndex == 1) {
      currentScreen = SCREEN_RELAY_CONTROL;
    }
    else if (relayMenuIndex == 2) {
      goHome();
    }
  }
}

void handleRelayControl(InputEvent input) {
  if (input == INPUT_PRESS) {
    relayManager.toggle();
  }

  else if (input == INPUT_LEFT) {
    currentScreen = SCREEN_RELAY_MENU;
  }
}

void handleSensorsMenu(InputEvent input) {
  if (input == INPUT_UP) {
    moveSelection(sensorsMenuIndex, sensorsMenuScroll, SENSORS_ITEM_COUNT, -1);
  }

  else if (input == INPUT_DOWN) {
    moveSelection(sensorsMenuIndex, sensorsMenuScroll, SENSORS_ITEM_COUNT, 1);
  }

  else if (input == INPUT_LEFT) {
    goHome();
  }

  else if (input == INPUT_PRESS) {
    if (sensorsMenuIndex == 0) {
      currentScreen = SCREEN_ENVIRONMENT;
    }
    else if (sensorsMenuIndex == 1) {
      goHome();
    }
  }
}

void handleEnvironment(InputEvent input) {
  if (input == INPUT_LEFT || input == INPUT_PRESS) {
    currentScreen = SCREEN_SENSORS_MENU;
  }
}

void handleServoMenu(InputEvent input) {
  if (input == INPUT_UP) {
    moveSelection(servoMenuIndex, servoMenuScroll, SERVO_ITEM_COUNT, -1);
  }

  else if (input == INPUT_DOWN) {
    moveSelection(servoMenuIndex, servoMenuScroll, SERVO_ITEM_COUNT, 1);
  }

  else if (input == INPUT_LEFT) {
    goHome();
  }

  else if (input == INPUT_PRESS) {
    if (servoMenuIndex == 0) {
      currentScreen = SCREEN_SERVO_POSITION;
    }
    else if (servoMenuIndex == 1) {
      goHome();
    }
  }
}

void handleServoPosition(InputEvent input) {
  if (input == INPUT_UP) {
    servoManager.increase(5);
  }

  else if (input == INPUT_DOWN) {
    servoManager.decrease(5);
  }

  else if (input == INPUT_LEFT || input == INPUT_PRESS) {
    currentScreen = SCREEN_SERVO_MENU;
  }
}

void moveSelection(int &index, int &scroll, int itemCount, int direction) {
  index += direction;

  if (index < 0) {
    index = itemCount - 1;
  }

  if (index >= itemCount) {
    index = 0;
  }

  if (index < scroll) {
    scroll = index;
  }

  if (index >= scroll + VISIBLE_ROWS) {
    scroll = index - VISIBLE_ROWS + 1;
  }
}

void goHome() {
  currentScreen = SCREEN_HOME;
}

void updateOutputs() {
  ledManager.update();
  relayManager.update();
  servoManager.update();
}

void renderSystem() {
  displayManager.clear();

  if (systemState == SYSTEM_LOCKED) {
    displayManager.renderLocked(lastScannedUID, accessDenied);
    displayManager.show();
    return;
  }

  if (millis() - unlockTime < 1000) {
    displayManager.renderUnlocked();
    displayManager.show();
    return;
  }

  renderScreen();
}

void renderScreen() {
  switch (currentScreen) {
    case SCREEN_HOME:
      displayManager.renderMenu("DeskOS v0.9", homeItems, HOME_ITEM_COUNT, selectedIndex, scrollOffset);
      break;

    case SCREEN_STATUS:
      displayManager.renderStatus(
        ledManager.getBrightnessPercent(),
        relayManager.isOn(),
        servoManager.getAngle(),
        sensorManager.getTemperature(),
        sensorManager.getHumidity(),
        sensorManager.hasValidReading()
      );
      break;

    case SCREEN_LED_MENU:
      displayManager.renderMenu("LED", ledItems, LED_ITEM_COUNT, ledMenuIndex, ledMenuScroll);
      break;

    case SCREEN_LED_BRIGHTNESS:
      displayManager.renderBrightnessEditor(
        ledManager.getBrightness(),
        ledManager.getBrightnessPercent()
      );
      break;

    case SCREEN_RELAY_MENU:
      displayManager.renderMenu("Relay", relayItems, RELAY_ITEM_COUNT, relayMenuIndex, relayMenuScroll);
      break;

    case SCREEN_RELAY_CONTROL:
      displayManager.renderRelayControl(relayManager.isOn());
      break;

    case SCREEN_SENSORS_MENU:
      displayManager.renderMenu("Sensors", sensorsItems, SENSORS_ITEM_COUNT, sensorsMenuIndex, sensorsMenuScroll);
      break;

    case SCREEN_ENVIRONMENT:
      displayManager.renderEnvironment(
        sensorManager.getTemperature(),
        sensorManager.getHumidity(),
        sensorManager.hasValidReading()
      );
      break;

    case SCREEN_SERVO_MENU:
      displayManager.renderMenu("Servo", servoItems, SERVO_ITEM_COUNT, servoMenuIndex, servoMenuScroll);
      break;

    case SCREEN_SERVO_POSITION:
      displayManager.renderServoPosition(servoManager.getAngle());
      break;

    case SCREEN_SETTINGS:
      displayManager.renderPlaceholder("Settings");
      break;
  }

  displayManager.show();
}