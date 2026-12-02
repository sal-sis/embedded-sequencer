#include "sequencer.h"
#include "oled_display.h"
#include "menu.h"
#include "rgb_lcd.h"


void setup() {
  initLCD();
  initOLED();
  initMenu();
  setupSequencer();
}


void loop() {
  updateMenu();
  runSequencer();
}
