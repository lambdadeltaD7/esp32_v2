#include "globals.h"
#include "display.h"
#include "net.h"


void setup()
{
    delay(INIT_DELAY);

    Serial.begin(BAUD_RATE);

    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(BTN_PIN, INPUT_PULLUP);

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
    display_show_idle(WiFi.softAPIP().toString().c_str());

    wifi_handle_clients_statuses();
    wifi_handle_read();

    delay(DELAY_TIME_MS);
}


