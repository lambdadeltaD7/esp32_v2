#pragma once

#include "commands.h"
#include "globals.h"

#include <HardwareSerial.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiServer.h>
#include <WiFiAP.h>
#include <WiFiType.h>
#include <stdint.h>
#include <esp32-hal.h>


#define nicknames(i) &_nicknames[ i *  ( MAX_NICKNAME_LEN + 1 ) ]
#define APPLICATION_PORT  81
#define MAX_APP_CLIENTS   4
#define MAX_NICKNAME_LEN  15
#define BUFF_CAPACITY     64

extern WiFiServer server;
extern const char* ssid;
extern const char* password;
extern uint8_t n_active_clients;
extern char broadcast_msg[];

// in seconds from day start, provided by user
extern uint32_t curr_time;
// amount of seconds passed from the board start
// to the moment when time was initialized
extern uint32_t board_time_init_moment;

extern char _nicknames[];
extern uint8_t last_msg_by_ix;
extern char buffer[];
extern WiFiClient clients[];

uint8_t wifi_init();

void wifi_handle_read();

void wifi_handle_clients_statuses();

void wifi_broadcast(const char* msg, const char* sender);

void wifi_disconnect_all();
