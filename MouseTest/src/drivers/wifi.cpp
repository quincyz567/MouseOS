#include "wifi.h"
#include <Arduino.h>
#include <WiFi.h>
#include <NetworkClient.h>

Wifi::Wifi() {}

void Wifi::init() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid_, password_);
}

void Wifi::disconnect() {
    WiFi.disconnect(true, true);
}


bool Wifi::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}