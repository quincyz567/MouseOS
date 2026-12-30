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

AppManager::AppManager(AppContext& app_context, Menu& menu, const std::array<Widget*, 3>& widgets)
    : app_context_(app_context), menu_(menu), widgets_(widgets), active_apps_(&menu) {}

void AppManager::startApp(App& app) {
    clear_active_app();
    clearDisplay(app_context_.display, app.getBgColor());

    active_apps_ = &app;
    active_apps_->start();
    // clock_app_.start(app_context_, app.getBgColor());
    renderWidget(app_context_.display);
}

void AppManager::run() {
    active_apps_->run();
    for (const auto& widget : widgets_) {
        widget->run(app_context_);
    }
}

void AppManager::screenshot() {

    // We get ram details and release resources
    Serial.println("Just before we release resource (mainly tcp): ");
    printMemInfo();

    active_apps_->prepareScreenshot();

    // Check if resource releasing is effective lol
    Serial.println("After we release resource: ");
    printMemInfo();

    {
        // Try to allocate buffer
        SegmentedGFX segmented_gfx;

        if (!segmented_gfx.getBuffer()) {
            Serial.println("Insufficient memory!");
            printMemInfo();
        } else {

            Display canvas_display(segmented_gfx);

            auto getRow = [&](unsigned y) -> const uint16_t* {
                // only render when y == 0 or y == 64
                if (y % 64 == 0) {
                    segmented_gfx.setY_offset(y);
                    segmented_gfx.clearDisplay();
                    render(canvas_display);
                }

                return segmented_gfx.getBuffer() + (y % 64) * 160;
            };

            // Export to PNG format
            svpng(Serial, 160, 128, getRow, 0);

        }
    }

    // We are done!

    active_apps_->finishScreenshot();
}

bool AppManager::in_menu() {
    return active_apps_ == &menu_;
}

// We do not really use it separately, we have unify this function into startApp
void AppManager::switch_app(App& app) {
    active_apps_ = &app;
}

void AppManager::clear_active_app() {
    active_apps_->stop();
}

void AppManager::renderWidget(Display& display) {
    for (const auto& widget : widgets_) {
        widget->render(display, active_apps_->getBgColor());
    }
}

void AppManager::clearDisplay(Display& display, uint16_t bgColor) {
    display.clearRegion(0, 0, 160, 128, bgColor);
}

const char* AppManager::getActiveAppName() const {
    return active_apps_->get_app_name();
}

void AppManager::render(Display& display) {
    // Render screenshot
    active_apps_->renderScreenshot(display);
    for (const auto& widget : widgets_) {
        widget->renderScreenshot(display);
    }
}