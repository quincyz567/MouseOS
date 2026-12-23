#pragma once
#include "app_context.h"
#include <Adafruit_GFX.h>

class App {
  public:
    explicit App(const char* app_name) : app_name_(app_name) {}
    explicit App(const char* app_name, uint16_t bgColor) : app_name_(app_name), bgColor_(bgColor) {}

    virtual void start(AppContext& context) = 0;
    virtual void run(AppContext& context) = 0;
    virtual void stop(AppContext& context) = 0;

    virtual void renderScreenshot(Display& display) = 0;
    virtual void prepareScreenshot() {}
    virtual void finishScreenshot() {}

    virtual bool requireButtonLock() const { return false; }

    const char* get_app_name() const { return app_name_; }

    uint16_t getBgColor() const { return bgColor_; }

  protected:
    const char* const app_name_;

    uint16_t bgColor_ = ST7735_BLACK;
};