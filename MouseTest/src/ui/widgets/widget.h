#pragma once
#include "../../drivers/display.h"
#include "../text_view.h"
#include "../view.h"

class Widget {
    public:
        explicit Widget(const char* widget_name) : widget_name_(widget_name) {}
        explicit Widget(const char* widget_name, uint16_t bgColor) 
            : widget_name_(widget_name), bgColor_(bgColor) {}

        virtual void run(AppContext& context) = 0;

        virtual void set_bgColor(uint16_t bgColor) { bgColor_ = bgColor; }

        virtual void render(Display& display) = 0;

        virtual void render(Display& display, uint16_t bgColor) = 0;

        virtual void renderScreenshot(Display& display) = 0;

    protected:

        const char* const widget_name_;
        uint16_t bgColor_ = ST7735_BLACK;

        
};