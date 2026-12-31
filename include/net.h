#pragma once

#include "HardwareSerial.h"
#include <WiFi.h>
#include "WiFiClient.h"
#include "WiFiServer.h"
#include "WiFiAP.h"
#include "WiFiType.h"
#include <stdint.h>


#define APPLICATION_PORT  81
#define MAX_APP_CLIENTS   4
#define MAX_NICKNAME_LEN  15
#define BUFF_CAPACITY     64


uint8_t wifi_init();

void wifi_handle_read();

void wifi_handle_clients_statuses();

