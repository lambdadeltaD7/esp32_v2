#pragma once

#include "HardwareSerial.h"
#include "esp32-hal-gpio.h"
#include "esp32-hal.h"
#include <Arduino.h>
#include <stdint.h>

#define DELAY_TIME_MS  (uint32_t) 1000
#define BAUD_RATE      (uint32_t) 115200

#define LED_GREEN_PIN  (uint8_t)  18
#define LED_RED_PIN    (uint8_t)  19

#define BTN_PIN        (uint8_t)  14

#define INIT_DELAY     (uint32_t) 5000

uint8_t buffer_len = 0;
char buffer[64];
