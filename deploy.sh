#!/bin/bash
set -e

cd "$(dirname "$0")/tools"

./compile.sh

./upload.sh

# ./monitor.sh