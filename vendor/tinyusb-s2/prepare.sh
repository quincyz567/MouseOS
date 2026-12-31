#!/bin/bash
# Generate a private SDK view. Never modify the installed Arduino package.
set -euo pipefail
cd "$(dirname "$0")"
sdk="$HOME/Library/Arduino15/packages/esp32/tools/esp32s2-libs/4.0.0"
check=$(shasum -a 256 "$sdk/lib/libarduino_tinyusb.a")
[[ ${check%% *} == 4a7af92afee30fff6cb56ff8c0c92c9f673ce828f2260bafecdd3b1ab8d527a3 ]] || { echo "Expected original ESP32-S2 4.0.0 SDK" >&2; exit 1; }
if [[ -f .sdk/lib/libarduino_tinyusb.a && $(readlink .sdk/flags) == "$sdk/flags" ]]; then exit 0; fi
tmp=$(mktemp -d "$PWD/.sdk.XXXXXXXX")
mkdir -p "$tmp"/{lib,dio_qspi/include,include/arduino_tinyusb/include}
for i in "$sdk"/* "$sdk"/lib/* "$sdk"/include/* "$sdk"/include/arduino_tinyusb/* "$sdk"/dio_qspi/*; do
    dest="$tmp/${i#"$sdk"/}"
    case "$dest" in "$tmp/lib/libarduino_tinyusb.a"|"$tmp/sdkconfig") continue;; esac
    [[ -e "$dest" ]] || ln -s "$i" "$dest"
done
for i in sdkconfig dio_qspi/include/sdkconfig.h; do
    grep -Ev 'CONFIG_TINYUSB_(AUDIO|MIDI|VIDEO|MSC|NCM|DFU|VENDOR|DESC_(AUDIO|MIDI|VIDEO|MSC|NCM|DFU|VENDOR))' "$sdk/$i" >"$tmp/$i"
done
ln -s ../../libarduino_tinyusb.a "$tmp/lib/"
ln -s ../../../../tusb_config.h "$tmp/include/arduino_tinyusb/include/"
[[ -f "$tmp/include/arduino_tinyusb/include/tusb_config.h" && -f "$tmp/lib/libarduino_tinyusb.a" ]]
if [[ -e .sdk ]]; then echo 'Move stale .sdk aside and rerun.' >&2; exit 1; fi
mv "$tmp" .sdk
