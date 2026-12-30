#pragma once
#include <WiFiMulti.h>

class Wifi {
    public:
        Wifi();

        void init();

        void run();

        void disconnect();

        bool isConnected() const;

        uint8_t getSignalLevel() const;

    private:

        WiFiMulti wifiMulti_;

        uint32_t last_reconnect_time_ = 0;
        
        static constexpr uint32_t reconnect_interval_ = 5000;

};