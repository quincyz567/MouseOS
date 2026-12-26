#include "clock.h"
#include "../service/time_service.h"

Clock::Clock(AppContext& context) : App("Clock", context) {}

void Clock::start() {
    start(ST7735_BLACK);
}

void Clock::start(uint16_t bgColor) {
    updateTime();
    bgColor_ = bgColor;
}

void Clock::run() {
    if (context_.timestamp / 60 != last_update_time / 60) {
        updateTime();
        renderClock(context_.display, bgColor_);
    }
}

void Clock::updateTime() {
    strftime(clock_array, sizeof(clock_array), "%H:%M", &(context_.timeInfo));
    last_update_time = context_.timestamp;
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