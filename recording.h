#ifndef RECORDING_H
#define RECORDING_H

#include <stdint.h>

const uint16_t MAX_EVENTS = 150;
const uint16_t RECORDING_CONTROL_RATE = 128;
const uint16_t MAX_RECORDING_SECONDS = 10;

const uint16_t MAX_RECORDING_TICKS =
    RECORDING_CONTROL_RATE * MAX_RECORDING_SECONDS;

struct NoteEvent {
    uint16_t tick;
    uint8_t noteState;
};

void startRecording();
void stopRecording();
void updateRecording();
void recordNoteChanges(const int previousNotes[], const int currentNotes[], uint8_t noteSlots);

const NoteEvent* getRecordedEvents();
uint16_t getEventCount();
uint16_t getRecordingDuration();
bool isRecordingActive();
bool hasUnsavedRecording();
bool markRecordingSaved();

bool restoreRecording(const NoteEvent loadedEvents[], uint16_t count, uint16_t duration);

#endif
