#pragma once
#include <cstdint>

constexpr uint8_t BATTERY_PIN = 8;

void setup_power();

float getBatteryVoltage();

float getBatteryLevel();