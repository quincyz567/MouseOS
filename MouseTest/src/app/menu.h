#pragma once
#include "../app/clock.h"
#include "../app/stock.h"
#include "../ui/selection_view.h"
#include "../ui/view.h"
#include "app.h"
#include "app_context.h"
#include <cstdint>

template <size_t N>
class Menu : public App {
  public:
    Menu(const std::array<App*, N>& apps, AppContext& context);
    void start() override;
    void run() override;
    void stop() override;

    App* getSelectedApp();

    void render(Display& display) override;
    void prepareScreenshot() override;
    void finishScreenshot() override;

  private:
    static constexpr std::array<const char*, 6> apps_name_ = {
        "Stock", "SController", "FRadar",
        "BakaCatMaze", "Resource", "TBD"};

    SelectionView<std::array<const char*, 6>> app_selection_{17, 45, 150, 118,
                                                             true, BIOS_BLUE, ST7735_RED,
                                                             10, apps_name_};

    std::array<App*, N> apps_;

    TextView title_{7, 2, ST7735_WHITE, bgColor_, View::Alignment::LEFT, 7};

};

#include "menu.hpp"