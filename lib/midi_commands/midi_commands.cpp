#include <Arduino.h>
#include "FreeRTOS.h"
#include "USB.h"
#include "esp32-hal-tinyusb.h"
#include "../../src/config.h"
#include "midi_commands.h"

void sendMIDINoteOn(byte note, byte velocity) {
    Serial1.write(NOTE_ON_CMD);
    Serial1.write(note);
    Serial1.write(velocity);
}

void sendMIDINoteOff(byte note) {
    Serial1.write(NOTE_OFF_CMD);
    Serial1.write(note);
    Serial1.write(0x00);
}