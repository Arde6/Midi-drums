#pragma once

#include <Arduino.h>
#include "FreeRTOS.h"
#include "USB.h"
#include "esp32-hal-tinyusb.h"
#include "../../src/config.h"
#include "midi_commands.h"

void drum_task(void *pvParameters);