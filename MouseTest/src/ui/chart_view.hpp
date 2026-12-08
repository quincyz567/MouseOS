#pragma once
#include "../drivers/display.h"
#include "../utility.h"
#include "view.h"
#include <algorithm>
#include <stdexcept>

// T is data type
// N is the maximum number of data stored

template <typename T, size_t N>
class ChartView : public View {
  public:
    ChartView(uint8_t x0, uint8_t y0, uint16_t color,
              uint8_t up_down_padding, uint8_t left_right_padding)
        : ChartView(x0, y0, 159, 127,
                    true, color,
                    up_down_padding, left_right_padding) {}

    ChartView(uint8_t x0, uint8_t y0,
              uint8_t x1, uint8_t y1, uint16_t color,
              uint8_t up_down_padding, uint8_t left_right_padding)
        : ChartView(x0, y0, x1, y1,
                    true, color,
                    up_down_padding, left_right_padding) {};

    ChartView(uint8_t x0, uint8_t y0,
              uint8_t x1, uint8_t y1,
              bool isVisible, uint16_t color,
              uint8_t up_down_padding, uint8_t left_right_padding)
        : View(x0, y0, x1, y1,
               up_down_padding, left_right_padding,
               isVisible),
          color_(color) {
        history_.reserve(N);
    };

    void setColor(uint16_t color) {
        color_ = color;
    }

    void render(Display& display, const std::vector<T>& vec) {

        if (vec.empty())
            throw std::length_error("ChartView: empty vector");

        if (!isVisible_)
            return;

        display.getDisplay().drawRect(x_, y_,
                                      x_end_ - x_ + 1,
                                      y_end_ - y_ + 1,
                                      color_);

        history_ = vec;

        auto [minIt, maxIt] = std::minmax_element(vec.begin(), vec.end());
        currMin_ = *minIt;
        currMax_ = *maxIt;

        renderHelper(display);
    }

    void renderIncremental(Display& display, const T& data) {
        if (history_.size() >= N)
            throw std::length_error("ChartView: full vector");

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

    void clearChart(Display& display) {
        display.clearRegion(x_ + 1, y_ + 1, x_end_ - 1, y_end_ - 1);
    }

  private:
    void rerender(Display& display) {
        clearChart(display);
        renderHelper(display);
    }

    // Helper function: render chart based on data stored in history
    void renderHelper(Display& display) {
        for (size_t i = 0; i < history_.size(); ++i) {
            const T& data = history_[i];

            float norm = (currMax_ == currMin_) ? (1) : 1 - (data - currMin_) * 1.0f / (currMax_ - currMin_);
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
    }

  private:
    uint16_t color_;

    std::vector<T> history_;

    T currMax_;
    T currMin_;

    uint8_t prevScaled_ = 0;
};