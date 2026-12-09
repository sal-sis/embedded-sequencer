#include "transport.h"
#include "recording.h"
#include "playback.h"
#include "menu.h"
#include <Arduino.h>
#include <util/atomic.h>

const uint8_t RECORD_BUTTON_PIN = 2;
const uint8_t PLAY_BUTTON_PIN = 3;
const uint8_t YELLOW_BUTTON_PIN = 4;


//timing
const unsigned long DEBOUNCE_DELAY = 30;
const unsigned long BLINK_INTERVAL = 250;

//transport states
static bool recordArmed = false;
static bool paused = false;
static bool waitingForRelease = true;
static bool atBeginning = false;

struct Button {
    uint8_t pin;
    volatile bool changed;
    bool stableState;
    bool debouncing;
    unsigned long lastChange;
};

static Button recordButton = {
    RECORD_BUTTON_PIN, false, HIGH, false, 0
};

static Button playButton = {
    PLAY_BUTTON_PIN, false, HIGH, false, 0
};

static Button yellowButton = {
    YELLOW_BUTTON_PIN, false, HIGH, false, 0
};

static void recordISR() {
    recordButton.changed = true;
}

static void playISR() {
    playButton.changed = true;
}

void initTransport() {
    //record and play buttons
    DDRE &= ~((1 << PE4) | (1 << PE5));
    PORTE |= (1 << PE4) | (1 << PE5);
    //yellow button
    DDRG &= ~(1 << PG5);
    PORTG |= (1 << PG5);

    //red and green leds off in start
    PORTG &= ~((1 << PG1) | (1 << PG0));
    DDRG |= (1 << PG1) | (1 << PG0);
    //yellow
    PORTL &= ~(1 << PL7);
    DDRL |= (1 << PL7);

    //register external interrupts
    attachInterrupt(digitalPinToInterrupt(RECORD_BUTTON_PIN), recordISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(PLAY_BUTTON_PIN), playISR, CHANGE);

    //check initial button states
    recordButton.changed = true;
    playButton.changed = true;
    yellowButton.changed = true;
}

static bool readButton(uint8_t pin) {
    switch (pin) {
        case RECORD_BUTTON_PIN:
            return (PINE & (1 << PE4)) != 0;

        case PLAY_BUTTON_PIN:
            return (PINE & (1 << PE5)) != 0;

        case YELLOW_BUTTON_PIN:
            return (PING & (1 << PG5)) != 0;
    }

    return HIGH;
}

//debounced button press
static bool buttonPressed(Button &button) {
    unsigned long now = millis();

    bool changed;
    bool reading = HIGH;

    //safely prevent interrupt occuring between reading and clearing the flag
    ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
        changed = button.changed;
        button.changed = false;

        if (!changed && button.debouncing && now - button.lastChange >= DEBOUNCE_DELAY) {
            reading = readButton(button.pin);
        }
    }

    //start or restart debouncing after an interrupt
    if (changed) {
        button.lastChange = now;
        button.debouncing = true;
        return false;
    }

   //wait for the signal to stabilize
    if (!button.debouncing || now - button.lastChange < DEBOUNCE_DELAY) {
        return false;
    }

    button.debouncing = false;

    //accept the new stable state
    if (reading != button.stableState) {
        button.stableState = reading;

        return reading == LOW;
    }

  return false;
}

static bool yellowButtonPressed() {
    static bool lastReading = HIGH;

    bool reading = (PING & (1 << PG5)) != 0;

    if (reading != lastReading) {
        yellowButton.changed = true;
        lastReading = reading;
    }

    return buttonPressed(yellowButton);
}

static void handleRecordButton() {
    if (isRecordingActive()) {
        stopRecording();

        recordArmed = false;
        paused = false;
    }
    else if (!isPlaybackActive() || paused) {

        //stop previous playback session if paused
        if (isPlaybackActive()) {
            stopPlayback();
        }

        recordArmed = !recordArmed;

        atBeginning = false;
        paused = false;
    }
}



static void handlePlayButton() {
    atBeginning = false;

    if (isRecordingActive() || isPlaybackActive()) {
        paused = !paused;
    }

    else if (recordArmed) {
        startRecording();
        recordArmed = false;
        paused = false;
    }

    else {
        startPlayback();
        paused = false;
    }  
}

static void handleYellowButton() {
    //second press: return to main menu
    if (atBeginning) {
        atBeginning = false;

        requestMainMenu();
        return;
    }

    //finalize recording if active
    if (isRecordingActive()) {
        stopRecording();
    }

    //stop playback and reset position
    stopPlayback();

    recordArmed = false;
    paused = true;
    atBeginning = true;
}

static void updateTransportLEDs() {
    bool recording = isRecordingActive();
    bool playing = isPlaybackActive();

    bool red;

    if (recording && !paused) {
        red = (millis() / BLINK_INTERVAL) % 2 == 0;
    }
    else {
        red = recordArmed || recording;
    }

    bool green = (recording || playing) && !paused;

    //red led
    if (red) {
        PORTG |= (1 << PG1);
    }
    else {
        PORTG &= ~(1 << PG1);
    }

    //green led
    if (green) {
        PORTG |= (1 << PG0);
    }
    else {
        PORTG &= ~(1 << PG0);
    }

    //yellow led
    if (atBeginning) {
        PORTL |= (1 << PL7);
    }
    else {
        PORTL &= ~(1 << PL7);
    }
}

void updateTransport(bool enabled) {
    bool recordPressed = buttonPressed(recordButton);
    bool playPressed = buttonPressed(playButton);
    bool yellowPressed = yellowButtonPressed();

    //disable transport outside the play menu
    if (!enabled) {
        waitingForRelease = true;

        if (isRecordingActive()) {
            stopRecording();
        }

        if (isPlaybackActive()) {
            stopPlayback();
        }

        recordArmed = false;
        paused = false;
        atBeginning = false;

        updateTransportLEDs();
        return;
    }

    //wait for buttons to be released after entering the play menu
    if (waitingForRelease) {
        if (recordButton.stableState == HIGH &&
            playButton.stableState == HIGH &&
            yellowButton.stableState == HIGH &&
            !recordButton.debouncing &&
            !playButton.debouncing &&
            !yellowButton.debouncing &&
            !recordButton.changed &&
            !playButton.changed &&
            !yellowButton.changed) {

            waitingForRelease = false;
        }

        updateTransportLEDs();
        return;
    }

    if (yellowPressed) {
        handleYellowButton();

        updateTransportLEDs();
        return;
    }

    //handle button events
    if (recordPressed) {
        handleRecordButton();
    }

    if (playPressed) {
        handlePlayButton();
    }

    updateTransportLEDs();
}

bool isTransportPaused() {
    return paused;
}


