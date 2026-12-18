#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start capturing=========="

python3 ./MouseTest/src/png_decoder/png_decoder.py "$PORT"

echo "==========Capture complete=========="