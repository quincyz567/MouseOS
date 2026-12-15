#include "view.h"
#include <cstdint>

View::View() : x_(0), y_(0), isVisible_(true) {}

View::View(uint8_t x, uint8_t y, bool isVisible)
    : View(x, y, 0, 0, isVisible) {}

View::View(uint8_t x, uint8_t y, uint8_t x_end, uint8_t y_end, bool isVisible)
    : View(x, y, x_end, y_end, 1, 1, isVisible) {}

View::View(uint8_t x, uint8_t y, uint8_t x_end, uint8_t y_end, uint8_t up_down_padding, uint8_t left_right_padding, bool isVisible)
    : x_(x), y_(y), x_end_(x_end), y_end_(y_end), up_down_padding_(up_down_padding), left_right_padding_(left_right_padding), isVisible_(isVisible) {}


View::View(uint8_t y, bool isVisible)
    : View(y, 0, 0, isVisible) {}

View::View(uint8_t y, uint8_t x_end, uint8_t y_end, bool isVisible)
    : View(y, x_end, y_end, 1, 1, isVisible) {}

View::View(uint8_t y, uint8_t x_end, uint8_t y_end, uint8_t up_down_padding, uint8_t left_right_padding, bool isVisible)
    : y_(y), x_end_(x_end), y_end_(y_end), up_down_padding_(up_down_padding), left_right_padding_(left_right_padding), isVisible_(isVisible) {}


void View::setIsVisible(bool isVisible) {
    isVisible_ = isVisible;
}