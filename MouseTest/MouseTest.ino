#include <cstdint>

constexpr int WIDTH = 160;
constexpr int HEIGHT = 128;

void setup() {
    Serial.begin(115200);
	
	uint16_t* frameBuffer = new uint16_t[WIDTH * HEIGHT]();
	Serial.printf("%p\n", static_cast<void*>(frameBuffer));
}

void loop() {
    Serial.println("Hello MouseOS!");
    Serial.println(ESP.getHeapSize());       // Heap 总容量
    Serial.println(ESP.getFreeHeap());       // 当前剩余 Heap
    Serial.println(ESP.getMinFreeHeap());    // 历史最低剩余 Heap
    Serial.println(ESP.getMaxAllocHeap());   // 最大连续可分配内存块
    Serial.println(ESP.getCpuFreqMHz());     // 当前 CPU 频率
    delay(1000);
}