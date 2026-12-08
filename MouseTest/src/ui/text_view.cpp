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
      textWrap_(true) {}

void TextView::setText(const String& text) {
    text_ = text;
}

void TextView::render(Display& display) {
    if (!isVisible_)
        return;

    auto& d = display.getDisplay();

    d.setCursor(x_, y_);
    d.setTextColor(color_, bgColor_);
    d.setTextSize(textSize_);
    d.setTextWrap(textWrap_);

    d.print(text_);
}