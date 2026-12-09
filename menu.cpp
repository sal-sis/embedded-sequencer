#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "oled_display.h"
#include "menu.h"
#include "octave_control.h"
#include "drawMemorySlots.h"
#include "storage.h"
#include "recording.h"

// Menu buttons
const byte UP_PIN = 50;
const byte DOWN_PIN = 51;
const byte SELECT_PIN = 3;
const byte CANCEL_PIN = 2;


// Menu items
const char* menuItems[] = {
    "Play",
    "Track",
    "Save",
    "Load",
    "Discard"
};

const byte MENU_SIZE = 5;

// Menu state
Screen currentScreen = MAIN_MENU;
static bool mainMenuRequested = false;

int selectedItem = 0;
int selectedSlot = 0;

const unsigned long TEMP_SCREEN_DURATION = 2500;
unsigned long tempScreenStart = 0;

const byte SLOT_COUNT = 3;

bool slotOccupied[SLOT_COUNT] = {
    false,
    false,
    false
};

static void refreshSaveSlots() {
  for(uint8_t i = 0; i < SLOT_COUNT; i++) {
    slotOccupied[i] = isSlotUsed(i);
  }
}

// Initialize menu
void initMenu() {
    pinMode(UP_PIN, INPUT_PULLUP);
    pinMode(DOWN_PIN, INPUT_PULLUP);
    pinMode(SELECT_PIN, INPUT_PULLUP);
    pinMode(CANCEL_PIN, INPUT_PULLUP);

    refreshSaveSlots();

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

    //handle menu request from transport
    if (mainMenuRequested) {
        mainMenuRequested = false;

        currentScreen = MAIN_MENU;
        drawMenu();

        return;
    }

    static int lastOctave = getOctave();

    int octave = getOctave();

    if (octave != lastOctave) {
        lastOctave = octave;

        if (currentScreen == PLAY_MENU) {
          drawMenu();
       }
    }

    if (currentScreen == SAVE_SUCCESS || currentScreen == LOAD_SUCCESS) {

    if (millis() - tempScreenStart >= TEMP_SCREEN_DURATION) {
        currentScreen = MAIN_MENU;
        selectedItem = 0;
        drawMenu();
    }

      return;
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
                else if(selectedItem == 2) {
                  refreshSaveSlots();
                  currentScreen = SAVE_MENU;
                }
                
                else if(selectedItem == 3) {
                  refreshSaveSlots();
                  currentScreen = LOAD_MENU;
                }
            }

       break;

      case PLAY_MENU:
        //transport handles navigation in play mode
        return;


      case SAVE_MENU:

      if(upPressed) {
        selectedSlot--;
        
        if(selectedSlot < 0) {
          selectedSlot = SLOT_COUNT -1;
        }
      }

      else if(downPressed) {
        selectedSlot++;

        if(selectedSlot >= SLOT_COUNT) {
          selectedSlot = 0;
        }
      }
      
      else if(cancelPressed) {
        currentScreen = MAIN_MENU;
      }

      else if(selectPressed) {
        if(slotOccupied[selectedSlot]) {
          currentScreen = SAVE_OVERWRITE;
        } 
        else if(saveRecording(selectedSlot)) {
          refreshSaveSlots();

          currentScreen = SAVE_SUCCESS;
          tempScreenStart = millis();
        } 
        
      }

      break;


      case SAVE_OVERWRITE:

      if(selectPressed) {
        if(saveRecording(selectedSlot)) {
          refreshSaveSlots();

          currentScreen = SAVE_SUCCESS;
          tempScreenStart = millis(); 
        }
      } 
      else if(cancelPressed) {
        currentScreen = SAVE_MENU;
      }
    
      break; 

      case LOAD_MENU:
      if(upPressed) {
        selectedSlot--;
        
        if(selectedSlot < 0) {
          selectedSlot = SLOT_COUNT -1;
        }
      }

      else if(downPressed) {
        selectedSlot++;

        if(selectedSlot >= SLOT_COUNT) {
          selectedSlot = 0;
        }
      }
      
      else if(cancelPressed) {
        currentScreen = MAIN_MENU;
      }
      else if(selectPressed) {
        if(hasUnsavedRecording() == false && loadRecording(selectedSlot)) {
          currentScreen = LOAD_SUCCESS; 
          tempScreenStart = millis();
        } else { // if loadRecording fails show error screens otherwirse load confirm
          currentScreen = LOAD_CONFIRM;
        }
      }

      break;

      
      case LOAD_CONFIRM:
      
      if(selectPressed) {
        if(loadRecording(selectedSlot)) {

          // show screen that implicates load success
          currentScreen = LOAD_MENU;
        } // else show error screen
      } 
      else if(cancelPressed) {
        currentScreen = LOAD_MENU;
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
      
        case SAVE_MENU:
            drawMemorySlots("SAVE TRACK", selectedSlot, SLOT_COUNT, slotOccupied);
            break;

        case SAVE_SUCCESS:
            drawSaveSuccess();
            break;

        case SAVE_OVERWRITE:
            drawSaveOverWrite();
            break;

        case LOAD_MENU:
            drawMemorySlots("LOAD", selectedSlot, SLOT_COUNT, slotOccupied);
            break;

        case LOAD_CONFIRM:
            drawLoadConfirm();
            break;

        case LOAD_SUCCESS:
            drawLoadSuccess();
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


void drawSaveSuccess() {

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("SAVE SUCCESS!");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(0, 22);
    display.println("Current project");

    display.setCursor(0, 32);
    display.println("was saved");

    display.setCursor(0, 42);
    display.println("successfully!");
}

void drawSaveOverWrite() {

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("Overwrite");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(0, 22);
    display.println("Overwrite selected");

    display.setCursor(0, 32);
    display.println("project with current?");

    display.setCursor(0, 52);
    display.println("Yes(green) No(red)");
}  

void drawLoadConfirm() {
  
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("LOAD CONFIRM");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(0, 22);
    display.println("Discard changes and");

    display.setCursor(0, 32);
    display.println("load selected?");

    display.setCursor(0, 52);
    display.println("Yes(green) No(red)");
}

void drawLoadSuccess() {

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println("LOAD SUCCESS!");

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    display.setCursor(0, 22);
    display.println("Selected project");

    display.setCursor(0, 32);
    display.println("was loaded");

    display.setCursor(0, 42);
    display.println("successfully!");
}

bool isPlayMenu() {
    return currentScreen == PLAY_MENU;
}

void requestMainMenu() {
    mainMenuRequested = true;
}
