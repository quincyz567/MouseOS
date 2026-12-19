#pragma once
#include "../drivers/display.h"
#include "view.h"

struct TextBound {
    int16_t x1 = 0;
    int16_t y1 = 0;
    uint16_t w = 0;
    uint16_t h = 0;
};


class TextView : public View {
  public:
    TextView(uint8_t x, uint8_t y, uint8_t size,
             uint16_t color);

    TextView(uint8_t x, uint8_t y, uint8_t size,
             uint16_t color, uint16_t bgColor);

    TextView(uint8_t x, uint8_t y, uint8_t size,
             uint16_t color, uint16_t bgColor,
             bool isVisible);

    TextView(uint8_t y, uint8_t size,
             uint16_t color, Alignment aln, int8_t x_offset);

    TextView(uint8_t y, uint8_t size,
             uint16_t color, uint16_t bgColor,
             Alignment aln, int8_t x_offset);

    TextView(uint8_t y, uint8_t size,
             uint16_t color, uint16_t bgColor,
             bool isVisible, Alignment aln, int8_t x_offset);


    void setAlignment(Alignment aln);

    void setText(const String& text);

    void setColor(uint16_t color);

    void setBgColor(uint16_t color);

    void clear(Display& display);

    void render(Display& display, const String& text);

  private:
    uint16_t color_;

    uint16_t bgColor_;

    uint8_t textSize_;

    bool textWrap_;

    TextBound bound_;

    Alignment aln_ = Alignment::LEFT;

    // for LEFT, push x units to the right, must be positive
    // for CENTER, positive offset means push x units to the right, 
    // negative offset means push x units to the left
    // for RIGHT, push x units to the left, must be negative
    int8_t x_offset_ = 0;
};
