#pragma once
#include "app_context.h"
#include <Adafruit_GFX.h>

class App {
  public:
    virtual void start(AppContext& context) = 0;
    virtual void run(AppContext& context) = 0;
    virtual void stop(AppContext& context) {}

    virtual void renderScreenshot(Display& display) = 0;

    virtual void prepareScreenshot() = 0;
    virtual void finishScreenshot() = 0;
};