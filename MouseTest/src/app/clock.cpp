#include "clock.h"
#include "../service/time_service.h"

Clock::Clock() : App("Clock") {}

void Clock::start(AppContext& context) {
    updateTime(context);
}

void Clock::run(AppContext& context) {
    if (context.timestamp / 60 != last_update_time / 60) {
        updateTime(context);
        renderClock(context.display);
    }
}

void Clock::updateTime(AppContext& context) {
    strftime(clock_array, sizeof(clock_array), "%H:%M", &(context.timeInfo));
    last_update_time = context.timestamp;
}

void Clock::renderClock(Display& display) {
    clock_view.render(display, clock_array);
}

void Clock::renderScreenshot(Display& display) {
    renderClock(display);
}

void Clock::prepareScreenshot() {}
    
void Clock::finishScreenshot() {}