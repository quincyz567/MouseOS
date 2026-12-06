#include "display.h"
#include <SPI.h>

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

void Display::setBrightness(double brightness) {
    analogWrite(kBacklightPin, brightness * 255);
}

void Display::clearRegion(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
    display.fillRect(x0, y0, x1 - x0 + 1, y1 - y0 + 1, ST7735_BLACK);
}