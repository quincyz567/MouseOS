#include "menu.h"
#include "app_context.h"

Menu::Menu(const std::array<App*, 1>& apps) : App("Menu"), apps_(apps) {}

void Menu::start(AppContext& context) {
    context.display.getDisplay().fillScreen(BIOS_BLUE);
    app_selection_.render(context.display);
}

void Menu::run(AppContext& context) {
    if (context.joy.toDown()) {
        app_selection_.moveDown(context.display);
    } else if (context.joy.toUp()) {
        app_selection_.moveUp(context.display);
    }
}

App* Menu::getSelectedApp() {
    uint8_t selectedIdx = app_selection_.getSelection();
    if (selectedIdx < apps_.size()) {
        return apps_[selectedIdx];
    }
    return nullptr;
}


void Menu::renderScreenshot(Display& display) {}

void Menu::prepareScreenshot() {}

void Menu::finishScreenshot() {}