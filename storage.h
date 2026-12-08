#ifndef STORAGE_H
#define STORAGE_H

#include <stdint.h>

bool saveRecording(uint8_t slot);
bool loadRecording(uint8_t slot);
bool isSlotUsed(uint8_t slot);

#endif 

