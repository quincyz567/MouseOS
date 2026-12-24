Features:

Mouseberg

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