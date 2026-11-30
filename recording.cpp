#include "recording.h"


NoteEvent events[MAX_EVENTS]; 

uint16_t eventCount = 0;
uint16_t recordingTick = 0;

bool isRecording = false;

void startRecording() {

    if (isRecording) {
        return;
    }

    //replace previous recorded notes on current track
    eventCount = 0;
    recordingTick = 0;
    isRecording = true;
}

void stopRecording() {
    isRecording = false;
}

void updateRecording() {
    if (!isRecording) {
        return;
    }

    recordingTick++;

    if (recordingTick >= MAX_RECORDING_TICKS) {
        stopRecording();
    }
}

