#pragma once
#include "../drivers/display.h"
#include "../ui/text_view.h"
#include "../ui/view.h"
#include "app.h"

class Clock : public App {
  public:
    Clock();

    void start(AppContext& context) override;

    void start(AppContext& context, uint16_t bgColor);

    void run(AppContext& context) override;

    void updateTime(AppContext& context);

    void renderClock(Display& display, uint16_t bgColor);

    void renderScreenshot(Display& display) override;

    void prepareScreenshot() override;

    void finishScreenshot() override;

  private:
    uint16_t bgColor_ = ST7735_BLACK;

    TextView clock_view{5, 1, ST7735_WHITE, bgColor_, View::Alignment::RIGHT, -5};

    

  private:
    char clock_array[6];

    time_t last_update_time = -1;
};