# MouseOS

This is a lightweight ESP32 development project with several lightweight apps.

Special thanks to Milo Yip for developing svpng, a minimalistic PNG encoder that inspired and enabled MouseOS's RGB565 screenshot export.

Features:

1. Real-time stock price chart
2. Interactive virtual kitten
3. Motion detector
4. 


## Compile

```
arduino-cli compile \
    --fqbn "$FQBN" \
    --build-path ./build .
```


## Upload
```
arduino-cli upload \
    --fqbn "$FQBN" \
    --port /dev/cu.usbmodem01 \
    --input-dir ./build .
```


## Monitor
```
arduino-cli monitor \
    -p /dev/cu.usbmodem01 \
    -c baudrate=115200
```