#include "globals.h"
#include "display.h"
#include "net.h"
#include "buttons.h"
#include <cstdint>


void setup()
{
    delay(INIT_DELAY);

    Serial.begin(BAUD_RATE);

    buttons_init();

    if ( display_init() )
    {
        Serial.println("display_init() failed!!!");
    }

    if ( wifi_init() )
    {
        Serial.println("wifi_init() failed!!!");
    }

}


void loop()
{
    wifi_handle_clients_statuses();
    wifi_handle_read();

    handle_buttons();

    display_render_stats(stats_display_state);
    display_render_msg(msg_display_state);

    delay(DELAY_TIME_MS);
}


