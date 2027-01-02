#include "wifi.h"
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiMulti.h>
#if __has_include("wifi_gateway.local.h")
#include "wifi_gateway.local.h"
#endif

Wifi::Wifi() {}

void Wifi::init() {
    WiFi.mode(WIFI_STA);

#ifdef MOUSEOS_GATEWAY_SSID
    // Static addresses are valid only on the configured network.
    wifiMulti_.setStrictMode(true);
    wifiMulti_.enableIPv6(false);
    if (!WiFi.config(kGatewayAddress, kGatewayRouter, kGatewayMask, kGatewayDNS)) {
        Serial.println("WiFi: could not configure the static gateway");
        WiFi.mode(WIFI_OFF);
        return;
    }
#endif

    const auto addAP = [this](const char* ssid, const char* password) {
#ifdef MOUSEOS_GATEWAY_SSID
        if (strcmp(ssid, MOUSEOS_GATEWAY_SSID) != 0) return;
#endif
        wifiMulti_.addAP(ssid, password);
    };
    addAP("Q", "12345678");
    addAP("HEREs Wifi", "Bistre-Mandrill0");
    addAP("Redmi_2704", "zhao123@@@");

    wifiMulti_.run();
    last_reconnect_time_ = millis();
#ifdef MOUSEOS_GATEWAY_SSID
    if (isConnected()) {
        Serial.printf("WiFi: %s via %s, DNS %s\n", WiFi.localIP().toString().c_str(),
                      WiFi.gatewayIP().toString().c_str(), WiFi.dnsIP().toString().c_str());
    }
#endif
}

void Wifi::run() {
#ifdef MOUSEOS_GATEWAY_SSID
    if (WiFi.getMode() == WIFI_OFF) return;
#endif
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