#include "utility.h"
#include <Arduino.h>

void print_mem_info() {
	Serial.println("===============MEM INFO===============");

	Serial.print("Heap_Total:\t");
    Serial.println(ESP.getHeapSize());       // Heap 总容量

	Serial.print("Heap_Remain:\t");
    Serial.println(ESP.getFreeHeap());       // 当前剩余 Heap

	double usage = (ESP.getHeapSize() - ESP.getFreeHeap()) * 100.0 / ESP.getHeapSize();
	Serial.print("Heap_Usage:\t");
    Serial.print(usage, 2);       // 当前剩余 Heap
	Serial.println("%");

	Serial.print("Heap_Min:\t");
    Serial.println(ESP.getMinFreeHeap());    // 历史最低剩余 Heap

	Serial.print("Heap_Max_Chunk:\t");
    Serial.println(ESP.getMaxAllocHeap());   // 最大连续可分配内存块

	Serial.print("CPU_Freq:\t");
    Serial.println(ESP.getCpuFreqMHz());     // 当前 CPU 频率

	Serial.println("=============MEM INFO END=============");
}