#pragma once
#include "../drivers/button.h"
#include "../drivers/display.h"
#include "../drivers/joystick.h"
#include "../drivers/motion_driver.h"
#include "../drivers/wifi.h"
#include "../drivers/mouse_tls_client.h"

struct AppContext {
    Display& display;
    Joystick& joy;
    MotionDriver& motion;
    Button& buttonA;
    Button& buttonB;
    Wifi& wifi;
    MouseTLSClient& client;
    uint32_t uptime = 0;
    time_t timestamp = 0;
    struct tm timeInfo{};

    void update() {
        joy.update();
        motion.update();
        buttonA.update();
        buttonB.update();

        uptime = millis();

        time_t now = time(nullptr);

        if (timestamp != now) {
            timestamp = now;
            localtime_r(&timestamp, &timeInfo);
        }
        
    }
};