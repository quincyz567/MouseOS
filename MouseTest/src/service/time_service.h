#pragma once
#include <Arduino.h>
#include <time.h>
#include "../drivers/display.h"
#include "../ui/text_view.h"


void syncTime();

time_t getTimeStamp();

struct tm getTimeInfo();

void updateClock(Display& display);