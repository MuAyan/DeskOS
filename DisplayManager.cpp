#include "DisplayManager.h"

void DisplayManager::begin(Adafruit_SSD1306* displayRef) {
  display = displayRef;
}

void DisplayManager::clear() {
  display->clearDisplay();
  display->setTextColor(SSD1306_WHITE);
}

void DisplayManager::show() {
  display->display();
}

void DisplayManager::renderMenu(
  const char* title,
  const char* items[],
  int itemCount,
  int index,
  int scroll
) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println(title);

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  for (int row = 0; row < VISIBLE_ROWS; row++) {
    int itemIndex = scroll + row;

    if (itemIndex >= itemCount) {
      break;
    }

    int y = MENU_START_Y + row * ROW_HEIGHT;
    display->setCursor(0, y);

    if (itemIndex == index) {
      display->print("> ");
    } else {
      display->print("  ");
    }

    display->println(items[itemIndex]);
  }

  if (scroll > 0) {
      display->fillTriangle(
          122, 16,
          119, 22,
          125, 22,
          SSD1306_WHITE
      );
  }


  if (scroll + VISIBLE_ROWS < itemCount) {
      display->fillTriangle(
          119, 57,
          125, 57,
          122, 62,
          SSD1306_WHITE
      );
  }
}

void DisplayManager::renderBrightnessEditor(int brightness, int percent) {
  int barWidth = map(brightness, 0, 255, 0, 100);

  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("Brightness");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->drawRect(0, 22, 104, 12, SSD1306_WHITE);
  display->fillRect(2, 24, barWidth, 8, SSD1306_WHITE);

  display->setTextSize(2);
  display->setCursor(0, 42);
  display->print(percent);
  display->print("%");
}

void DisplayManager::renderRelayControl(bool relayOn) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("Relay Control");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->setTextSize(2);
  display->setCursor(0, 24);

  if (relayOn) {
    display->println("ON");
  } else {
    display->println("OFF");
  }

  display->setTextSize(1);
  display->setCursor(0, 50);
  display->println("Press: Toggle");
}

void DisplayManager::renderPlaceholder(const char* title) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println(title);

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->setCursor(0, 24);
  display->println("Module not built");
}

void DisplayManager::renderEnvironment(float temperature, float humidity, bool validReading) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("Environment");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  if (!validReading) {
    display->setCursor(0, 24);
    display->println("Reading sensor...");
    display->setCursor(0, 40);
    display->println("Check wiring if stuck");
  } else {
    display->setCursor(0, 22);
    display->print("Temp: ");
    display->print(temperature, 1);
    display->println(" C");

    display->setCursor(0, 38);
    display->print("Hum:  ");
    display->print(humidity, 1);
    display->println(" %");
  }

}

void DisplayManager::renderServoPosition(int angle) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("Servo Position");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->setTextSize(2);
  display->setCursor(0, 26);
  display->print(angle);
  display->println(" deg");

  display->setTextSize(1);
  display->setCursor(0, 54);
  display->println("Up/Down");
}

void DisplayManager::renderStatus(
  int ledPercent,
  bool relayOn,
  int servoAngle,
  float temperature,
  float humidity,
  bool sensorValid
) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("DeskOS Status");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->setCursor(0, 16);
  display->print("LED: ");
  display->print(ledPercent);
  display->println("%");

  display->setCursor(0, 26);
  display->print("Relay: ");
  display->println(relayOn ? "ON" : "OFF");

  display->setCursor(0, 36);
  display->print("Servo: ");
  display->print(servoAngle);
  display->println(" deg");

  display->setCursor(0, 46);

  if (sensorValid) {
    display->print("T:");
    display->print(temperature, 1);
    display->print("C H:");
    display->print(humidity, 0);
    display->println("%");
  } else {
    display->println("Sensor: Reading...");
  }
}

void DisplayManager::renderLocked(String uid, bool accessDenied) {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("DeskOS Locked");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->setCursor(0, 22);
  display->println("Tap RFID card");

  if (accessDenied) {
    display->setCursor(0, 54);
    display->println("Access Denied");
  }
}

void DisplayManager::renderUnlocked() {
  display->setTextSize(1);
  display->setCursor(0, 0);
  display->println("Access Granted");

  display->drawLine(0, 10, 127, 10, SSD1306_WHITE);

  display->setTextSize(2);
  display->setCursor(0, 28);
  display->println("Welcome");
}