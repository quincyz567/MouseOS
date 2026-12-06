#pragma once
#include "../drivers/display.h"
#include "view.h"

class TextView : public View {
  public:
    TextView(uint8_t x, uint8_t y, uint8_t size,
             uint16_t color);

    TextView(uint8_t x, uint8_t y, uint8_t size,
             uint16_t color, uint16_t bgColor);

    TextView(uint8_t x, uint8_t y, uint8_t size,
             uint16_t color, uint16_t bgColor,
             bool isVisible);

    void setText(const String& text);

    void render(Display& display);

  private:
    uint16_t color_;

    uint16_t bgColor_;

    uint8_t textSize_;

    bool textWrap_;

    String text_;
};
