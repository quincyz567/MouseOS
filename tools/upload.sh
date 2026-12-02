#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start uploading=========="

arduino-cli upload \
    --fqbn "$FQBN" \
    --port "$PORT" \
    --input-dir ./build \
    ./MouseTest


echo "==========Upload complete=========="