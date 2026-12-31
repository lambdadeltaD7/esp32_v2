#include "buttons.h"


void handle_btn_display1()
{
    Serial.println("btn1 is pressed\n");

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
    Serial.println("btn2 is pressed\n");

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
    Serial.println("btn_broadcast is pressed\n");
    wifi_broadcast(broadcast_msg, NULL);
}

void handle_btn_disconnect()
{
    Serial.println("btn_disconnect is pressed\n");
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


void buttons_init()
{
    pinMode(BTN_DISPLAY1_PIN, INPUT_PULLUP);
    pinMode(BTN_DISPLAY2_PIN, INPUT_PULLUP);
    pinMode(BTN_BROADCAST_PIN, INPUT_PULLUP);
    pinMode(BTN_DISCONNECT_PIN, INPUT_PULLUP);
}
