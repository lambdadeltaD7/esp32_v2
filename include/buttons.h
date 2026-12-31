#pragma once

#include "globals.h"
#include "net.h"
#include "display.h"

#include <HardwareSerial.h>


void handle_btn_display1();

void handle_btn_display2();

void handle_btn_broadcast();

void handle_btn_disconnect();

void handle_buttons();

void buttons_init();
