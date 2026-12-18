# Usage:
# Connect device to your computer
# Close any serial monitor
# Run this script
# Take a screenshot by pressing A
# Waiting for receiving binary data


#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start capturing=========="

python3 ./MouseTest/src/png_decoder/png_decoder.py "$PORT"

echo "==========Capture complete=========="

