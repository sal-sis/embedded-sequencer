#include <Oscil.h>
#include <tables/square_no_alias_2048_int8.h>
<<<<<<< HEAD
#include <avr/wdt.h>
=======
>>>>>>> origin/development

#include "sequencer.h"
#include "recording.h"
#include "playback.h"
#include "transport.h"
#include "octave_control.h"
#include "menu.h"

Oscil<SQUARE_NO_ALIAS_2048_NUM_CELLS, MOZZI_AUDIO_RATE> osc1(SQUARE_NO_ALIAS_2048_DATA);
Oscil<SQUARE_NO_ALIAS_2048_NUM_CELLS, MOZZI_AUDIO_RATE> osc2(SQUARE_NO_ALIAS_2048_DATA);
Oscil<SQUARE_NO_ALIAS_2048_NUM_CELLS, MOZZI_AUDIO_RATE> osc3(SQUARE_NO_ALIAS_2048_DATA);
<<<<<<< HEAD

volatile uint8_t masterVolume = 255;
=======
>>>>>>> origin/development

// assign keys: left to right
const byte keyPins[12] = {
  33, 32, 31, 30, 29, 28, 
  27, 26, 25, 24, 23, 22
};

// array to keep track of the active notes
int activeNotes[3] = {-1, -1, -1};

int sequenceNotes[3] = {-1, -1, -1};
<<<<<<< HEAD
=======

>>>>>>> origin/development

// Convert MIDI note to frequency
float midiToFrequency(int midiNote) {
  return 440.0f * powf(
      2.0f,
      (midiNote -69) / 12.0f
      );
}

void setupSequencer() {
  initOctaveControl();

  for(int i = 0; i < 12; i++) {
    pinMode(keyPins[i], INPUT_PULLUP);
  }

  osc1.setFreq(440.0f);
  osc2.setFreq(440.0f);
  osc3.setFreq(440.0f);

  initTransport();

<<<<<<< HEAD
  pinMode(A0, INPUT);

  startMozzi(RECORDING_CONTROL_RATE);

  wdt_enable(WDTO_2S);
}

void updateControl() {
  masterVolume = analogRead(A0) >> 2;

=======
  startMozzi(RECORDING_CONTROL_RATE);
}

void updateControl() {
>>>>>>> origin/development
  updateTransport(isPlayMenu());
  updateOctaveControl(isPlayMenu());

  bool paused = isTransportPaused();

  int MIDI_BASE = 12 * (getOctave() + 1);

  int pressedNotes[3] = {-1, -1, -1};

  //read keyboard when paused or playback is inactive
  if (paused || !updatePlayback(sequenceNotes, pressedNotes, 3)) {
    int noteCount = 0;

    for (int i = 0; i < 12 && noteCount < 3; i++) {
      if (digitalRead(keyPins[i]) == LOW) {
        pressedNotes[noteCount] = MIDI_BASE + i;
        noteCount++;
      }
    }
  }

  //update oscillator frequencies
  if (activeNotes[0] != pressedNotes[0] && pressedNotes[0] != -1) {
    osc1.setFreq(midiToFrequency(pressedNotes[0]));
  }

  if (activeNotes[1] != pressedNotes[1] && pressedNotes[1] != -1) {
    osc2.setFreq(midiToFrequency(pressedNotes[1]));
  }

  if (activeNotes[2] != pressedNotes[2] && pressedNotes[2] != -1) {
    osc3.setFreq(midiToFrequency(pressedNotes[2]));
  }

  //only process recording when not paused
  if (!paused) {
    recordNoteChanges(sequenceNotes, pressedNotes, 3);

    for (int i = 0; i < 3; i++) {
      sequenceNotes[i] = pressedNotes[i];
    }

    updateRecording();
  }

  //always update audible notes
  for (int i = 0; i < 3; i++) {
    activeNotes[i] = pressedNotes[i];
  }
}

AudioOutput updateAudio() {
  int sample = 0;
  int activeCount = 0;

  // Read samples from active oscillators
  if(activeNotes[0] != -1){
    sample += osc1.next();
    activeCount++;
  } else {
    osc1.next();
  } 

  if(activeNotes[1] != -1){
    sample += osc2.next();
    activeCount++;
  } else {
    osc2.next();
  }

  if(activeNotes[2] != -1){
    sample += osc3.next();
    activeCount++;
  } else {
    osc3.next();
  }
  
  // Return silence if no notes are active
  if(activeCount == 0) {
    return MonoOutput::from16Bit(0);
  }

  // Mix all active oscillators together
<<<<<<< HEAD
  int32_t mixedSample = ((int32_t)sample * 128) / activeCount;

  mixedSample = (mixedSample * masterVolume) / 255;

  return MonoOutput::from16Bit((int16_t)mixedSample);
=======
  int mixedSample = ((int32_t)sample * 128) / activeCount;

  return MonoOutput::from16Bit(mixedSample);
>>>>>>> origin/development
}

void runSequencer() {
  audioHook();               // Keep the audio engine running
  wdt_reset();
}
