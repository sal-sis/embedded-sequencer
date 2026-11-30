#include <Arduino.h>
#include "octave_control.h"
#include "oled_display.h"

// Button pins
const byte OCTAVE_UP_PIN = 34;
const byte OCTAVE_DOWN_PIN = 35;

// Octave min and max
const int MIN_OCTAVE = 2;
const int MAX_OCTAVE = 6;

// Current octave
int currentOctave = 4;

const unsigned long DEBOUNCE_DELAY = 30;

bool lastUpReading = HIGH;
bool lastDownReading = HIGH;

bool upState = HIGH;
bool downState = HIGH;

unsigned long lastUpChange = 0;
unsigned long lastDownChange = 0;

// Initialize buttons
void initOctaveControl() {
  pinMode(OCTAVE_DOWN_PIN, INPUT_PULLUP);
  pinMode(OCTAVE_UP_PIN, INPUT_PULLUP);
}

// Check button states and update octave
void updateOctaveControl() {
  bool upReading = digitalRead(OCTAVE_UP_PIN);
  bool downReading = digitalRead(OCTAVE_DOWN_PIN);

  // Check octae up button
  if(upReading != lastUpReading) {
    lastUpChange = millis();
  }

  if(millis() - lastUpChange > DEBOUNCE_DELAY) {
    if(upReading != upState) {
      upState = upReading;

      if(upState == LOW && currentOctave < MAX_OCTAVE) {
        currentOctave++;
        updateOLED(currentOctave, "");
      }
    }
  }

  lastUpReading = upReading;

  // Check octave down button
  if(downReading != lastDownReading) {
      lastDownChange = millis();
  }

  if(millis() - lastDownChange > DEBOUNCE_DELAY) {
      if(downReading != downState) {
          downState = downReading;

          if(downState == LOW && currentOctave > MIN_OCTAVE) {
              currentOctave--;
              updateOLED(currentOctave, "");
          }
      }
  }

  lastDownReading = downReading;
}


int getOctave() {
  return currentOctave;
}

