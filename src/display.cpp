#include "display.h"

Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire);

void display_show_idle(const char* self_ip)
{
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 16);
    display.println("Waiting for clients...");
    display.setCursor(0, 32);
    display.printf("on ip=%s\n", self_ip);
    display.display();
}

void display_show_connected_user(const char* ip, uint16_t port)
{
    display.clearDisplay();
    display.setCursor(0, 16);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.printf("IP: %s\n", ip);
    display.setCursor(0, 26);
    display.printf("port: %u\n", port);
    display.display();
}

uint8_t display_init()
{
    if ( !Wire.begin(SDA_PIN, SCK_PIN) )
    {
        return 1;
    }

    if ( !display.begin(SSD1306_SWITCHCAPVCC, DISPLAY_ADDR) )
    {
        return 1;
    }

    display.display();
    delay(DISPLAY_LOGO_TIME);
    display.clearDisplay();

    return 0;
}
