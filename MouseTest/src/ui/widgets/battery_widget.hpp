#pragma once

#include "../../app/app_context.h"
#include "../../drivers/display.h"
#include "../text_view.h"
#include "../view.h"
#include "widget.h"
#include "../../service/power_service.h"

class BatteryWidget : public Widget {
  public:

    BatteryWidget() : Widget("BatteryWidget") {}

    void run(AppContext& context) override {
        if (context.timestamp / 120 != last_update_time / 120) {
            updateBattery(context);
            render(context.display);
        }
    }
    

    void render(Display& display) override {
        renderBatteryView(display);
    }

    void render(Display& display, uint16_t bgColor) override {
        set_bgColor(bgColor);
        renderBatteryView(display);
    }

    void renderScreenshot(Display& display) override {
        render(display);
    }

    void set_bgColor(uint16_t bgColor) override {
        bgColor_ = bgColor;
    }

    void updateBattery(AppContext& context) {
        last_update_time = context.timestamp;
        remained_battery_ = getBatteryLevel();
    }

    void renderBatteryView(Display& display) {
        uint16_t color = remained_battery_ <= 0.25f ? ST7735_RED : ST7735_WHITE;
        display.getDisplay().drawRect(140, 5, 13, 7, color);
        display.getDisplay().fillRect(152, 7, 2, 3, color);

        display.clearRegion(142, 7, 9, 3, bgColor_);
        display.getDisplay().fillRect(142, 7, 9 * remained_battery_, 3, color);
    }



  private:
    float remained_battery_ = 0.5f;

    time_t last_update_time = -1;
};