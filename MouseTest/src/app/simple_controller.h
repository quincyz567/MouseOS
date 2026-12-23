#pragma once
#include "../ui/text_view.h"
#include "../ui/view.h"
#include "app.h"
#include "USB.h"
#include "USBHIDGamepad.h"
#include <cstdint>

class SimpleController : public App {
  public:
    SimpleController();

    void start(AppContext& context) override;
    void run(AppContext& context) override;
    void stop(AppContext& context) override;

    void initUSB();

    void render(Display& display);
    void renderScreenshot(Display& display) override;

    bool requireButtonLock() const override { return true; }


  private:
    TextView title_{64, 1, ST7735_WHITE, View::Alignment::LEFT, 0};

    USBHIDGamepad gamepad_;

    uint32_t lastMotionTime_ = 0;
    uint32_t motionButtons_ = 0;

};