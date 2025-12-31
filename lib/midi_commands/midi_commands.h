#pragma once

#include <Arduino.h>
#include "FreeRTOS.h"
#include "USB.h"
#include "esp32-hal-tinyusb.h"
#include "../../src/config.h"

void sendMIDINoteOn(byte note, byte velocity);
void sendMIDINoteOff(byte note);