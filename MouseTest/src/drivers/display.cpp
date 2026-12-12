#include "display.h"
#include <SPI.h>
#include <algorithm>

Display::Display() {}

Adafruit_ST7735& Display::getDisplay() {
    return display;
}

void Display::init() {

    analogWriteFrequency(kBacklightPin, 1000);
    analogWrite(kBacklightPin, 255);

    SPI.begin(kSckPin, -1, kMosiPin, kCsPin);

    display.initR();

    display.setRotation(1);
    display.fillScreen(ST77XX_BLACK);
}

void Display::setBrightness(float brightness) {
    brightness_ = std::clamp(brightness, 0.0f, 1.0f);
    if (!is_screen_off_) {
        analogWrite(kBacklightPin, brightness_ * 255);
    }
}

void Display::switchScreenState() {
    if (is_screen_off_) {
        analogWrite(kBacklightPin, brightness_ * 255);
    } else {
        analogWrite(kBacklightPin, 0);
    }
    is_screen_off_ = !is_screen_off_;
}

float Display::getBrightness() const {
    return brightness_;
}

void Display::clearRegion(uint8_t x0, uint8_t y0, uint8_t w, uint8_t h) {
    display.fillRect(x0, y0, w, h, ST7735_BLACK);
}