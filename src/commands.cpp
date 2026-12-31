#include "commands.h"

uint8_t led_r_state = 1;
uint8_t led_g_state = 1;
uint8_t led_b_state = 1;

uint8_t wifi_handle_broadcast_cmd(
    const char *cmd, uint8_t len, const char* nickname
)
{
    if ( ( len >= 6 ) && ( memcmp(cmd, "b set ", 6) == 0 ) )
    {
        memccpy(broadcast_msg, cmd + 6, 0, BUFF_CAPACITY);
        broadcast_msg[BUFF_CAPACITY - 1] = '\0';
        return 0;
    }

    if ( ( len >= 7 ) && ( memcmp(cmd, "b send ", 7) == 0 ) )
    {
        if ( nickname[0] != '\0' )
        {
            wifi_broadcast(cmd + 7, nickname);
        }
        else
        {
            wifi_broadcast(cmd + 7, "Anonimous");
        }
        return 0;
    }

    return 1;
}

uint8_t wifi_handle_led_cmd(const char *cmd, uint8_t len, WiFiClient& client)
{
    if ( len == 1 )
    {
        client.printf("R%u G%u B%u\n\n", led_r_state, led_g_state, led_b_state);
        return 0;
    }

    if ( ( len >= 4 ) && ( cmd[1] == '=' ) )
    {
        uint8_t new_r = led_r_state;
        uint8_t new_g = led_g_state;
        uint8_t new_b = led_b_state;
        uint8_t b;
        char *curr = (char*)cmd + 2;
        while ( ( *curr != '\0' ) && ( curr[1] != '\0' ) )
        {
            b = curr[1] - '0';
            if ( ( b != 1 ) && ( b != 0 ) )
            {
                client.printf("[ERR] invalid led state: %c\n", curr[1]);
                return 1;
            }

            if ( ( *curr == 'R' ) || ( *curr == 'r' ) )
            {
                new_r = b;
            }
            else if ( ( *curr == 'G' ) || ( *curr == 'g' ) )
            {
                new_g = b;
            }
            else if ( ( *curr == 'B' ) || ( *curr == 'b' ) )
            {
                new_b = b;
            }
            else
            {
                client.printf("[ERR] invalid led name: %c\n", curr[0]);
                return 1;
            }

            curr += 2;
        }

        led_r_state = new_r;
        led_g_state = new_g;
        led_b_state = new_b;
        digitalWrite(LED_R_PIN, led_r_state ? HIGH : LOW);
        digitalWrite(LED_G_PIN, led_g_state ? HIGH : LOW);
        digitalWrite(LED_B_PIN, led_b_state ? HIGH : LOW);
        client.println("");

        return 0;
    }

    return 1;
}

uint8_t wifi_handle_time_cmd(const char *cmd, uint8_t len, WiFiClient& client)
{
    if ( len == 1 )
    {
        if ( board_time_init_moment == 0 )
        {
            client.println("Time is not set. See !h for details.\n");
        }
        else
        {
            unsigned long up = millis() / 1000;
            unsigned long passed =
                (up - board_time_init_moment) + curr_time;
            unsigned long hours = passed / 3600;
            passed %= 3600;
            unsigned long minutes = passed / 60;
            passed %= 60;
            client.printf("Time: %02li:%02li:%02li\n\n",
                            hours, minutes, passed);
        }

        return 0;
    }

    if ( len == 10 )
    {
        if ( cmd[1] != '=' )
        {
            return 1;
        }
        long h = strtol(cmd + 2, NULL, 10);
        long m = strtol(cmd + 5, NULL, 10);
        long s = strtol(cmd + 8, NULL, 10);
        Serial.printf("got time: %li:%li:%li\n", h, m ,s);
        curr_time = s + 60*m + 3600*h;
        board_time_init_moment = millis() / 1000;
        client.println("");
        return 0;
    }

    return 1;
}


void wifi_show_help(WiFiClient& client)
{
    client.println("Available commands:");
    client.println("  !h            Show this help");
    client.println("  !u            Get the uptime of board");
    client.println("  !t            Get time on board");
    client.println("  !t=HH:MM:SS   Set time on board");
    client.println("  !b set TEXT   Set message used by server for broadcast");
    client.println("  !b send TEXT  Send one broadcast msg by yourself");
    client.println("  !l            Get LED status");
    client.println("  !l=MODE       Set LED status");
    client.println("    MODE can be R0b1, G0, b1r1G0 etc");
    client.println("");
}

void wifi_handle_command(
    const char *cmd, uint8_t len,
    WiFiClient& client, const char *nickname
)
{
    if ( cmd[0] == 't' )
    {
        uint8_t res = wifi_handle_time_cmd(cmd, len, client);
        if ( res != 0 )
        {
            goto bad_cmd;
        }
        return;
    }

    if ( cmd[0] == 'l' )
    {
        uint8_t res = wifi_handle_led_cmd(cmd, len, client);
        if ( res != 0 )
        {
            goto bad_cmd;
        }
        return;
    }

    if ( (cmd[0] == 'u' ) && ( len == 1 ) )
    {
        client.printf("Uptime: %lus\n\n", millis() / 1000);
        return;
    }

    if ( ( cmd[0] == 'h' ) && ( len == 1 ) )
    {
        wifi_show_help(client);
        return;
    }

    if ( cmd[0] == 'b' )
    {
        uint8_t res = wifi_handle_broadcast_cmd(cmd, len, nickname);
        if ( res != 0 )
        {
            goto bad_cmd;
        }
        return;
    }

    bad_cmd:
        client.printf("Invalid cmd: %s\nType !h for help.\n\n", cmd);
}
