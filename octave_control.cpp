#include <Arduino.h>
#include "octave_control.h"

// Octave min and max
const int MIN_OCTAVE = 2;
const int MAX_OCTAVE = 6;

// Current octave
int currentOctave = 4;

const unsigned long DEBOUNCE_DELAY = 50;

bool lastUpReading = HIGH;
bool lastDownReading = HIGH;

bool upState = HIGH;
bool downState = HIGH;

unsigned long lastUpChange = 0;
unsigned long lastDownChange = 0;

// Initialize buttons
void initOctaveControl() {
  DDRB &= ~((1 << PB3) | (1 << PB2));
  PORTB |= (1 << PB3) | (1 << PB2);
}

// Check button states and update octave
void updateOctaveControl(bool enabled) {
  bool upReading = (PINB & (1 << PB3)) != 0;
  bool downReading = (PINB & (1 << PB2)) != 0;

  // Check octave up button
  if(upReading != lastUpReading) {
    lastUpChange = millis();
  }

  if(millis() - lastUpChange > DEBOUNCE_DELAY) {
    if(upReading != upState) {
      upState = upReading;

      if(enabled && upState == LOW && currentOctave < MAX_OCTAVE) {
        currentOctave++;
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

          if(enabled && downState == LOW && currentOctave > MIN_OCTAVE) {
              currentOctave--;
          }
      }
  }

  lastDownReading = downReading;
}


int getOctave() {
  return currentOctave;
}

