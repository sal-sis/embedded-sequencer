#ifndef RECORDING_H
#define RECORDING_H

#include <stdint.h>

const uint16_t MAX_EVENTS = 452; //maximum amount of events on one track

struct NoteEvent {
    uint16_t tick;
    uint8_t noteState;
};

void startRecording();
void stopRecording();

#endif
