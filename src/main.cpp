#include "esp32-hal-gpio.h"
#include "globals.h"
#include "display.h"
#include "net.h"
#include <cstdint>


void handle_btn_display1()
{
    Serial.println("btn1 is pressed");

    // toggle the state
    if ( stats_display_state == DisplayStatsState::SHOW_TIME )
    {
        stats_display_state = DisplayStatsState::SHOW_UPTIME;
    }
    else
    {
        stats_display_state = DisplayStatsState::SHOW_TIME;
    }
}


void handle_btn_display2()
{
    Serial.println("btn2 is pressed");

    // toggle the state
    if ( msg_display_state == DisplayMsgState::SHOW_ADDR )
    {
        msg_display_state = DisplayMsgState::SHOW_NICKNAME;
    }
    else
    {
        msg_display_state = DisplayMsgState::SHOW_ADDR;
    }
}


void handle_btn_broadcast()
{
    Serial.println("btn_broadcast is pressed");
    wifi_broadcast(broadcast_msg, NULL);
}

void handle_btn_disconnect()
{
    Serial.println("btn_broadcast is pressed");
    wifi_broadcast("Server forced dissconect", NULL);
    wifi_disconnect_all();
}

void handle_buttons()
{
    if ( digitalRead(BTN_DISPLAY1_PIN) == LOW )
    {
        handle_btn_display1();
    }

    else if ( digitalRead(BTN_DISPLAY2_PIN) == LOW )
    {
        handle_btn_display2();
    }

    else if ( digitalRead(BTN_BROADCAST_PIN) == LOW )
    {
        handle_btn_broadcast();
    }

    else if ( digitalRead(BTN_DISCONNECT_PIN) == LOW )
    {
        handle_btn_disconnect();
    }
}

void setup()
{
    delay(INIT_DELAY);

    Serial.begin(BAUD_RATE);

    pinMode(BTN_DISPLAY1_PIN, INPUT_PULLUP);
    pinMode(BTN_DISPLAY2_PIN, INPUT_PULLUP);
    pinMode(BTN_BROADCAST_PIN, INPUT_PULLUP);
    pinMode(BTN_DISCONNECT_PIN, INPUT_PULLUP);

    if ( display_init() )
    {
        Serial.println("display_init() failed!!!");
    }

    if ( wifi_init() )
    {
        Serial.println("wifi_init() failed!!!");
    }

    // WiFi.begin(ssid, passw);
    //
    // while ( WiFi.status() != WL_CONNECTED )
    // {
    //     delay(500);
    //     Serial.println("connecting to wifi...");
    // }
    //
    // Serial.println("connection established");
    // Serial.println("Got IP: ");
    // Serial.println(WiFi.localIP());
    // Serial.println("Gateway: ");
    // Serial.println(WiFi.gatewayIP());
    // Serial.println("Netmask: ");
    // Serial.println(WiFi.subnetMask());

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


