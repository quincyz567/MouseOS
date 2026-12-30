#pragma once
#include <Arduino.h>
#include <cmath>

template <typename RowProvider>
void svpng(Print& out, unsigned w, unsigned h, RowProvider getRow, int alpha);

#include "png_encoder.hpp"