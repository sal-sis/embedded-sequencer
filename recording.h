#ifndef RECORDING_H
#define RECORDING_H

#include <stdint.h>

const uint16_t MAX_EVENTS = 452; //maximum amount of events on one track
const uint16_t CONTROL_RATE = 128; //mozzi control rate
const uint16_t  MAX_RECORDING_TICKS = CONTROL_RATE * MAX_RECORDING_SECONDS;

struct NoteEvent {
    uint16_t tick;
    uint8_t noteState;
};

void startRecording();
void stopRecording();
void updateRecording();

#endif
