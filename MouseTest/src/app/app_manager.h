#pragma once
#include "../ui/widgets/battery_widget.hpp"
#include "../ui/widgets/clock_widget.hpp"
#include "../ui/widgets/widget.h"
#include "app.h"
#include "app_context.h"
#include "clock.h"
#include "menu.h"
#include <vector>

class AppManager {
  public:
    AppManager(AppContext& app_context,
               Menu& menu,
               const std::array<Widget*, 2>& widgets);

    void startApp(App& app);

    void run();

    void screenshot();

    bool in_menu();

    void switch_app(App& app);

    void clear_active_app();

    void renderWidget(Display& display);

    void clearDisplay(Display& display, uint16_t bgColor);

    // ONLY USED FOR DEBUGGING
    const char* getActiveAppName() const;

  private:
    AppContext& app_context_;

    Menu& menu_;

    std::array<Widget*, 2> widgets_;

    App* active_apps_;

};