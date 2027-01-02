#pragma once
#include "../ui/widgets/battery_widget.hpp"
#include "../ui/widgets/clock_widget.hpp"
#include "../ui/widgets/widget.h"
#include "app.h"
#include "app_context.h"
#include "clock.h"
#include "menu.h"
#include <vector>

template <size_t N>
class AppManager {
  public:
    AppManager(AppContext& app_context,
               Menu<N>& menu,
               const std::array<Widget*, 3>& widgets);

    void startApp(App& app);

    void run();

    void screenshot();

    void render(Display& display);

    bool in_menu();

    void switch_app(App& app);

    void clear_active_app();

    void renderWidget(Display& display);


    // ONLY USED FOR DEBUGGING
    const char* getActiveAppName() const;

  private:
    AppContext& app_context_;

    Menu<N>& menu_;

    std::array<Widget*, 3> widgets_;

    App* active_apps_;

};

#include "app_manager.hpp"