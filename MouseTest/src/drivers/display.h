#pragma once
#include <Adafruit_ST7735.h>
#include <SPI.h>

class Display {
  public:

    explicit Display(Adafruit_GFX& target);

    Adafruit_GFX& getDisplay() { return display_; }

    void clearRegion(uint8_t x0, uint8_t y0, uint8_t w, uint8_t h, uint8_t bgColor);

    uint8_t getWidth() const { return display_.width(); }
    uint8_t getHeight() const { return display_.height(); }

  private:

    Adafruit_GFX& display_;
    
    

};