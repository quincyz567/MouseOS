#pragma once

class Wifi {
    public:
        Wifi();

        void init();

        void disconnect();

        bool isConnected() const;

    private:
        const char* ssid_ = "HEREs Wifi";
        const char* password_ = "Bistre-Mandrill0";
};