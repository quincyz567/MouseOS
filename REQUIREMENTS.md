# Read-time stock price chart

version 1.0

## Objective

Shows real time stock price change.

## Features requirement

ID Requirement Priority

FR-01 Draw chart using fake data 

FR-02 Connect with laptop using USB 

FR-03 Using joystick to switch stock displayed


FR-01 Show single stock single day price changes. Display a chart and company symbol. With red/green color switching.

FR-02 Able to store a watchlist and switch the stock displayed by joystick


========================================================

Features:

Mouseberg (Good!)

Weather

Clock

Weather radar

MP_Maze + BakaCat

Resources monitor (Power, memory)

Multi-task switching

Remote video streaming display

Thermal Imaging

Screenshot: Using unified AppManager to create a temp canvas and pass that as reference to render functions for each app, temporarily stop all tasks. Find a tiny PNG encoding module

Refactor display driver to support RGB666


==============================================

Just before we release resource (mainly tcp): 
===============MEM INFO===============
Heap_Total:     176184
Heap_Remain:    32404
Heap_Usage:     81.61%
Heap_Min:       12404
Heap_Max_Chunk: 15860
CPU_Freq:       240
=============MEM INFO END=============
After we release resource: 
===============MEM INFO===============
Heap_Total:     176184
Heap_Remain:    68384
Heap_Usage:     61.19%
Heap_Min:       12404
Heap_Max_Chunk: 51188
CPU_Freq:       240
=============MEM INFO END=============


Just before we release resource (mainly tcp): 
===============MEM INFO===============
Heap_Total:     176184
Heap_Remain:    32468
Heap_Usage:     81.57%
Heap_Min:       10996
Heap_Max_Chunk: 16372
CPU_Freq:       240
=============MEM INFO END=============
After we release resource: 
===============MEM INFO===============
Heap_Total:     176184
Heap_Remain:    68448
Heap_Usage:     61.15%
Heap_Min:       10996
Heap_Max_Chunk: 51188
CPU_Freq:       240
=============MEM INFO END=============





==============================================

```
unsigned long start = micros();

// 需要测量的代码
stock_chart.renderActiveSymbol(display);

unsigned long elapsed = micros() - start;

Serial.printf("Execution time: %lu us\n", elapsed);
```


```
unsigned long start = millis();

http.GET();

unsigned long elapsed = millis() - start;

Serial.printf("Execution time: %lu ms\n", elapsed);
```