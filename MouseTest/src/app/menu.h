#pragma once
#include "app.h"
#include "app_context.h"
#include "../ui/selection_view.h"
#include "../app/stock.h"
#include "../app/clock.h"
#include <cstdint>

class Menu : public App {
  public:
    Menu(const std::array<App*, 1>& apps);
    void start(AppContext& context) override;
    void run(AppContext& context) override;

    App* getSelectedApp();

    void renderScreenshot(Display& display) override;
    void prepareScreenshot() override;
    void finishScreenshot() override;

  private:

    static constexpr std::array<const char*, 6> apps_name_ = {
        "Stock", "Clock", "BakaCat",
        "Thermal", "Resource", "TBD"};

    SelectionView<std::array<const char*, 6>> app_selection_{10, 10, 150, 118, true, 9, apps_name_};

    std::array<App*, 1> apps_;
};