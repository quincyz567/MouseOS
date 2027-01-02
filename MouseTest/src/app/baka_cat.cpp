#include "baka_cat.h"
#include "app_context.h"

BakaCat::BakaCat(AppContext& context) : App("BakaCat", context) {}

void BakaCat::start() {
    context_.display.requestRefresh();
}

void BakaCat::run() {

}

void BakaCat::stop() {
    
}

void BakaCat::render(Display& display) {
    for (uint8_t i = 0; i < display.getHeight(); i += block_size_) {
        display.getDisplay().drawFastHLine(0, i, display.getWidth(), 0x838A);
    }

    for (uint8_t i = 0; i < display.getWidth(); i += block_size_) {
        display.getDisplay().drawFastVLine(i, 0, display.getHeight(), 0x838A);
    }
}