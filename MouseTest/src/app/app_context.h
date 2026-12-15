#pragma once
#include "../drivers/button.h"
#include "../drivers/display.h"
#include "../drivers/joystick.h"

struct AppContext {
    Display& display;
    Joystick& joy;
    Button& buttonA;
    Button& buttonB;
    uint32_t uptime = 0;
    time_t timestamp = 0;
    struct tm timeInfo{};

    void update() {
        joy.update();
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