#ifndef OLED_DISPLAY_H
#define OLED_DISPLAY_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Make the OLED display accessible from other files
extern Adafruit_SSD1306 display;

void initOLED();


#endif
