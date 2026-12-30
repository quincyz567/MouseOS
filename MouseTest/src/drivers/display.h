#pragma once
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include "segmented_gfx.h"

class Display {
  public:

    explicit Display(Adafruit_ST7735& tft);


    using RenderCallback = void (*)(Display&);

    void setRenderCallback(RenderCallback callback) { render_callback_ = callback; }

    SegmentedGFX& getDisplay() { return segmented_canvas_; }

    void run();

    void requestRefresh() { dirty_ = true; }


    uint8_t getWidth() const { return tft_.width(); }
    uint8_t getHeight() const { return tft_.height(); }

  private:
    
    bool dirty_ = false;

    RenderCallback render_callback_ = nullptr;

    Adafruit_ST7735& tft_;

    SegmentedGFX segmented_canvas_;


};