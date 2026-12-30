#pragma once

#include "Wire.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "HardwareSerial.h"

#define SCK_PIN        (uint8_t)  22
#define SDA_PIN        (uint8_t)  23

#define DISPLAY_WIDTH  (uint8_t)  128
#define DISPLAY_HEIGHT (uint8_t)  64
#define DISPLAY_ADDR   (uint8_t) 0x3C

#define DISPLAY_LOGO_TIME 6000

extern Adafruit_SSD1306 display;


uint8_t display_init();

void display_show_idle(const char* self_ip);

void display_show_connected_user(const char* ip, uint16_t port);
