# MouseOS

MouseOS is a lightweight, modular embedded software platform built in C++ for the ESP32-S2, featuring a shared application framework, hardware abstractions, and resource-conscious design.

## Features

- Real-time stock price monitoring and chart visualization
- USB HID gamepad with joystick input and accelerometer-based gesture detection
- Modular application framework with reusable UI components
- Battery monitoring and clock widgets
- RGB565 framebuffer screenshot export to PNG

![Menu](screenshots/Menu.png)
![MSFT](screenshots/MSFT.png)
![Controller](screenshots/Controller.png)

## Roadmap

- Real-time portfolio value tracking
- Maze game adapted from MP_Maze
- Thermal imaging visualization

## Acknowledgments

Special thanks to Milo Yip for developing [svpng](https://github.com/miloyip/svpng), a minimalistic PNG encoder that enabled screenshot export in MouseOS.