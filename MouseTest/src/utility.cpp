#include "utility.h"
#include <Arduino.h>
#include <WiFi.h>

struct HeapBlock {
    uintptr_t address;
    size_t size;
    bool used;
};

HeapBlock blocks[350];
size_t blockCount = 0;

void printMemInfo() {
    Serial.println("===============MEM INFO===============");

    Serial.print("Heap_Total:\t");
    Serial.println(ESP.getHeapSize()); // Heap 总容量

    Serial.print("Heap_Remain:\t");
    Serial.println(ESP.getFreeHeap()); // 当前剩余 Heap

    double usage = (ESP.getHeapSize() - ESP.getFreeHeap()) * 100.0 / ESP.getHeapSize();
    Serial.print("Heap_Usage:\t");
    Serial.print(usage, 2); // 当前剩余 Heap
    Serial.println("%");

    Serial.print("Heap_Min:\t");
    Serial.println(ESP.getMinFreeHeap()); // 历史最低剩余 Heap

    Serial.print("Heap_Max_Chunk:\t");
    Serial.println(ESP.getMaxAllocHeap()); // 最大连续可分配内存块

    Serial.printf("Failed size: %u\n", (unsigned)failed_size);
    Serial.printf("Failed caps: 0x%08X\n", (unsigned)failed_caps);
    Serial.printf("Failed func: %s\n",
                  failed_func ? failed_func : "None");

    /*
    Serial.print("Heap_Chunk_Info:\n");
    // heap_caps_dump(MALLOC_CAP_8BIT);

    blockCount = 0;

    // 快速收集数据
    heap_caps_walk(MALLOC_CAP_8BIT, collectBlock, nullptr);

    // 遍历完成后再打印
    for (size_t i = 0; i < blockCount; i++) {
        Serial.printf("%08lx,%u,%d\n",
                      (unsigned long)blocks[i].address,
                      (unsigned)blocks[i].size,
                      blocks[i].used);
    }

    multi_heap_info_t info;

    heap_caps_get_info(&info, MALLOC_CAP_8BIT);

    Serial.printf("Allocated blocks: %u\n",
                  info.allocated_blocks);

    Serial.printf("Free blocks: %u\n",
                  info.free_blocks);

    Serial.printf("Total blocks: %u\n",
                  info.total_blocks);

    Serial.printf("Recorded blocks: %u\n",
                  blockCount);


    */

    Serial.print("CPU_Freq:\t");
    Serial.println(ESP.getCpuFreqMHz()); // 当前 CPU 频率

    Serial.println("=============MEM INFO END=============");
}

bool collectBlock(walker_heap_into_t heap,
                  walker_block_info_t block,
                  void* userData) {
    if (blockCount >= 350)
        return false;

    blocks[blockCount++] = {
        reinterpret_cast<uintptr_t>(block.ptr),
        block.size,
        block.used};

    return true;
}

void printWifiInfo() {
    Serial.println("===============WIFI INFO===============");
    Serial.println(WiFi.status());
    Serial.println(WiFi.localIP());
    Serial.println("=============WIFI INFO END=============");
}

void waitForDebugger(bool enable) {
    if (enable) {
        while (true) {
            if (Serial.available() && Serial.read() == 's') {
                break;
            }
            delay(10);
        }
    }
}