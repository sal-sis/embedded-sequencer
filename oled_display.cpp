#include <Arduino.h>
#include <Wire.h>
#include "oled_display.h"

// Create the OLED display object
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Initialize the OLED display
void initOLED() {
    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);

    display.clearDisplay();
    display.display();
}

