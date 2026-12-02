#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start building=========="

arduino-cli compile \
    --fqbn "$FQBN" \
    --build-path ./build \
    ./MouseTest


echo "==========Build complete=========="