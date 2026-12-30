#include "globals.h"
#include "display.h"
#include "net.h"

#include "HardwareSerial.h"
#include "WiFiClient.h"
#include "WiFiServer.h"
#include "WiFiAP.h"
#include "WiFiType.h"
#include "Wire.h"
#include "esp32-hal-gpio.h"
#include "esp32-hal.h"
#include <Arduino.h>
#include <WiFi.h>

// const char* ssid  = "TP-LINK228";
// const char* passw = "trinitrotoluol666";

size_t len = 0;
char buffer[64];

WiFiServer server(81);

const char* ssid = "esp32";
const char* password = "bernkastel";


void setup()
{
    Serial.begin(BAUD_RATE);

    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(BTN_PIN, INPUT_PULLUP);

    if ( !Wire.begin(SDA_PIN, SCK_PIN) )
    {
        Serial.println("Wire.begin() failed!!!\n");
    }

    if ( !display.begin(SSD1306_SWITCHCAPVCC, DISPLAY_ADDR) )
    {
        Serial.println("display.begin() failed!!!\n");
    }

    display.display();
    delay(6000);
    display.clearDisplay();

    if (!WiFi.softAP(ssid, password, 1, 0, 2) )
    {
        Serial.println("softAP() failed!!");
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

    server.begin();
}


void loop()
{
    display_show_idle(WiFi.softAPIP().toString().c_str());

    WiFiClient client = server.accept();

    if (client)
    {
        Serial.println("New Client:");
        Serial.println("IP: ");
        Serial.println(client.remoteIP());
        Serial.println("port: ");
        Serial.println(client.remotePort());

        display_show_connected_user(
            client.remoteIP().toString().c_str(),
            client.remotePort()
        );

        client.println("Hello there!");
        client.println("Type something...");

        for(;;)
        {
            for(; client.available() > 0;)
            {
                char c = client.read();
                if ( c == '\n' )
                {
                    buffer[len] = 0;
                    len = 0;
                    goto end;
                }
                buffer[len++] = c;
            }
        }

        end:
        Serial.printf("you typed: %s\n", &buffer[0]);

        display.setCursor(0, 36);
        display.setTextColor(SSD1306_WHITE);
        display.printf("msg: %s\n", &buffer[0]);
        display.display();

        Serial.println("Bye!!!");
        client.stop();
        delay(5000);
    }

    delay(DELAY_TIME_MS);
}


