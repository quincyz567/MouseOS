#include "display.h"
#include <SPI.h>
#include <algorithm>

Display::Display(Adafruit_GFX& target) : display_(target) {}


void Display::clearRegion(uint8_t x0, uint8_t y0, uint8_t w, uint8_t h, uint8_t bgColor) {
    display_.fillRect(x0, y0, w, h, bgColor);
}