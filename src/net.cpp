#include "net.h"
#include "WiFiClient.h"
#include "globals.h"


WiFiClient clients[MAX_APP_CLIENTS];
uint8_t n_active_clients = 0;
uint8_t clients_status = 0;
WiFiServer server(APPLICATION_PORT);

const char* ssid = "esp32";
const char* password = "bernkastel";

uint8_t buffer_len = 0;
char buffer[BUFF_CAPACITY];

uint8_t wifi_init()
{
    if (!WiFi.softAP(ssid, password, 1, 0, 2) )
    {
        return 1;
    }

    server.begin();

    return 0;
}


void print_client(const WiFiClient& client)
{
    Serial.println("Client");
    Serial.print("IP: ");
    Serial.println(client.remoteIP());
    Serial.print("Port: ");
    Serial.println(client.remotePort());
}


void wifi_try_accept()
{
    // handle all disconnected clients
    for (uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
    {
        if ( wifi_client_status(i) && !clients[i].connected() )
        {
            print_client(clients[i]);
            Serial.println("[ DISCONNECTED ]");
            wifi_client_set_inactive(i);
        }
    }

    if ( n_active_clients < MAX_APP_CLIENTS )
    {
        for(uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
        {
            if ( !wifi_client_status(i) )
            {
                clients[i] = server.accept();
                if ( clients[i].connected() )
                {
                    print_client(clients[i]);
                    Serial.println("[ CONNECTED ]");
                    wifi_client_set_active(i);
                }
                break;
            }
        }
    }
    else
    {
        WiFiClient victim = server.accept();
        if ( victim )
        {
            print_client(victim);
            Serial.println("[ REJECTED ]");

            victim.println("You can't connect right now");
            victim.printf("This server can handle at most %d clients :(\n", MAX_APP_CLIENTS);
            victim.println("Bye!!!");
            victim.stop();
        }
    }
}


void wifi_try_read()
{
    if ( n_active_clients )
    {
        uint8_t i = 0;
        for (; i<MAX_APP_CLIENTS; ++i)
        {
            if ( clients[i].connected() && clients[i].available() )
            {
                // -1 cuz \n at the end
                buffer_len = clients[i].read((uint8_t*)buffer, BUFF_CAPACITY) - 1;
                buffer[buffer_len] = 0;
                print_client(clients[i]);
                Serial.printf("[ SEND ]: %s\n", buffer);
                return;
            }
        }
    }
}
