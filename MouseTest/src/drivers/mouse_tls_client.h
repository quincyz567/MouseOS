#pragma once

#include <NetworkClientSecure.h>
#include <esp_arduino_version.h>

#if ESP_ARDUINO_VERSION == ESP_ARDUINO_VERSION_VAL(4, 0, 0)
// Arduino-ESP32 4.0.0 can return -1 while waiting for a TLS record.
// NetworkClient::readBytes() waits on 0 but stops immediately on -1.
class MouseTLSClient : public NetworkClientSecure {
  public:
    int read(uint8_t* buf, size_t len) override {
        int n = NetworkClientSecure::read(buf, len);
        if (n == -1 && buf && len && _connected)
            return 0;
        return n;
    }

    // A single-byte read must never turn a temporary gap into a byte.
    int read() override {
        uint8_t c;
        return read(&c, 1) == 1 ? c : -1;
    }
};
#else
using MouseTLSClient = NetworkClientSecure;
#endif
