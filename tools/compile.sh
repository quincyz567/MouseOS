#!/bin/bash
set -e
cd "$(dirname "$0")/.."
source ./config/board.conf

mode=${MOUSE_USB:-slim}
args=()
case "$mode" in
  slim)
    [[ "$FQBN" == esp32:esp32:esp32s2:* && "$FQBN" == *FlashMode=dio* ]] || { echo "Expected S2 DIO board"; exit 1; }
    arduino-cli core list | grep -Eq '^esp32:esp32[[:space:]]+4\.0\.0[[:space:]]' || { echo "Expected Arduino ESP32 4.0.0"; exit 1; }
    bash vendor/tinyusb-s2/prepare.sh
    args+=(--build-property "compiler.sdk.path=$PWD/vendor/tinyusb-s2/.sdk")
    ;;
  stock) ;;
  *) echo "Use MOUSE_USB=slim or stock"; exit 1;;
esac
if [[ ! -f build/.mouse-usb || "$(cat build/.mouse-usb)" != "$mode" ]]; then args+=(--clean); fi
echo "Building MouseOS with TinyUSB ($mode)"
arduino-cli compile --warnings all --libraries ./lib --fqbn "$FQBN" \
    --build-path ./build "${args[@]}" \
    --build-property "compiler.cpp.extra_flags=-include $PWD/config/usb_identity.h" \
    ./MouseTest
if [[ "$mode" == slim ]]; then
    grep -Fq 'vendor/tinyusb-s2/.sdk/lib/libarduino_tinyusb.a' build/MouseTest.ino.map || { echo "Slim USB link check failed"; exit 1; }
fi
echo "$mode" >build/.mouse-usb
echo "==========Build complete=========="
