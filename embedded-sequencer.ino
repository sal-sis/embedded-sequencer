#include "sequencer.h"
#include "oled_display.h"
#include "menu.h"
#include "rgb_lcd.h"
#include "transport.h"

void setup() {
  Serial.begin(115200);
  
  initLCD();
  initOLED();
  initMenu();
  setupSequencer();
}


void loop() {
  updateMenu();
  runSequencer();
}
