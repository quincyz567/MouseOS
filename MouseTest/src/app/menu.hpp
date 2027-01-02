#pragma once
#include "menu.h"
#include "app_context.h"

template <size_t N>
Menu<N>::Menu(const std::array<App*, N>& apps, AppContext& context) : App("Menu", BIOS_BLUE, context), apps_(apps) {}

template <size_t N>
void Menu<N>::start() {
    context_.display.requestRefresh();
}

template <size_t N>
void Menu<N>::run() {
    if (context_.joy.toDown()) {
        app_selection_.moveDown(context_.display);
        context_.display.requestRefresh();
    } else if (context_.joy.toUp()) {
        app_selection_.moveUp(context_.display);
        context_.display.requestRefresh();
    }
}

template <size_t N>
void Menu<N>::stop() {}

template <size_t N>
App* Menu<N>::getSelectedApp() {
    uint8_t selectedIdx = app_selection_.getSelection();
    if (selectedIdx < apps_.size()) {
        return apps_[selectedIdx];
    }
    return nullptr;
}

template <size_t N>
void Menu<N>::render(Display& display) {
    display.getDisplay().fillScreen(bgColor_);
    app_selection_.render(display);
    title_.render(display, "MouseOS");
    display.getDisplay().drawFastHLine(5, 28, 150, ST7735_WHITE);
}

template <size_t N>
void Menu<N>::prepareScreenshot() {}


template <size_t N>
void Menu<N>::finishScreenshot() {}