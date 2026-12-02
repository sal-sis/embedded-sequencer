#include "recording.h"
#include <Arduino.h>


NoteEvent events[MAX_EVENTS]; 

uint16_t eventCount = 0;
uint16_t recordingTick = 0;

unsigned long testStartTime = 0;

bool isRecording = false;

void startRecording() {

    if (isRecording) {
        return;
    }

    //replace previous recorded notes on current track
    eventCount = 0;
    recordingTick = 0;
    isRecording = true;

    // Temporary debugging
    testStartTime = millis();
    Serial.println("Recording started");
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

void stopRecording() {
    isRecording = false;

    //Temporary debugging
    Serial.println("Recording stopped");

    Serial.print("Total ticks: ");
    Serial.println(recordingTick);

    Serial.print("Elapsed milliseconds: ");
    Serial.println(millis() - testStartTime);

}

static bool containsNote(const int notes[], uint8_t noteSlots, int midiNote) {
    for (uint8_t i = 0; i < noteSlots; i++) {
        if (notes[i] == midiNote) {
            return true;
        }
    }

    return false;
}

static void addNoteEvent(uint8_t midiNote, bool noteOn) {
    if (!isRecording || eventCount >= MAX_EVENTS) {
        return;
    }

    events[eventCount].tick = recordingTick;
    events[eventCount].noteState = midiNote | (noteOn ? 0x80 : 0x00);
    eventCount++;

    //automatically stop recording when memory full on one track
    if (eventCount >= MAX_EVENTS) {
        stopRecording();
    }

}
