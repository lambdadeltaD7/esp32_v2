#pragma once

#include "HardwareSerial.h"
#include <WiFi.h>
#include "WiFiClient.h"
#include "WiFiServer.h"
#include "WiFiAP.h"
#include "WiFiType.h"
#include <stdint.h>


#define APPLICATION_PORT 81
#define MAX_APP_CLIENTS 4
#define BUFF_CAPACITY  (uint8_t)  64


extern WiFiServer server;
extern WiFiClient clients[];
extern uint8_t clients_status;
extern uint8_t n_active_clients;


uint8_t wifi_init();

void wifi_try_read();

void wifi_try_accept();

inline uint8_t wifi_client_status(uint8_t i)
{
    return clients_status & (1U << i);
}

inline void wifi_client_set_active(uint8_t i)
{
    if ( !wifi_client_status(i) )
    {
        clients_status |= ( 1U << i );
        ++n_active_clients;
    }
}

inline void wifi_client_set_inactive(uint8_t i)
{
    if ( wifi_client_status(i) )
    {
        clients_status  &= ~( 1U << i );
        --n_active_clients;
    }
}
