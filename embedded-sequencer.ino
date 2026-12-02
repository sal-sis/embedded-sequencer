#include "sequencer.h"
#include "oled_display.h"
#include "rgb_lcd.h"

void setup() {
    Serial.begin(115200);
    delay(1000);

    initLCD();
    initOLED();

    setupSequencer();
}

void loop() {
    runSequencer();
}