#include "selection_view.h"
#include "../utility.h"
#include "../drivers/png_encoder.h"

template <typename Container>
SelectionView<Container>::SelectionView(uint8_t x, uint8_t y,
                             uint8_t x_end, uint8_t y_end,
                             bool large_font_, uint16_t bgColor, uint16_t selectedBgColor,
                             uint8_t items_gap, const Container& items)
    : View(x, y, x_end, y_end, true),
      large_font_(large_font_), bgColor_(bgColor), selectedBgColor_(selectedBgColor), 
      items_gap_(items_gap), items_(items) {

    uint8_t font_height = (large_font_ ? 16 : 8);
    page_capacity_ = (y_end - y_ + 1 + items_gap_) / (font_height + items_gap_);

    text_views_.reserve(page_capacity_);
    for (size_t i = 0; i < page_capacity_; ++i) {
        text_views_.push_back(TextView(x_,
                                       y_ + i * (font_height + items_gap_),
                                       (large_font_ + 1),
                                       ST7735_WHITE, bgColor));
    }
}

template <typename Container>
void SelectionView<Container>::screenshot() {
    GFXcanvas16 canvas(160, 128);
    if (!canvas.getBuffer()) {
        Serial.println("Insufficient memory!");
        printMemInfo();
    } else {
        Display canvas_display(canvas);

        // Render screenshot
        canvas.fillScreen(bgColor_);
        render(canvas_display);


        // TEST: REMOVE BEFORE DEPLOY
        // app_context_.display.clearRegion(0, 0, 160, 128);
        // delay(2000);
        // app_context_.display.getDisplay().drawRGBBitmap(0, 0, canvas.getBuffer(), canvas.width(), canvas.height());
        // delay(10000);

        // Export to PNG format
        svpng(Serial, 160, 128, canvas.getBuffer(), 0);
    }
}

template <typename Container>
void SelectionView<Container>::render(Display& display) {
    renderList(display);
    select(display, curr_page_selected_idx_);
}

template <typename Container>
void SelectionView<Container>::renderArrow(Display& display) {
    // display.getDisplay().fillTriangle(, ST7735_GRAY);
}

template <typename Container>
void SelectionView<Container>::moveUp(Display& display) {
    if (selected_idx_ > 0) {
        --selected_idx_;
        if (curr_page_selected_idx_ == 0) {
            curr_page_selected_idx_ = page_capacity_ - 1;
            --curr_page_;
            renderList(display);
            select(display, curr_page_selected_idx_);
        } else {
            --curr_page_selected_idx_;
            // update foreground color
            updateBgColor(display, true);
        }
    }
}

template <typename Container>
void SelectionView<Container>::moveDown(Display& display) {
    if (selected_idx_ < items_.size() - 1) {
        ++selected_idx_;
        if (curr_page_selected_idx_ == page_capacity_ - 1) {
            curr_page_selected_idx_ = 0;
            ++curr_page_;
            renderList(display);
            select(display, curr_page_selected_idx_);
        } else {
            ++curr_page_selected_idx_;
            // update foreground color
            updateBgColor(display, false);
        }
    }
}

// ONLY render text without any selection highlighted
template <typename Container>
void SelectionView<Container>::renderList(Display& display) {

    uint8_t i = 0;
    for (auto& text : text_views_) {
        text.setBgColor(bgColor_);
        if (curr_page_ * page_capacity_ + i >= items_.size()) {
            text.render(display, "");
        } else {
            text.render(display, items_[curr_page_ * page_capacity_ + i]);
        }
        i++;
    }
}

template <typename Container>
void SelectionView<Container>::updateBgColor(Display& display, bool is_up) {
    if (is_up) {
        unSelect(display, curr_page_selected_idx_ + 1);
    } else {
        unSelect(display, curr_page_selected_idx_ - 1);
    }

    select(display, curr_page_selected_idx_);
}

template <typename Container>
void SelectionView<Container>::unSelect(Display& display, uint8_t idx) {
    text_views_[idx].setBgColor(bgColor_);
    text_views_[idx].render(display, items_[curr_page_ * page_capacity_ + idx]);
}


template <typename Container>
void SelectionView<Container>::select(Display& display, uint8_t idx) {
    text_views_[idx].setBgColor(selectedBgColor_);
    text_views_[idx].render(display, items_[curr_page_ * page_capacity_ + idx]);
}

template <typename Container>
uint8_t SelectionView<Container>::getSelection() const {
    return selected_idx_;
}