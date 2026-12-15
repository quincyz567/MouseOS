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

Screenshot

Refactor display driver to support RGB666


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