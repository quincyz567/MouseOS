#include "app_manager.h"
#include "../utility.h"
#include "app.h"
#include "app_context.h"
#include <Adafruit_GFX.h>
#include <vector>
#include "../drivers/png_encoder.h"


AppManager::AppManager(AppContext& app_context) : app_context_(app_context) {}


void AppManager::screenshot() {

    // We get ram details and release resources
    // Serial.println("Just before we release resource (mainly tcp): ");
    // printMemInfo();
    for (const auto& app : active_apps_) {
        app->prepareScreenshot();
    }

    // Check if resource releasing is effective lol
    // Serial.println("After we release resource: ");
    // printMemInfo();

    {
        // Try to allocate buffer
        GFXcanvas16 canvas(160, 128);
        if (!canvas.getBuffer()) {
            Serial.println("Insufficient memory!");
            printMemInfo();
        } else {
            Display canvas_display(canvas);

            // Render screenshot
            for (const auto& app : active_apps_) {
                app->renderScreenshot(canvas_display);
            }

            // TEST: REMOVE BEFORE DEPLOY
            // app_context_.display.clearRegion(0, 0, 160, 128);
            // delay(2000);
            // app_context_.display.getDisplay().drawRGBBitmap(0, 0, canvas.getBuffer(), canvas.width(), canvas.height());
            // delay(10000);



            // Export to PNG format
            svpng(Serial, 160, 128, canvas.getBuffer(), 0);
        }

        
    }

    // We are done!

    for (const auto& app : active_apps_) {
        app->finishScreenshot();
    }
}

void AppManager::run(AppContext& app_context) {
    for (const auto& app : active_apps_) {
        app->run(app_context);
    }
}

void AppManager::startApp(App& app, AppContext& app_context) {
    active_apps_.push_back(&app);
    app.start(app_context);
}