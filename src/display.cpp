#include "display.h"


Adafruit_SSD1306 display(DISPLAY_WIDTH, DISPLAY_HEIGHT, &Wire);


inline void display_show_idle(const char* self_ip)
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

inline void display_show_connected_user(const char* ip, uint16_t port)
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
