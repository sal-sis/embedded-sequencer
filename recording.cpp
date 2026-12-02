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
