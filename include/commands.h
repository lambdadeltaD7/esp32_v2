#pragma once

#include "net.h"
#include "globals.h"

#include <stdint.h>
#include <WiFiClient.h>


uint8_t wifi_handle_broadcast_cmd(const char *cmd, uint8_t len, const char* nickname);

// t=hh:mm:ss   (len=10)
uint8_t wifi_handle_time_cmd(const char *cmd, uint8_t len, WiFiClient& client);


void wifi_show_help(WiFiClient& client);

void wifi_handle_command(
    const char *cmd, uint8_t len,
    WiFiClient& client, const char *nickname
);
