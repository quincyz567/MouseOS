#include "wifi.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#include <NetworkClient.h>

Wifi::Wifi() {}

void Wifi::init() {
    WiFi.mode(WIFI_STA);

    wifiMulti_.addAP("Q", "12345678");
    wifiMulti_.addAP("HEREs Wifi", "Bistre-Mandrill0");
    wifiMulti_.addAP("Redmi_2704", "zhao123@@@");
    
    
    wifiMulti_.run();
    last_reconnect_time_ = millis();
}

void Wifi::run() {
    if (WiFi.status() == WL_CONNECTED) return;

    if (millis() - last_reconnect_time_ >= reconnect_interval_) {
        wifiMulti_.run();
        last_reconnect_time_ = millis();
    }
}

void Wifi::disconnect() {
    WiFi.disconnect(true, true);
}


bool Wifi::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

uint8_t Wifi::getSignalLevel() const {
    if (WiFi.status() != WL_CONNECTED)
        return 0;

    int32_t rssi = WiFi.RSSI();

    if (rssi >= -60) return 3;
    if (rssi >= -75) return 2;
    return 1;
}