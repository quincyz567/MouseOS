#include "display.h"
#include <SPI.h>

Display::Display() {}


Adafruit_ST7735& Display::getDisplay() {
  return display;
}

void Display::init() {

  analogWriteFrequency(backlight_pin, 1000);
  analogWrite(backlight_pin, 255);


  SPI.begin(SCK_pin, -1, MOSI_pin, CS_pin);

  display.initR();
}

void Display::setBrightness(double brightness) {
  analogWrite(backlight_pin, brightness * 255);
}
