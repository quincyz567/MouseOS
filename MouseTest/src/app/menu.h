#pragma once
#include "../app/clock.h"
#include "../app/stock.h"
#include "../ui/selection_view.h"
#include "../ui/view.h"
#include "app.h"
#include "app_context.h"
#include <cstdint>

class Menu : public App {
  public:
    Menu(const std::array<App*, 2>& apps);
    void start(AppContext& context) override;
    void run(AppContext& context) override;
    void stop(AppContext& context) override;

    App* getSelectedApp();

    void renderScreenshot(Display& display) override;
    void prepareScreenshot() override;
    void finishScreenshot() override;

  private:
    static constexpr std::array<const char*, 6> apps_name_ = {
        "Stock", "SController", "Clock",
        "Thermal", "Resource", "TBD"};

    SelectionView<std::array<const char*, 6>> app_selection_{20, 45, 150, 118,
                                                             true, BIOS_BLUE, ST7735_RED,
                                                             10, apps_name_};

    std::array<App*, 2> apps_;

    TextView title_{7, 2, ST7735_WHITE, bgColor_, View::Alignment::LEFT, 7};

    // TextView(uint8_t y, uint8_t size,
    //          uint16_t color, uint16_t bgColor,
    //          Alignment aln, int8_t x_offset);
};