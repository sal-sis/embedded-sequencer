#include "storage.h"
#include "recording.h"
#include "playback.h"
#include <EEPROM.h>

const uint8_t SLOT_COUNT = 3;
const uint8_t TRACKS_PER_SLOT = 3;

const uint16_t TRACK_SIZE = 4 + MAX_EVENTS * sizeof(NoteEvent);
const uint16_t SLOT_SIZE = TRACK_SIZE * TRACKS_PER_SLOT;

const uint16_t METADATA_ADDRESS = SLOT_SIZE * SLOT_COUNT;

const uint8_t VALID_SLOT = 0xA5;

static_assert(sizeof(NoteEvent) == 3, "Unexpected event size");
static_assert(METADATA_ADDRESS + SLOT_COUNT <= 4096, "EEPROM capacity exceeded");

//calculate slot's starting address
static uint16_t getSlotAddress(uint8_t slot) {
  return slot * SLOT_SIZE;
}


bool isSlotUsed(uint8_t slot) {
  if (slot >= SLOT_COUNT) {
    return false;
  }

  return EEPROM.read(METADATA_ADDRESS + slot) == VALID_SLOT;
}

bool saveRecording(uint8_t slot) {
  if (slot >= SLOT_COUNT || isRecordingActive() || isPlaybackActive()) {
    return false;
  }

  uint16_t count = getEventCount();
  uint16_t duration = getRecordingDuration();

  if (count == 0 || count > MAX_EVENTS || duration == 0 || duration > MAX_RECORDING_TICKS) {
    return false;
  }

  const NoteEvent* events = getRecordedEvents();

  uint16_t address = getSlotAddress(slot);

  //mark slot invalid while writing
  EEPROM.update(METADATA_ADDRESS + slot, 0);

  //save metadata
  EEPROM.put(address, count);
  address += sizeof(count);

  EEPROM.put(address, duration);
  address += sizeof(duration);

  //save recorded midi events
  for (uint16_t i = 0; i < count; i++) {
    EEPROM.put(address, events[i]);
    address += sizeof(NoteEvent);
  }

  //mark slot as successfully saved
  EEPROM.update(METADATA_ADDRESS + slot, VALID_SLOT);

  markRecordingSaved();

  return true;
}

bool loadRecording(uint8_t slot) {
  if (slot >= SLOT_COUNT || isRecordingActive() || isPlaybackActive() || !isSlotUsed(slot)) {
    return false;
  }

  uint16_t address = getSlotAddress(slot);
  uint16_t count;
  uint16_t duration;

  //load metadata
  EEPROM.get(address, count);
  address += sizeof(count);

  EEPROM.get(address, duration);
  address += sizeof(duration);

  //validate metadata
  if (count == 0 || count > MAX_EVENTS || duration == 0 || duration > MAX_RECORDING_TICKS) {
    return false;
  }

  //temporary buffer for loaded events
  NoteEvent loadedEvents[MAX_EVENTS];

  //load recorded midi events
  for (uint16_t i = 0; i < count; i++) {
    EEPROM.get(address, loadedEvents[i]);
    address += sizeof(NoteEvent);

    //validate event timing
    if (loadedEvents[i].tick >= duration) {
      return false;
    }

    //events must be in exact order
    if (i > 0 && loadedEvents[i].tick < loadedEvents[i - 1].tick) {
      return false;
    }
  }
  
  markRecordingSaved();

  return restoreRecording(loadedEvents, count, duration);
}
