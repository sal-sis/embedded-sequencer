#ifndef PLAYBACK_H
#define PLAYBACK_H

#include <stdint.h>

void startPlayback();
void stopPlayback();

bool isPlaybackActive();

bool updatePlayback(const int previousNote[], int currentNotes[], uint8_t noteSlots);



#endif