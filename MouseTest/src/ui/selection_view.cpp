#include "selection_view.h"
#include "../utility.h"
#include "../drivers/png_encoder.h"

SelectionView::SelectionView(uint8_t x, uint8_t y,
                             uint8_t x_end, uint8_t y_end,
                             bool large_font_,
                             uint8_t items_gap, const std::vector<String>& items)
    : View(x, y, x_end, y_end, true),
      large_font_(large_font_), items_gap_(items_gap), items_(items) {

    uint8_t font_height = (large_font_ ? 16 : 8);
    page_capacity_ = (y_end - y_ + 1 + items_gap_) / (font_height + items_gap_);

    text_views_.reserve(page_capacity_);
    for (size_t i = 0; i < page_capacity_; ++i) {
        text_views_.push_back(TextView(x_ + 10,
                                       y_ + i * (font_height + items_gap_) + 10,
                                       (large_font_ + 1),
                                       ST7735_WHITE, BIOS_BLUE));
    }
}

void SelectionView::screenshot() {
    GFXcanvas16 canvas(160, 128);
    if (!canvas.getBuffer()) {
        Serial.println("Insufficient memory!");
        printMemInfo();
    } else {
        Display canvas_display(canvas);

        // Render screenshot
        canvas.fillScreen(BIOS_BLUE);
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

void SelectionView::render(Display& display) {
    display.getDisplay().drawRect(x_, y_, x_end_ - x_ + 1, y_end_ - y_ + 1, ST7735_WHITE);
    renderList(display);
    select(display, 0);
}

void SelectionView::renderArrow(Display& display) {
    // display.getDisplay().fillTriangle(, ST7735_GRAY);
}

void SelectionView::moveUp(Display& display) {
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

void SelectionView::moveDown(Display& display) {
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
void SelectionView::renderList(Display& display) {

    uint8_t i = 0;
    for (auto& text : text_views_) {
        text.setBgColor(BIOS_BLUE);
        if (curr_page_ * page_capacity_ + i >= items_.size()) {
            text.render(display, "");
        } else {
            text.render(display, items_[curr_page_ * page_capacity_ + i]);
        }
        i++;
    }
}

void SelectionView::updateBgColor(Display& display, bool is_up) {
    if (is_up) {
        unSelect(display, curr_page_selected_idx_ + 1);
    } else {
        unSelect(display, curr_page_selected_idx_ - 1);
    }

    select(display, curr_page_selected_idx_);
}

void SelectionView::unSelect(Display& display, uint8_t idx) {
    text_views_[idx].setBgColor(BIOS_BLUE);
    text_views_[idx].render(display, items_[curr_page_ * page_capacity_ + idx]);
}

void SelectionView::select(Display& display, uint8_t idx) {
    text_views_[idx].setBgColor(BIOS_RED);
    text_views_[idx].render(display, items_[curr_page_ * page_capacity_ + idx]);
}

uint8_t SelectionView::getSelection() {
    return selected_idx_;
}