#pragma once

#include <HardwareSerial.h>
#include <esp32-hal-gpio.h>
#include <esp32-hal.h>
#include <Arduino.h>
#include <stdint.h>

#define DELAY_TIME_MS (uint32_t) 200
#define BAUD_RATE     (uint32_t) 115200


#define BTN_BROADCAST_PIN  (uint8_t)  13
#define BTN_DISCONNECT_PIN (uint8_t)  14
#define BTN_DISPLAY1_PIN   (uint8_t)  18
#define BTN_DISPLAY2_PIN   (uint8_t)  19

#define LED_R_PIN (uint8_t) 4
#define LED_G_PIN (uint8_t) 32
#define LED_B_PIN (uint8_t) 33

#define INIT_DELAY (uint32_t) 5000

