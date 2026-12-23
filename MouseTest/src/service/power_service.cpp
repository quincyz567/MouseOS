#include "power_service.h"
#include <algorithm>
#include <Arduino.h>
#include <cstdint>

void setup_power() {
    analogSetPinAttenuation(BATTERY_PIN, ADC_11db);
}

float getBatteryVoltage() {
    uint32_t sum = 0;

    for (int i = 0; i < 16; i++) {
        sum += analogReadMilliVolts(BATTERY_PIN);
    }

    return sum * 2.0f / 16000.0f;
}

float getBatteryLevel() {
    return std::clamp((getBatteryVoltage() - 3.4f) / 0.8f, 0.0f, 1.0f);
}