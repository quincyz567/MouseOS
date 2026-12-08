#include "time_service.h"
#include <Arduino.h>
#include <time.h>
#include "../drivers/display.h"
#include "../ui/text_view.h"

void syncTime() {
    configTzTime(
        "CST6CDT,M3.2.0/2,M11.1.0/2",
        "pool.ntp.org",
        "time.google.com"
    );

    struct tm info{};

    while (!getLocalTime(&info, 1000)) {
        Serial.println("Waiting for time synchronization...");
    }
}

time_t getTimeStamp() {
    return time(nullptr);
}


struct tm getTimeInfo() {
    struct tm info{};
    time_t now = time(nullptr);
    localtime_r(&now, &info);
    return info;
}

void updateClock(Display& display) {
    struct tm info = getTimeInfo();

    char clock_array[6];
    strftime(clock_array, sizeof(clock_array), "%H:%M", &info);

    TextView clock(125, 0, 1, ST7735_WHITE);
    clock.setText(clock_array);

    clock.render(display);
}