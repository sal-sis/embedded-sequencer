#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "oled_display.h"
#include "menu.h"
#include "octave_control.h"

// Menu buttons
const byte UP_PIN = 50;
const byte DOWN_PIN = 51;
const byte SELECT_PIN = 45;
const byte CANCEL_PIN = 43;

// Menu items
const char* menuItems[] = {
    "Play",
    "New layer",
    "Save",
    "Load",
    "Discard"
};

const byte MENU_SIZE = 5;

// Menu state
Screen currentScreen = MAIN_MENU;

int selectedItem = 0;

// Internal drawing functions
void drawMainMenu();
void drawPlayMenu();

// Initialize menu
void initMenu() {
    pinMode(UP_PIN, INPUT_PULLUP);
    pinMode(DOWN_PIN, INPUT_PULLUP);
    pinMode(SELECT_PIN, INPUT_PULLUP);
    pinMode(CANCEL_PIN, INPUT_PULLUP);

    drawMenu();
}

// Update menu selection
void updateMenu() {
    static bool lastUp = HIGH;
    static bool lastDown = HIGH;
    static bool lastSelect = HIGH;
    static bool lastCancel = HIGH;

    static unsigned long lastPress = 0;
    const unsigned long debounceTime = 50;

    bool up = digitalRead(UP_PIN);
    bool down = digitalRead(DOWN_PIN);
    bool select = digitalRead(SELECT_PIN);
    bool cancel = digitalRead(CANCEL_PIN);

    bool upPressed = lastUp == HIGH && up == LOW;
    bool downPressed = lastDown == HIGH && down == LOW;
    bool selectPressed = lastSelect == HIGH && select == LOW;
    bool cancelPressed = lastCancel == HIGH && cancel == LOW;

    lastUp = up;
    lastDown = down;
    lastSelect = select;
    lastCancel = cancel;

    static int lastOctave = getOctave();

    int octave = getOctave();

    if (octave != lastOctave) {
        lastOctave = octave;

        if (currentScreen == PLAY_MENU) {
          drawMenu();
       }
    }

    if (millis() - lastPress < debounceTime) {
        return;
    }

    if (!upPressed && !downPressed &&
        !selectPressed && !cancelPressed) {
        return;
    }

    lastPress = millis();

    switch (currentScreen) {

        case MAIN_MENU:

            if (upPressed) {
                selectedItem--;

                if (selectedItem < 0) {
                    selectedItem = MENU_SIZE - 1;
                }
            }

            else if (downPressed) {
                selectedItem++;

                if (selectedItem >= MENU_SIZE) {
                    selectedItem = 0;
                }
            }

            else if (selectPressed) {
                if (selectedItem == 0) {
                    currentScreen = PLAY_MENU;
                }
            }

       break;

      case PLAY_MENU:

      if (cancelPressed) {
         currentScreen = MAIN_MENU;
      }

      break;
    }

    drawMenu();
}

// Draw the currently active screen
void drawMenu() {
    display.clearDisplay();

    switch (currentScreen) {

        case MAIN_MENU:
            drawMainMenu();
            break;

        case PLAY_MENU:
            drawPlayMenu();
            break;
    }

    display.display();
}

// Draw main menu
void drawMainMenu() {
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("SEQUENCER");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    for (int i = 0; i < MENU_SIZE; i++) {

        display.setCursor(5, 16 + i * 10);

        if (i == selectedItem) {
            display.print("> ");
        } else {
            display.print("  ");
        }

        display.println(menuItems[i]);
    }
}

// Draw play menu
void drawPlayMenu() {
    int currentOctave = getOctave();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.print("PLAY MENU");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    // Octave label
    display.setCursor(0, 25);
    display.print("OCT:");

    // Octave boxes and numbers
    for (int i = 1; i < 6; i++) {
      int x = 30 + (i - 1) * 16;
      int octave = i + 1;

      // Octave number above the box
      display.setCursor(x + 2, 17);
      display.print(octave);

      // Highlight the currently selected octave
      if (octave == currentOctave) {
          display.fillRect(x, 28, 10, 10, SSD1306_WHITE);
      } else {
         display.drawRect(x, 28, 10, 10, SSD1306_WHITE);
      }
    }
    
    // Print current mode
    display.setCursor(0, 45);
    display.print("STAT: ");
}

bool isPlayMenu() {
    return currentScreen == PLAY_MENU;
}
