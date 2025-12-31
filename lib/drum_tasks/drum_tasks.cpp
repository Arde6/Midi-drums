#include <Arduino.h>
#include "FreeRTOS.h"
#include "USB.h"
#include "esp32-hal-tinyusb.h"
#include "../../src/config.h"
#include "midi_commands.h"
#include "drum_tasks.h"

#define NUM_DRUMS 6 // max number of drums is 9, but rn only 6 used

const int drumPins[NUM_DRUMS] = {DRUM1, DRUM2, DRUM3, DRUM4, DRUM5, DRUM6};
const byte drumNotes[NUM_DRUMS] = {DRUM1_NOTE, DRUM2_NOTE, DRUM3_NOTE, DRUM4_NOTE, DRUM5_NOTE, DRUM6_NOTE};
const int drumThresholds[NUM_DRUMS] = {DRUM1_THRESHOLD, DRUM2_THRESHOLD, DRUM3_THRESHOLD, DRUM4_THRESHOLD, DRUM5_THRESHOLD, DRUM6_THRESHOLD};

uint16_t history[NUM_DRUMS][3] = {0};
unsigned long lastHitTime[NUM_DRUMS] = {0};

void drum_task(void *pvParameters) {
    while (1) {
        for (int i = 0; i < NUM_DRUMS; i++) {
            if (i != 2) {
                int val = analogRead(drumPins[i]);
                history[i][2] = history[i][1];
                history[i][1] = history[i][0];
                history[i][0] = val;

                unsigned long currentTime = xTaskGetTickCount();
                if (currentTime - lastHitTime[i] > pdMS_TO_TICKS(50)) {
                    if (history[i][1] > history[i][0] && history[i][1] > history[i][2] && history[i][1] > drumThresholds[i]) {
                        int scaled = (history[i][1] * 127) / 4095;
                        if (i == 5) {
                            if (scaled == 0) scaled=2;
                            scaled = scaled * 10;
                            if (scaled > 127) scaled = 127;
                        }
                        Serial.printf("Drum %d: %d\n", i+1, scaled);
                        sendMIDINoteOn(drumNotes[i], scaled);
                        vTaskDelay(10);
                        sendMIDINoteOff(drumNotes[i]);
                        lastHitTime[i] = currentTime;
                    }
                }
                vTaskDelay(1);
            }
        }
    } 
}