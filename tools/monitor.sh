#!/bin/bash
set -e

cd "$(dirname "$0")/.."
source ./config/board.conf

echo "==========Start monitoring=========="

arduino-cli monitor \
    -p "$PORT" \
    -c baudrate=115200
