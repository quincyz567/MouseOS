#pragma once
#include "app_manager.h"
#include "../drivers/png_encoder.h"
#include "../drivers/segmented_gfx.h"
#include "../utility.h"
#include "app.h"
#include "app_context.h"
#include <Adafruit_GFX.h>
#include <vector>

#include "clock.h"
#include "menu.h"

template <size_t N>
AppManager<N>::AppManager(AppContext& app_context, Menu<N>& menu, const std::array<Widget*, 3>& widgets)
    : app_context_(app_context), menu_(menu), widgets_(widgets), active_apps_(&menu) {}

template <size_t N>
void AppManager<N>::startApp(App& app) {
    clear_active_app();

    active_apps_ = &app;
    active_apps_->start();
    // clock_app_.start(app_context_, app.getBgColor());
    renderWidget(app_context_.display);
}

template <size_t N>
void AppManager<N>::run() {
    active_apps_->run();
    for (const auto& widget : widgets_) {
        widget->run(app_context_);
    }
}

template <size_t N>
void AppManager<N>::screenshot() {

    // We get ram details and release resources
    Serial.println("Just before we release resource (mainly tcp): ");
    printMemInfo();

    active_apps_->prepareScreenshot();

    // Check if resource releasing is effective lol
    Serial.println("After we release resource: ");
    printMemInfo();

    {
        // Try to allocate buffer
        // SegmentedGFX segmented_gfx(64);

        // if (!segmented_gfx.getBuffer()) {
        //     Serial.println("Insufficient memory!");
        //     printMemInfo();
        // } else {

        // }

        Display& display = app_context_.display;
        SegmentedGFX& canvas = display.getDisplay();

        auto getRow = [&](unsigned y) -> const uint16_t* {
            if (y % display.getBufferSize() == 0) {
                canvas.setY_offset(y);
                canvas.clearDisplay();
                render(display);
            }

            return canvas.getBuffer() + (y % display.getBufferSize()) * 160;
        };

        // Export to PNG format
        svpng(Serial, 160, 128, getRow, 0);
    }

    // We are done!

    active_apps_->finishScreenshot();
}

template <size_t N>
bool AppManager<N>::in_menu() {
    return active_apps_ == &menu_;
}


// We do not really use it separately, we have unify this function into startApp
template <size_t N>
void AppManager<N>::switch_app(App& app) {
    active_apps_ = &app;
}


template <size_t N>
void AppManager<N>::clear_active_app() {
    active_apps_->stop();
}


template <size_t N>
void AppManager<N>::renderWidget(Display& display) {
    for (const auto& widget : widgets_) {
        widget->render(display, active_apps_->getBgColor());
    }
}

template <size_t N>
const char* AppManager<N>::getActiveAppName() const {
    return active_apps_->get_app_name();
}

template <size_t N>
void AppManager<N>::render(Display& display) {
    active_apps_->render(display);
    for (const auto& widget : widgets_) {
        widget->render(display);
    }
}