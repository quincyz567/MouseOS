#include <Arduino.h>
#include <cstdint>
#include "utility.h"

constexpr int WIDTH = 160;
constexpr int HEIGHT = 128;

void setup() {
    Serial.begin(115200);
	
	// uint16_t* frameBuffer = new uint16_t[WIDTH * HEIGHT]();
	// Serial.printf("%p\n", static_cast<void*>(frameBuffer));
}

void loop() {
    print_mem_info();
    delay(1000);
}