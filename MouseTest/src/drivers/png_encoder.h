#pragma once
#include <Arduino.h>
#include <cmath>

void svpng(Print& out, unsigned w, unsigned h, uint16_t* img, int alpha);