#include "menu.h"
#include "app_context.h"

Menu::Menu(const std::array<App*, 2>& apps) : App("Menu", BIOS_BLUE), apps_(apps) {}

void Menu::start(AppContext& context) {
    app_selection_.render(context.display);
    title_.render(context.display, "MouseOS");
    context.display.getDisplay().drawFastHLine(5, 30, 150, ST7735_WHITE);
}

void Menu::run(AppContext& context) {
    if (context.joy.toDown()) {
        app_selection_.moveDown(context.display);
    } else if (context.joy.toUp()) {
        app_selection_.moveUp(context.display);
    }
}

void Menu::stop(AppContext& context) {}

App* Menu::getSelectedApp() {
    uint8_t selectedIdx = app_selection_.getSelection();
    if (selectedIdx < apps_.size()) {
        return apps_[selectedIdx];
    }
    return nullptr;
}


void Menu::renderScreenshot(Display& display) {
    display.clearRegion(0, 0, display.getWidth(), display.getHeight(), bgColor_);
    app_selection_.render(display);
    title_.render(display, "MouseOS");
    display.getDisplay().drawFastHLine(5, 30, 150, ST7735_WHITE);
}

void Menu::prepareScreenshot() {}

void Menu::finishScreenshot() {}