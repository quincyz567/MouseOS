#pragma once
#include "app.h"
#include "../ui/text_view.h"
#include "../drivers/display.h"



class Clock : public App {
  public:
    Clock() = default;

    void start(AppContext& context) override;

    void run(AppContext& context) override;

    void updateTime(AppContext& context);

    void renderClock(Display& display);

  private:
    TextView clock_view{125, 5, 1, ST7735_WHITE};

    char clock_array[6];

    time_t last_update_time = -1;
};