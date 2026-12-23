#pragma once

#include "../../app/app_context.h"
#include "../../drivers/display.h"
#include "../text_view.h"
#include "../view.h"
#include "widget.h"

class ClockWidget : public Widget {
  public:

    ClockWidget() : Widget("ClockWidget") {}

    void run(AppContext& context) override {
        if (context.timestamp / 60 != last_update_time / 60) {
            updateTime(context);
            render(context.display);
        }
    }
    

    void render(Display& display) override {
        clock_view.render(display, clock_array);
    }

    void render(Display& display, uint16_t bgColor) override {
        set_bgColor(bgColor);
        clock_view.render(display, clock_array);
    }

    void renderScreenshot(Display& display) override {
        render(display);
    }

    void set_bgColor(uint16_t bgColor) override {
        bgColor_ = bgColor;
        clock_view.setBgColor(bgColor);
    }

    void updateTime(AppContext& context) {
        strftime(clock_array, sizeof(clock_array), "%H:%M", &(context.timeInfo));
        last_update_time = context.timestamp;
    }


  private:
    TextView clock_view{5, 1, ST7735_WHITE, bgColor_, View::Alignment::RIGHT, -25};

    char clock_array[6];

    time_t last_update_time = -1;
};