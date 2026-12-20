#pragma once
#include "app_context.h"
#include <Adafruit_GFX.h>

class App {
  public:

    explicit App(const char* app_name) : app_name_(app_name) {}
    virtual void start(AppContext& context) = 0;
    virtual void run(AppContext& context) = 0;
    virtual void stop(AppContext& context) {}

    virtual void renderScreenshot(Display& display) = 0;

    virtual void prepareScreenshot() = 0;
    virtual void finishScreenshot() = 0;

    const char* get_app_name() const { return app_name_; }

  private:
    const char* const app_name_;
};