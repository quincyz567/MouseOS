#pragma once
#include "../../app/app_context.h"
#include "../../drivers/wifi.h"
#include "widget.h"

class NetworkWidget : public Widget {
  public:
    NetworkWidget() : Widget("NetworkWidget") {}

    void run(AppContext& context) override {
        if (context.uptime - last_update_time >= 45000) {
            updateWidget(context);
        }
    }


    void render(Display& display) override {
        clear(display);

        if (level_ == 0) {
            display.getDisplay().drawBitmap(93, 5, wifi_icons_[0], 8, 7, 0x4208);
            return;
        }
        display.getDisplay().drawBitmap(93, 5, wifi_icons_[3], 8, 7, 0x4208);
        display.getDisplay().drawBitmap(93, 5, wifi_icons_[level_], 8, 7, ST77XX_WHITE);
    }

    void render(Display& display, uint16_t bgColor) override {
        set_bgColor(bgColor);
        render(display);
    }

    void renderScreenshot(Display& display) override {
        render(display);
    }

    void clear(Display& display) {
        display.clearRegion(93, 5, 8, 7, bgColor_);
    }

    void updateWidget(AppContext& context) {
        last_update_time = context.uptime;
        uint8_t level = context.wifi.getSignalLevel();
        if (level != level_) {
            level_ = level;
            render(context.display);
        }
    }

  private:
    time_t last_update_time = 0;

    uint8_t level_ = 255;

    static constexpr uint8_t wifi_icons_[4][8] = {
        

        {0b00000000,
         0b00000000,
         0b00000000,
         0b00000000,
         0b00000000,
         0b00000000,
         0b11011011,
         0b11011011},

         {0b00000000,
         0b00000000,
         0b00000000,
         0b00000000,
         0b00000000,
         0b11000000,
         0b11000000,
         0b11000000},


        {0b00000000,
         0b00000000,
         0b00000000,
         0b00011000,
         0b00011000,
         0b11011000,
         0b11011000,
         0b11011000},


         {0b00000000,
         0b00000011,
         0b00000011,
         0b00011011,
         0b00011011,
         0b11011011,
         0b11011011,
         0b11011011}

    };
};