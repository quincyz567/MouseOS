#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start building=========="

arduino-cli compile \
    --warnings all \
    --libraries ./lib \
    --fqbn "$FQBN" \
    --build-path ./build \
    ./MouseTest


echo "==========Build complete=========="