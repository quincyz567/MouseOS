#include "time_service.h"
#include "../drivers/display.h"
#include "../ui/text_view.h"
#include <Arduino.h>
#include <time.h>

void syncTime() {
    configTzTime(
        "CST6CDT,M3.2.0/2,M11.1.0/2",
        "pool.ntp.org",
        "time.google.com");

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
