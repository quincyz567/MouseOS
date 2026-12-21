#pragma once
#include "app.h"
#include "app_context.h"
#include "clock.h"
#include "menu.h"
#include <vector>

class AppManager {
  public:
    AppManager(AppContext& app_context, Menu& menu, Clock& clock_app);

    void startApp(App& app);

    void run();

    void screenshot();

    bool in_menu();

    void switch_app(App& app);

    void clear_active_app();

    void renderClock(Display& display);

    void clearDisplay(Display& display, uint16_t bgColor);

    // ONLY USED FOR DEBUGGING
    const char* getActiveAppName() const ;

  private:
    AppContext& app_context_;

    Menu& menu_;

    Clock& clock_app_;

    App* active_apps_;
};