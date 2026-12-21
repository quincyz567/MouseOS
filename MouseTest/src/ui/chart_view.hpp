#pragma once
#include "../drivers/display.h"
#include "../utility.h"
#include "view.h"
#include <algorithm>
#include <stdexcept>

// T is data type

inline constexpr size_t N = 390;

template <typename T>
class ChartView : public View {
  public:
    ChartView(uint8_t x0, uint8_t y0, uint16_t color, uint16_t bgColor, uint8_t dash_gap,
              uint8_t up_down_padding, uint8_t left_right_padding, const std::vector<T>& data)
        : ChartView(x0, y0, 159, 127,
                    true, color, bgColor, dash_gap,
                    up_down_padding, left_right_padding, data) {}

    ChartView(uint8_t x0, uint8_t y0,
              uint8_t x1, uint8_t y1, uint16_t color, uint16_t bgColor, uint8_t dash_gap,
              uint8_t up_down_padding, uint8_t left_right_padding, const std::vector<T>& data)
        : ChartView(x0, y0, x1, y1,
                    true, color, bgColor, dash_gap,
                    up_down_padding, left_right_padding, data) {};

    ChartView(uint8_t x0, uint8_t y0,
              uint8_t x1, uint8_t y1,
              bool isVisible, uint16_t color, uint16_t bgColor, uint8_t dash_gap,
              uint8_t up_down_padding, uint8_t left_right_padding, const std::vector<T>& data)
        : View(x0, y0, x1, y1,
               up_down_padding, left_right_padding,
               isVisible),
          color_(color), bgColor_(bgColor), dash_gap_(dash_gap), data_(data) {};

    void setColor(uint16_t color) {
        color_ = color;
    }


    void drawDash(Display& display) {
        for (uint8_t y = y_ + dash_gap_; y <= y_end_; y += dash_gap_) {
            display.getDisplay().drawFastHLine(x_, y, x_end_ - x_ + 1, ST7735_DARKGRAY);
        }
    }


    void render(Display& display) {

        if (data_.empty()) {
            Serial.println("Fucking empty data!");
            return;
        }
            

        Serial.println(__LINE__);


        if (!isVisible_) {
            Serial.println("Fucking not visible!");
            return;
        }
            

        Serial.println(__LINE__);

        drawDash(display);

        // display.getDisplay().drawRect(x_, y_,
        //                               x_end_ - x_ + 1,
        //                               y_end_ - y_ + 1,
        //                               color_);

        Serial.println(__LINE__);


        auto [minIt, maxIt] = std::minmax_element(data_.begin(), data_.end());
        currMin_ = *minIt;
        currMax_ = *maxIt;

        Serial.println(__LINE__);

        renderHelper(display);
    }


    // TODO Refactoring...
    /*
    void renderIncremental(Display& display, const std::vector<T>& data) {
        // if (history_.size() >= N)
        //     throw std::length_error("ChartView: full vector");

        if (!isVisible_)
            return;

        if (history_.empty()) {
            display.getDisplay().drawRect(x_, y_,
                                          x_end_ - x_ + 1,
                                          y_end_ - y_ + 1,
                                          color_);
            history_.push_back(data);
            currMin_ = data;
            currMax_ = data;
            uint8_t scaled = y_ + 1 * (y_end_ - y_);
            prevScaled_ = scaled;
            return;
        }

        // TODO
        // New data now on history_, which is rendered by helper
        history_.push_back(data);
        if (data < currMin_) {
            currMin_ = data;
            rerender(display);
        } else if (data > currMax_) {
            currMax_ = data;
            rerender(display);
            // No need rerender, just incrementally drawing this line segment
        } else {
            float norm = (currMax_ == currMin_) ? (1) : 1 - (data - currMin_) * 1.0f / (currMax_ - currMin_);
            uint8_t scaled = y_ + 1 + up_down_padding_ + norm * (y_end_ - y_ - 2 - 2 * up_down_padding_);

            size_t i = history_.size() - 1;
            display.getDisplay().drawLine(x_ + 1 + left_right_padding_ + ((i - 1) * (x_end_ - x_ - 2 - 2 * left_right_padding_) / (N - 1)),
                                          prevScaled_,
                                          x_ + 1 + left_right_padding_ + (i * (x_end_ - x_ - 2 - 2 * left_right_padding_) / (N - 1)),
                                          scaled, color_);

            prevScaled_ = scaled;
        }
    }
    */


    void clearChart(Display& display) {
        display.clearRegion(x_ + 1, y_ + 1, x_end_ - x_ + 1, y_end_ - y_ + 1, bgColor_);
    }

  private:
    // TODO Refactoring...
    /*
    void rerender(Display& display, const std::vector<T>& data) {
        clearChart(display);
        renderHelper(display, data);
    }
    */

    // Helper function: render chart based on data stored in history
    void renderHelper(Display& display) {

        for (size_t i = 0; i < data_.size(); ++i) {
            const T& curr_data = data_[i];

            float norm = (currMax_ == currMin_) ? (1) : 1 - (curr_data - currMin_) * 1.0f / (currMax_ - currMin_);
            uint8_t scaled = y_ + 1 + up_down_padding_ + norm * (y_end_ - y_ - 2 - 2 * up_down_padding_);

            if (i == 0) {
                prevScaled_ = scaled;
                continue;
            }

            display.getDisplay().drawLine(x_ + 1 + left_right_padding_ + ((i - 1) * (x_end_ - x_ - 2 - 2 * left_right_padding_) / (N - 1)),
                                          prevScaled_,
                                          x_ + 1 + left_right_padding_ + (i * (x_end_ - x_ - 2 - 2 * left_right_padding_) / (N - 1)),
                                          scaled, color_);

            prevScaled_ = scaled;
        }
        rendered_count_ = data_.size();
    }

  private:

    uint16_t color_ = ST7735_WHITE;

    uint16_t bgColor_ = ST7735_BLACK;

    uint8_t dash_gap_;

    T currMax_;
    T currMin_;

    size_t rendered_count_ = 0;

    uint8_t prevScaled_ = 0;

    const std::vector<T>& data_;

    
};