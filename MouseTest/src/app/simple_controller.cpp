#include "simple_controller.h"
#include "../drivers/button.h"
#include "../drivers/joystick.h"
#include "../drivers/motion_driver.h"
#include "USB.h"
#include "USBHIDGamepad.h"

SimpleController::SimpleController() : App("SimpleController") {}

void SimpleController::start(AppContext& context) {
    render(context.display);
}

void SimpleController::run(AppContext& context) {
    uint32_t buttons = 0;


    // SEND L
    if (context.motion.toUp()) {
        motionButtons_ = (1u << BUTTON_TL);
        lastMotionTime_ = millis();
    }

    // SEND R
    if (context.motion.toDown()) {
        motionButtons_ = (1u << BUTTON_TR);
        lastMotionTime_ = millis();
    }

    if (millis() - lastMotionTime_ < 50) {
        buttons |= motionButtons_;
    } else {
        motionButtons_ = 0;
    }

    // SEND A
    if (context.buttonA.isPressed()) {
        buttons |= (1u << BUTTON_A);
    }

    // SEND B
    if (context.buttonB.isPressed()) {
        buttons |= (1u << BUTTON_B);
    }

    gamepad_.send(context.joy.getX_INT8(), -context.joy.getY_INT8(), 0, 0, 0, 0,
                  HAT_CENTER, buttons);
}

void SimpleController::stop(AppContext& context) {
    gamepad_.send(0, 0, 0, 0, 0, 0, HAT_CENTER, 0);
}

void SimpleController::initUSB() {
    USB.VID(0x057E);
    USB.PID(0x2009);
    gamepad_.begin();
    USB.begin();
}

void SimpleController::renderScreenshot(Display& display) {
    render(display);
}

void SimpleController::render(Display& display) {
    title_.render(display, "Your simple controller is running!");
}
