#pragma once
#include "app.h"
#include "../ui/text_view.h"
#include "../drivers/display.h"
#include "../ui/view.h"


class Clock : public App {
  public:
    Clock() = default;

    void start(AppContext& context) override;

    void run(AppContext& context) override;

    void updateTime(AppContext& context);

    void renderClock(Display& display);

    void renderScreenshot(Display& display) override ;

    void prepareScreenshot() override;
    
    void finishScreenshot() override;

  private:
    TextView clock_view{5, 1, ST7735_WHITE, View::Alignment::RIGHT, -5};

    char clock_array[6];

    time_t last_update_time = -1;
};