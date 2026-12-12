#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start rebuilding=========="

arduino-cli compile \
  --fqbn "$FQBN" \
  --libraries ./lib \
  --build-path ./build \
  --only-compilation-database \
  ./MouseTest

echo "==========Rebuild complete=========="