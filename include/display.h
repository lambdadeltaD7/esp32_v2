#pragma once

#include "net.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <HardwareSerial.h>
#include <esp32-hal.h>
#include <stdint.h>

#define DISPLAY1_SCK_PIN        (uint8_t)  22
#define DISPLAY1_SDA_PIN        (uint8_t)  23
#define DISPLAY1_ADDR           (uint8_t) 0x3C

#define DISPLAY2_SCK_PIN        (uint8_t)  25
#define DISPLAY2_SDA_PIN        (uint8_t)  26
#define DISPLAY2_ADDR           (uint8_t) 0x3C

#define DISPLAY_WIDTH  (uint8_t)  128
#define DISPLAY_HEIGHT (uint8_t)  64

#define DISPLAY_LOGO_TIME 5000


enum class DisplayStatsState
{
    SHOW_UPTIME,
    SHOW_TIME
};

enum class DisplayMsgState
{
    SHOW_ADDR,
    SHOW_NICKNAME
};

extern DisplayStatsState stats_display_state;
extern DisplayMsgState msg_display_state;

extern TwoWire I2C_1;
extern TwoWire I2C_2;


uint8_t display_init();

void display_render_stats(DisplayStatsState state);
void display_render_msg(DisplayMsgState state);

// void display_show_idle(const char* self_ip);

// void display_show_connected_user(const char* ip, uint16_t port);
