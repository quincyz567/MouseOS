#pragma once
#include <Arduino.h>
#include <WiFi.h>

void printMemInfo();

bool collectBlock(walker_heap_into_t heap,
                  walker_block_info_t block,
                  void* userData);

void printWifiInfo();

void waitForDebugger(bool enable);