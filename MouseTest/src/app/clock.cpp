#include "clock.h"
#include "../service/time_service.h"

Clock::Clock() : App("Clock") {}

void Clock::start(AppContext& context) {
    start(context, ST7735_BLACK);
}

void Clock::start(AppContext& context, uint16_t bgColor) {
    updateTime(context);
    bgColor_ = bgColor;
}

void Clock::run(AppContext& context) {
    if (context.timestamp / 60 != last_update_time / 60) {
        updateTime(context);
        renderClock(context.display, bgColor_);
    }
}

void Clock::updateTime(AppContext& context) {
    strftime(clock_array, sizeof(clock_array), "%H:%M", &(context.timeInfo));
    last_update_time = context.timestamp;
}

void Clock::renderClock(Display& display, uint16_t bgColor) {
    bgColor_ = bgColor;
    clock_view.setBgColor(bgColor);
    clock_view.render(display, clock_array);
}

void Clock::renderScreenshot(Display& display) {
    renderClock(display, bgColor_);
}

void Clock::prepareScreenshot() {}
    
void Clock::finishScreenshot() {}