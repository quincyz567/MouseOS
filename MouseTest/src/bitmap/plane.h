#pragma once
#include <cstdint>

#pragma once

#include <Arduino.h>

inline constexpr uint8_t FLIGHT_BITMAPS[16][7] PROGMEM = {
    // 0° — North
    {
        0b00000000,
        0b00010000,
        0b00111000,
        0b01010100,
        0b10010010,
        0b00010000,
        0b00010000},

    // 22.5°

    // 继续定义剩余14个方向
};
