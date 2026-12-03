#include "playback.h"
#include "recording.h"

#include <Arduino.h>

static uint16_t playbackTick = 0;
static uint16_t playbackIndex = 0;
static bool isPlaying = false;

void startPlayback() {
  if (isRecordingActive() || isPlaying || getEventCount() == 0) {
    return;
  }

  playbackTick = 0;
  playbackIndex = 0;
  isPlaying = true;
}

void stopPlayback() {
  isPlaying = false;
}

bool isPlaybackActive() {
  return isPlaying;
}

bool updatePlayback(const int previousNotes[], int currentNotes[], uint8_t noteSlots) {
  if (!isPlaying) {
    return false;
  }

  //stop at the end of the recording
  if (playbackTick >= getRecordingDuration()) {
    for (uint8_t i = 0; i < noteSlots; i++) {
      currentNotes[i] = -1;
    }

    stopPlayback();
    return true;
  }

  //access recorded events
  const NoteEvent* events = getRecordedEvents();
  uint16_t eventCount = getEventCount();

  //preserve previously sounding notes
  for (uint8_t i = 0; i < noteSlots; i++) {
    currentNotes[i] =
      playbackTick == 0 ? -1 : previousNotes[i];
  }

  //process events scheduled for this tick
  while (playbackIndex < eventCount && events[playbackIndex].tick <= playbackTick) {
    uint8_t midiNote = events[playbackIndex].noteState & 0x7F;

    bool noteOn = (events[playbackIndex].noteState & 0x80) != 0;

    if (noteOn) {

      //find a free oscillator
      for (uint8_t i = 0; i < noteSlots; i++) {
        if (currentNotes[i] == -1) {
          currentNotes[i] = midiNote;
          break;
        }
      }
    }

    else {
      //release the note
      for (uint8_t i = 0; i < noteSlots; i++) {
        if (currentNotes[i] == midiNote) {
          currentNotes[i] = -1;
          break;
        }
      }
    }

    playbackIndex++;
  }

  playbackTick++;

  return true;
}