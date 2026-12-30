#include "segmented_gfx.h"

void SegmentedGFX::drawPixel(int16_t x, int16_t y,
                             uint16_t color)  {
    canvas_.drawPixel(x, y - y_offset_, color);
}