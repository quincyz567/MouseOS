#include "display.h"
#include <SPI.h>
#include <algorithm>


Display::Display(Adafruit_ST7735& tft) : tft_(tft), segmented_canvas_(16) {}


void Display::run() {
    if (!dirty_ || !render_callback_) return;

    dirty_ = false;

    for (int i = 0; i < 8; i++) {
        segmented_canvas_.setY_offset(i * 16);
        segmented_canvas_.clearDisplay();

        render_callback_(*this);

        tft_.drawRGBBitmap(
            0, i * 16,
            segmented_canvas_.getBuffer(),
            160, 16
        );
    }
}
