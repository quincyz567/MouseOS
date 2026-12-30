#pragma once
#include <Adafruit_GFX.h>

class SegmentedGFX : public Adafruit_GFX {
  public:
    SegmentedGFX(uint16_t height) : Adafruit_GFX(160, 128), canvas_(160, height) {}

    void setY_offset(int16_t offset) { y_offset_ = offset; }

    void drawPixel(int16_t x, int16_t y,
                   uint16_t color) override;

    uint16_t* getBuffer() { return canvas_.getBuffer(); }

    void clearDisplay() override { canvas_.fillScreen(0x0000); }


  private:
    GFXcanvas16 canvas_;

    int16_t y_offset_ = 0;
};