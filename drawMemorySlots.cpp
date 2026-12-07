#include "Arduino.h"
#include "drawMemorySlots.h"
#include "oled_display.h"


void drawMemorySlots(const char* menuName, int selectedSlot, const byte SLOT_COUNT, const bool slotOccupied[]) {  
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 0);
    display.println(menuName);

    display.drawLine(0, 10, 127, 10, SSD1306_WHITE);

    // Draw memory slots
    for (int i = 0; i < SLOT_COUNT; i++) {

        int x = 2;
        int y = 16 + i * 14;

        int width = 124;
        int height = 12;

        // Highlight selected slot
        if (i == selectedSlot) {
            display.fillRect(x, y, width, height, SSD1306_WHITE);
            display.setTextColor(SSD1306_BLACK);
        } else {
            display.drawRect(x, y, width, height, SSD1306_WHITE);
            display.setTextColor(SSD1306_WHITE);
        }

        display.setCursor(x + 4, y + 2);

        display.print(i + 1);
        display.print(". ");

        if (slotOccupied[i]) {
            display.print("Project ");
            display.print(i + 1);
        } else {
            display.print("Empty");
        }
    }
    display.setTextColor(SSD1306_WHITE);
}
