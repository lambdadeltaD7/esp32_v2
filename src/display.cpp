#include "display.h"
#include "esp32-hal.h"
#include "net.h"

TwoWire I2C_1(0);
TwoWire I2C_2(1);

Adafruit_SSD1306 display1(DISPLAY_WIDTH, DISPLAY_HEIGHT, &I2C_1);
Adafruit_SSD1306 display2(DISPLAY_WIDTH, DISPLAY_HEIGHT, &I2C_2);

DisplayStatsState stats_display_state = DisplayStatsState::SHOW_UPTIME;
DisplayMsgState msg_display_state = DisplayMsgState::SHOW_NICKNAME;

// void display_show_idle(const char* self_ip)
// {
//     display.clearDisplay();
//     display.setTextSize(1);
//     display.setTextColor(SSD1306_WHITE);
//     display.setCursor(0, 16);
//     display.println("Waiting for clients...");
//     display.setCursor(0, 32);
//     display.printf("on ip=%s\n", self_ip);
//     display.display();
// }

// void display_show_connected_user(const char* ip, uint16_t port)
// {
//     display.clearDisplay();
//     display.setCursor(0, 16);
//     display.setTextSize(1);
//     display.setTextColor(SSD1306_WHITE);
//     display.printf("IP: %s\n", ip);
//     display.setCursor(0, 26);
//     display.printf("port: %u\n", port);
//     display.display();
// }

uint8_t display_init()
{
    I2C_1.begin(DISPLAY1_SDA_PIN, DISPLAY1_SCK_PIN);
    I2C_2.begin(DISPLAY2_SDA_PIN, DISPLAY2_SCK_PIN);

    if ( !display1.begin(SSD1306_SWITCHCAPVCC, DISPLAY1_ADDR) )
    {
        Serial.println("display1 failed");
        return 1;
    }
    display1.clearDisplay();
    display1.setCursor(0, 16);
    display1.setTextColor(SSD1306_WHITE);
    display1.setTextSize(2);
    display1.print("display1");
    display1.display();

    if ( !display2.begin(SSD1306_SWITCHCAPVCC, DISPLAY2_ADDR) )
    {
        Serial.println("display2 failed");
        return 1;
    }
    display2.clearDisplay();
    display2.setCursor(0, 16);
    display2.setTextColor(SSD1306_WHITE);
    display2.setTextSize(2);
    display2.print("display2");
    display2.display();

    delay(DISPLAY_LOGO_TIME);
    display1.clearDisplay();
    display2.clearDisplay();

    return 0;
}



void display_render_msg(DisplayMsgState state)
{
    display2.clearDisplay();
    display2.setCursor(0, 0);
    display2.setTextSize(1);

    if ( last_msg_by_ix != MAX_APP_CLIENTS )
    {
        if ( state == DisplayMsgState::SHOW_NICKNAME )
        {
            display2.printf("%s:\n", nicknames(last_msg_by_ix));
        }

        if ( state == DisplayMsgState::SHOW_ADDR )
        {
            display2.printf("IP: %s",
                clients[last_msg_by_ix].remoteIP().toString().c_str()
            );
            display2.setCursor(0, 8);
            display2.printf("Port: %u", clients[last_msg_by_ix].remotePort());
        }

        display2.setCursor(0, 16);
        display2.println(buffer);
    }
    else
    {
        display2.setCursor(0, 16);
        display2.print("No messages...");
    }

    display2.display();
}

void display_render_stats(DisplayStatsState state)
{
    display1.clearDisplay();
    display1.setCursor(0, 0);
    display1.setTextSize(1);

    if ( state == DisplayStatsState::SHOW_UPTIME )
    {
        unsigned long secs = millis() / 1000;
        unsigned long mins = secs / 60;
        secs %= 60;
        display1.printf("uptime: %lim%lis", mins, secs);
    }

    if ( state == DisplayStatsState::SHOW_TIME )
    {
        if ( board_time_init_moment == 0 )
        {
            display1.print("Time is unknown.");
            display1.setCursor(0, 8);
            display1.print("You must set it up.");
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
            display1.printf("Time: %02li:%02li:%02li",
                            hours, minutes, passed);
        }
    }

    // render n_active_users
    display1.setCursor(0, 20);
    display1.setTextSize(2);
    display1.println("users now:");
    display1.setCursor(0, 36);
    display1.printf("%d / %d", n_active_clients, MAX_APP_CLIENTS);

    display1.display();
}
