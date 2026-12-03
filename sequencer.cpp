#include <Oscil.h>
#include <tables/square_no_alias_2048_int8.h>

#include "sequencer.h"
#include "recording.h"
#include "playback.h"
#include "octave_control.h"
#include "menu.h"

Oscil<SQUARE_NO_ALIAS_2048_NUM_CELLS, MOZZI_AUDIO_RATE> osc1(SQUARE_NO_ALIAS_2048_DATA);
Oscil<SQUARE_NO_ALIAS_2048_NUM_CELLS, MOZZI_AUDIO_RATE> osc2(SQUARE_NO_ALIAS_2048_DATA);
Oscil<SQUARE_NO_ALIAS_2048_NUM_CELLS, MOZZI_AUDIO_RATE> osc3(SQUARE_NO_ALIAS_2048_DATA);

// assign keys: left to right
const byte keyPins[12] = {
  33, 32, 31, 30, 29, 28, 
  27, 26, 25, 24, 23, 22
};

// array to keep track of the active notes
int activeNotes[3] = {-1, -1, -1};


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

  startMozzi(RECORDING_CONTROL_RATE);
  startRecording();
}

void updateControl() {
  updateOctaveControl(isPlayMenu());

  int MIDI_BASE = 12 * (getOctave() + 1);

  int pressedNotes[3] = {-1, -1, -1};


  //read keyboard when playback is inactive
  if (!updatePlayback(activeNotes, pressedNotes, 3)) {
    int noteCount = 0;

    for (int i = 0; i < 12; i++) {
      if (digitalRead(keyPins[i]) == LOW && noteCount < 3) {
        pressedNotes[noteCount] = MIDI_BASE + i;
        noteCount++;
      }
    } 
  }

  // Update oscillator frequencies when note changes
  if(activeNotes[0] != pressedNotes[0] && pressedNotes[0] != -1) {
    osc1.setFreq(midiToFrequency(pressedNotes[0]));
  }

  if(activeNotes[1] != pressedNotes[1] && pressedNotes[1] != -1) {
    osc2.setFreq(midiToFrequency(pressedNotes[1]));
  }

  if(activeNotes[2] != pressedNotes[2] && pressedNotes[2] != -1) {
    osc3.setFreq(midiToFrequency(pressedNotes[2]));
  }


  //remember recording state
  bool wasRecording = isRecordingActive();

  recordNoteChanges(activeNotes, pressedNotes, 3);

  // Save the currently active note
  for(int i = 0; i < 3; i++) {
    activeNotes[i] = pressedNotes[i];
  }

  updateRecording(); //update recording tick

  //temporary automativ playback test
  if (wasRecording && !isRecordingActive()) {
    startPlayback();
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
  int mixedSample = ((int32_t)sample * 128) / activeCount;

  return MonoOutput::from16Bit(mixedSample);
}

void runSequencer() {
  audioHook();               // Keep the audio engine running
}
