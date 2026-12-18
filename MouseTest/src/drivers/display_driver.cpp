#include "display_driver.h"
#include <SPI.h>
#include <algorithm>


Adafruit_ST7735& DisplayDriver::getTFT() {
    return tft_;
}

void DisplayDriver::init() {

    analogWriteFrequency(kBacklightPin, 1000);
    analogWrite(kBacklightPin, 255);

    SPI.begin(kSckPin, -1, kMosiPin, kCsPin);

    tft_.initR();

    tft_.setRotation(1);
    tft_.fillScreen(ST77XX_BLACK);
}

void DisplayDriver::setBrightness(float brightness) {
    brightness_ = std::clamp(brightness, 0.0f, 1.0f);
    if (!is_screen_off_) {
        analogWrite(kBacklightPin, brightness_ * 255);
    }
}

void DisplayDriver::switchScreenState() {
    if (is_screen_off_) {
        analogWrite(kBacklightPin, brightness_ * 255);
    } else {
        analogWrite(kBacklightPin, 0);
    }
    is_screen_off_ = !is_screen_off_;
}

float DisplayDriver::getBrightness() const {
    return brightness_;
}