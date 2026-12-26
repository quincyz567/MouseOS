#include "menu.h"
#include "app_context.h"

Menu::Menu(const std::array<App*, 3>& apps, AppContext& context) : App("Menu", BIOS_BLUE, context), apps_(apps) {}

void Menu::start() {
    app_selection_.render(context_.display);
    title_.render(context_.display, "MouseOS");
    context_.display.getDisplay().drawFastHLine(5, 30, 150, ST7735_WHITE);
}

void Menu::run() {
    if (context_.joy.toDown()) {
        app_selection_.moveDown(context_.display);
    } else if (context_.joy.toUp()) {
        app_selection_.moveUp(context_.display);
    }
}

void Menu::stop() {}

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