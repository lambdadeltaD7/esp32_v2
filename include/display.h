#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCK_PIN        (uint8_t)  22
#define SDA_PIN        (uint8_t)  23

#define DISPLAY_WIDTH  (uint8_t)  128
#define DISPLAY_HEIGHT (uint8_t)  64
#define DISPLAY_ADDR   (uint8_t) 0x3C

extern Adafruit_SSD1306 display;

inline void display_show_idle(const char* self_ip);

inline void display_show_connected_user(const char* ip, uint16_t port);
