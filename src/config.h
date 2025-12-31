#pragma once

#include <Arduino.h>
#include "FreeRTOS.h"
#include "USB.h"
#include "esp32-hal-tinyusb.h"

static const char *TAG = "usbdmidi";

// MIDI defines
#define MIDI_CHANNEL 0x00 // Channel 1 (0x90 = Note On, Channel 1)
#define NOTE_ON_CMD  0x90 | MIDI_CHANNEL
#define NOTE_OFF_CMD 0x80 | MIDI_CHANNEL

// MIDI Out pin (TX)
#define MIDI_OUT_PIN 17

// Drum pins
#define DRUM1 1
#define DRUM2 2
#define DRUM3 3
#define DRUM4 4
#define DRUM5 5
#define DRUM6 6

// Drum notes
#define DRUM1_NOTE 70
#define DRUM2_NOTE 71
#define DRUM3_NOTE 72
#define DRUM4_NOTE 73
#define DRUM5_NOTE 74
#define DRUM6_NOTE 75

// Drum tresholds
#define DRUM1_THRESHOLD 500     
#define DRUM2_THRESHOLD 500
#define DRUM3_THRESHOLD 500
#define DRUM4_THRESHOLD 500
#define DRUM5_THRESHOLD 500
#define DRUM6_THRESHOLD 10