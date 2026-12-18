#include "clock.h"
#include "../service/time_service.h"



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
    clock_view.setText(clock_array);
    clock_view.render(display);
}

void Clock::renderScreenshot(Display& display) {
    renderClock(display);
}

void Clock::prepareScreenshot() {}
    
void Clock::finishScreenshot() {}