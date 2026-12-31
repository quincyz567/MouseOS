#pragma once
#include "app_context.h"
#include <Adafruit_GFX.h>

class App {
  public:
    explicit App(const char* app_name, AppContext& context) : app_name_(app_name), context_(context) {}
    explicit App(const char* app_name, uint16_t bgColor, AppContext& context) : app_name_(app_name), bgColor_(bgColor), context_(context) {}

    virtual void start() = 0;
    virtual void run() = 0;
    virtual void stop() = 0;

    virtual void render(Display& display) = 0;
    virtual void prepareScreenshot() {}
    virtual void finishScreenshot() {}

    // Override with returning true when needed
    virtual bool requireButtonLock() const { return false; }

    const char* get_app_name() const { return app_name_; }

    uint16_t getBgColor() const { return bgColor_; }

  protected:

    const char* const app_name_;

    uint16_t bgColor_ = ST7735_BLACK;


    AppContext& context_;
};