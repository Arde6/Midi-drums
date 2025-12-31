#include <Arduino.h>
#include "FreeRTOS.h"
#include "USB.h"
#include "esp32-hal-tinyusb.h"
#include "config.h"
#include "midi_commands.h"
#include "drum_tasks.h"

void setup() {
    Serial.begin(115200); // For debugging
    Serial1.begin(31250, SERIAL_8N1, -1, MIDI_OUT_PIN); // MIDI baud rate: 31250
    USB.begin();
    analogSetAttenuation(ADC_11db);
    xTaskCreatePinnedToCore(drum_task, "drum_task", 4096, NULL, 1, NULL, 0);
}

void loop() {
	
}