#include "recording.h"
#include <Arduino.h>


NoteEvent events[MAX_EVENTS]; 

uint16_t eventCount = 0;
uint16_t recordingTick = 0;

bool isRecording = false;
bool hasUnsavedChanges = false;


void startRecording() {
    if (isRecording) {
        return;
    }

    //replace previous recorded notes on current track
    eventCount = 0;
    recordingTick = 0;
    isRecording = true;

    hasUnsavedChanges = true;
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
    /*
    //Temporary debugging
    Serial.println("Recording stopped");

    Serial.print("Total ticks: ");
    Serial.println(recordingTick);

    Serial.print("Total events: ");
    Serial.println(eventCount);

    // Print recorded events
    for (uint16_t i = 0; i < eventCount; i++) {
        uint8_t midiNote = events[i].noteState & 0x7F;
        bool noteOn = (events[i].noteState & 0x80) != 0;

        Serial.print("Event: ");
        Serial.print(i);

        Serial.print(" | Tick: ");
        Serial.print(events[i].tick);

        Serial.print(" | MIDI: ");
        Serial.print(midiNote);

        Serial.print(" | ");
        Serial.println(noteOn ? "ON" : "OFF");
    }*/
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

    hasUnsavedChanges = true;

    //automatically stop recording when memory full on one track
    if (eventCount >= MAX_EVENTS) {
        recordingTick++;
        stopRecording();
    }

}

void recordNoteChanges(const int previousNotes[], const int currentNotes[], uint8_t noteSlots) {
   
    if (!isRecording) {
        return;
    }

    //detect released notes (note OFF)
    if (recordingTick != 0) {
        for (uint8_t i = 0; i < noteSlots; i++) {
            int note = previousNotes[i];

            if (note != -1 && !containsNote(currentNotes, noteSlots, note)) {
                addNoteEvent(note, false);
            }
        }
    }

    //detect new notes (Note ON)
    for (uint8_t i = 0; i < noteSlots; i++) {
        int note = currentNotes[i];

        if (note != -1 && (recordingTick == 0 ||
            !containsNote(previousNotes, noteSlots, note))) {

            addNoteEvent(note, true);
        }
    }
}

const NoteEvent* getRecordedEvents() {
    return events;
}

uint16_t getEventCount() {
    return eventCount;
}

uint16_t getRecordingDuration() {
    return recordingTick;
}

bool isRecordingActive() {
    return isRecording;
}

bool hasUnsavedRecording() {
  return hasUnsavedChanges;
}

bool markRecordingSaved() {
  hasUnsavedChanges = false;
}

bool restoreRecording(const NoteEvent loadedEvents[], uint16_t count, uint16_t duration) {
    if (isRecording || loadedEvents == nullptr || count == 0 || count > MAX_EVENTS || duration == 0 || duration > MAX_RECORDING_TICKS) {
        return false;
    }

    //restore events into the recording buffer
    for (uint16_t i = 0; i < count; i++) {
        events[i] = loadedEvents[i];
    }

    eventCount = count;
    recordingTick = duration;

    return true;
}
