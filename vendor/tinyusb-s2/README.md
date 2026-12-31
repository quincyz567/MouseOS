# MouseOS USB for ESP32-S2

The default tools/compile.sh and deploy.sh use the prebuilt CDC + HID library.
Run MOUSE_USB=stock ./tools/compile.sh or MOUSE_USB=stock ./deploy.sh for the
original USB stack. The existing board.conf checks for a connected device.
Arduino IDE itself continues to use its original SDK.

This build targets the macOS Arduino ESP32 4.0.0 package (DIO, no PSRAM).
prepare.sh recreates the ignored .sdk directory from that installed package.
Keep the archive, tusb_config.h, prepare.sh, .gitignore, README and license together.
The library was built from TinyUSB db48be663bc5ee8b7958fce005f42b7689090642
with the Arduino package's Xtensa 2512 compiler and ESP-IDF 6.1.1 headers.
Device drivers: CDC and HID. No Host stack. Rebuild before upgrading the SDK.
No local builder checkout is required to compile the sketch.
