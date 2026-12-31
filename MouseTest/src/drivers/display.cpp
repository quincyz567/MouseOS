#include "display.h"
#include <SPI.h>
#include <algorithm>


Display::Display(Adafruit_ST7735& tft) : tft_(tft), segmented_canvas_(kBufferSize) {}


void Display::run() {
    if (!dirty_ || !render_callback_) return;

    dirty_ = false;

    for (int i = 0; i < getHeight() / kBufferSize; i++) {
        segmented_canvas_.setY_offset(i * kBufferSize);
        segmented_canvas_.clearDisplay();

        render_callback_(*this);

        tft_.drawRGBBitmap(
            0, i * kBufferSize,
            segmented_canvas_.getBuffer(),
            160, kBufferSize
        );
    }
}
