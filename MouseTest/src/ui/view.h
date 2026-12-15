#pragma once
#include <cstdint>

class View {
  public:
    enum class Alignment {
        LEFT,
        CENTER,
        RIGHT
    };

  public:
    View();

    View(uint8_t x, uint8_t y, bool isVisible);

    View(uint8_t x, uint8_t y,
         uint8_t x_end, uint8_t y_end,
         bool isVisible);

    View(uint8_t x, uint8_t y, uint8_t x_end, uint8_t y_end,
         uint8_t up_down_padding, uint8_t left_right_padding,
         bool isVisible);

    void setAlignment(Alignment aln);

    void setIsVisible(bool isVisible);

  protected:
    uint8_t x_ = 0;
    uint8_t y_ = 0;

    uint8_t x_end_ = 0;
    uint8_t y_end_ = 0;

    Alignment aln_ = Alignment::LEFT;

    // Outside padding or inside padding
    // depend on specific view types
    uint8_t up_down_padding_ = 0;

    uint8_t left_right_padding_ = 0;

    bool isVisible_ = true;
};