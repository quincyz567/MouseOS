#include "text_view.h"
#include "../drivers/display.h"
#include "view.h"

TextView::TextView(uint8_t x, uint8_t y, uint8_t size,
                   uint16_t color)
    : TextView(x, y, size, color, ST7735_BLACK, true) {}

TextView::TextView(uint8_t x, uint8_t y, uint8_t size,
                   uint16_t color, uint16_t bgColor)
    : TextView(x, y, size, color, bgColor, true) {}

TextView::TextView(uint8_t x, uint8_t y,
                   uint8_t textSize, uint16_t color,
                   uint16_t bgColor, bool isVisible)
    : View(x, y, isVisible),
      color_(color),
      bgColor_(bgColor),
      textSize_(textSize),
      textWrap_(true),
      bound_({x, y, 0, 0}) {
}

TextView::TextView(uint8_t y, uint8_t size,
                   uint16_t color, Alignment aln, int8_t x_offset)
    : TextView(y, size, color, ST7735_BLACK, true, aln, x_offset) {}

TextView::TextView(uint8_t y, uint8_t size,
                   uint16_t color, uint16_t bgColor, Alignment aln, int8_t x_offset)
    : TextView(y, size, color, bgColor, true, aln, x_offset) {}

TextView::TextView(uint8_t y,
                   uint8_t textSize, uint16_t color,
                   uint16_t bgColor, bool isVisible, Alignment aln, int8_t x_offset)
    : View(y, isVisible),
      color_(color),
      bgColor_(bgColor),
      textSize_(textSize),
      textWrap_(true),
      bound_({0, 0, 0, 0}), aln_(aln), x_offset_(x_offset) {
}

void TextView::setAlignment(Alignment aln) {
    aln_ = aln;
}


void TextView::setColor(uint16_t color) {
    color_ = color;
}

void TextView::setBgColor(uint16_t color) {
    bgColor_ = color;
}

void TextView::clear(Display& display) {
    display.clearRegion(bound_.x1, bound_.y1, bound_.w, bound_.h, bgColor_);
}

void TextView::render(Display& display, const String& text) {
    if (!isVisible_)
        return;

    uint8_t starting_x = x_;
    TextBound measurement;

    auto& d = display.getDisplay();
    clear(display);

    d.setTextColor(color_, bgColor_);
    d.setTextSize(textSize_);
    d.setTextWrap(textWrap_);

    switch (aln_) {
        case Alignment::LEFT: {
            starting_x += x_offset_;
            break;
        }

        case Alignment::CENTER: {
            display.getDisplay().getTextBounds(text, 0, 0, &measurement.x1, &measurement.y1, &measurement.w, &measurement.h);
            starting_x = ((display.getWidth() - measurement.w) / 2) + x_offset_ + textSize_;
            break;
        }

        case Alignment::RIGHT: {
            display.getDisplay().getTextBounds(text, 0, 0, &measurement.x1, &measurement.y1, &measurement.w, &measurement.h);
            starting_x = display.getWidth() - measurement.w + x_offset_ + textSize_;
            break;
        }

        case Alignment::CUSTOM: {
            break;
        }
    }

    d.setCursor(starting_x, y_);

    

    display.getDisplay().getTextBounds(text, starting_x, y_, &bound_.x1, &bound_.y1, &bound_.w, &bound_.h);

    d.print(text);
    
}