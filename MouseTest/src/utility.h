#pragma once
#include <Arduino.h>
#include <WiFi.h>

extern volatile size_t failed_size;
extern volatile uint32_t failed_caps;
extern const char* volatile failed_func;

void printMemInfo();

bool collectBlock(walker_heap_into_t heap,
                  walker_block_info_t block,
                  void* userData);

void printWifiInfo();

void waitForDebugger(bool enable);