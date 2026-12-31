#include "net.h"


enum class ClientStatus
{
    DEAD,
    CHOOSING_NICKNAME,
    ALIVE
};

// in seconds from day start, provided by user
uint32_t curr_time = 0;
// amount of seconds passed from the board start
// to the moment when time was initialized
uint32_t board_time_init_moment = 0;

WiFiClient clients[MAX_APP_CLIENTS];
// +1 byte for '\0' at the end
char _nicknames[MAX_APP_CLIENTS * (MAX_NICKNAME_LEN + 1)] = {0};
uint8_t n_active_clients = 0;
ClientStatus clients_status[MAX_APP_CLIENTS];

char broadcast_msg[BUFF_CAPACITY];

WiFiServer server(APPLICATION_PORT);
const char* ssid = "esp32";
const char* password = "bernkastel";

uint8_t buffer_len = 0;
char buffer[BUFF_CAPACITY];
uint8_t last_msg_by_ix = MAX_APP_CLIENTS;

uint8_t wifi_init()
{
    for (uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
    {
        clients_status[i] = ClientStatus::DEAD;
    }

    if (!WiFi.softAP(ssid, password, 1, 0, 2) )
    {
        return 1;
    }

    server.begin();

    return 0;
}


void print_client(const WiFiClient& client, const char* nickname)
{
    Serial.println("Client");
    Serial.print("IP: ");
    Serial.println(client.remoteIP());
    Serial.print("Port: ");
    Serial.println(client.remotePort());

    if ( ( nickname != NULL ) && ( nickname[0] != 0 ) )
    {
        Serial.printf("@%s\n", nickname);
    }
    else
    {
        Serial.println("@no nickname");
    }

}

static inline void wifi_handle_disconnections()
{
    for (uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
    {
        if ( ( clients_status[i] != ClientStatus::DEAD)
            && !clients[i].connected() )
        {
            print_client(clients[i], nicknames(i));
            Serial.print("[ DISCONNECTED ]\n\n");

            if ( last_msg_by_ix == i )
            {
                last_msg_by_ix = MAX_APP_CLIENTS;
            }

            clients_status[i] = ClientStatus::DEAD;
            *( nicknames(i) ) = '\0';
            --n_active_clients;
        }
    }
}

static inline void wifi_handle_nickname_prompt()
{
    for(uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
    {
        if ( clients_status[i] == ClientStatus::DEAD )
        {
            clients[i] = server.accept();
            if ( clients[i].connected() )
            {
                clients[i].println("Welcome to the server!");
                clients[i].println("You can use a nickname");
                clients[i].printf(
                    "It will be truncated to %d chars\n",
                    MAX_NICKNAME_LEN);
                clients[i].println("Just press enter to leave it blank");
                clients[i].print("> ");
                clients_status[i] = ClientStatus::CHOOSING_NICKNAME;

                print_client(clients[i], nicknames(i));
                Serial.print("[ CHOOSING_NICKNAME ]\n\n");
                ++n_active_clients;
            }
            break;
        }
    }
}

static inline void wifi_handle_rejection()
{
    WiFiClient victim = server.accept();
    if ( victim )
    {
        print_client(victim, NULL);
        Serial.print("[ REJECTED ]\n\n");

        victim.println("You can't connect right now");
        victim.printf("This server can handle at most %d clients :(\n", MAX_APP_CLIENTS);
        victim.println("Bye!!!");
        victim.stop();
    }
}


static inline void wifi_handle_connection()
{
    for (uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
    {
        if ( ( clients_status[i] == ClientStatus::CHOOSING_NICKNAME )
            && ( clients[i].available() > 0 ) )
        {
            int len = clients[i].read( (uint8_t*)nicknames(i), MAX_NICKNAME_LEN+1 ) - 1;
            *(nicknames(i) + len) = '\0';
            clients_status[i] = ClientStatus::ALIVE;

            print_client(clients[i], nicknames(i));
            Serial.print("[ CONNECTED ]\n\n");
            clients[i].println();
        }
    }
}

void wifi_handle_clients_statuses()
{
    wifi_handle_disconnections();

    if ( n_active_clients < MAX_APP_CLIENTS )
    {
        wifi_handle_nickname_prompt();
    }
    else
    {
        wifi_handle_rejection();
    }

    wifi_handle_connection();
}



void wifi_handle_read()
{
    if ( n_active_clients )
    {
        for (uint8_t i = 0; i<MAX_APP_CLIENTS; ++i)
        {
            if (  ( clients_status[i] == ClientStatus::ALIVE )
                 && clients[i].connected() && clients[i].available() )
            {
                // -1 cuz \n at the end
                buffer_len = clients[i].read((uint8_t*)buffer, BUFF_CAPACITY) - 1;
                buffer[buffer_len] = 0;
                if ( buffer_len && ( buffer[0] == '!' ) )
                {
                    wifi_handle_command(&buffer[1],
                                        buffer_len - 1,
                                        clients[i],
                                        nicknames(i));
                }
                print_client(clients[i], nicknames(i));
                Serial.printf("[ SEND ]: %s\n\n", buffer);
                last_msg_by_ix = i;
                return;
            }
        }
    }
}


void wifi_broadcast(const char* msg, const char* sender)
{
    for(uint8_t i=0; i<MAX_APP_CLIENTS; ++i)
    {
        if ( clients[i] )
        {
            if ( sender != NULL )
            {
                clients[i].printf("[ %s ]: %s\n\n", sender, msg);
            }
            else
            {
                clients[i].printf("[ BROADCAST ]: %s\n\n", msg);
            }
        }
    }
}


void wifi_disconnect_all()
{
    for (int i=0; i<MAX_APP_CLIENTS; ++i)
    {
        if ( clients[i].connected() )
        {
            clients[i].stop();
        }
        clients_status[i] = ClientStatus::DEAD;
    }

    n_active_clients = 0;
    last_msg_by_ix = MAX_APP_CLIENTS;
}
