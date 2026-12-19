#pragma once
#include "text_view.h"
#include "view.h"
#include <Arduino.h>
#include <vector>

class SelectionView : public View {
  public:
    SelectionView(uint8_t x, uint8_t y,
                  uint8_t x_end, uint8_t y_end,
                  bool large_font_,
                  uint8_t items_gap, const std::vector<String>& items);

    void renderArrow(Display& display);

    
    void render(Display& display);


    void moveUp(Display& display);

    void moveDown(Display& display);

    uint8_t getSelection();

    void screenshot();

  private:
    void updateBgColor(Display& display, bool is_up);

    void renderList(Display& display);

    void unSelect(Display& display, uint8_t idx);

    void select(Display& display, uint8_t idx);

  private:
    bool large_font_ = true;

    uint8_t items_gap_ = 5;

    const std::vector<String>& items_;

    std::vector<TextView> text_views_;

    uint8_t selected_idx_ = 0;

    uint8_t page_capacity_ = 0;

    uint8_t curr_page_selected_idx_ = 0;

    uint8_t curr_page_ = 0;
};