#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
out=$(mktemp)
trap 'rm -f "$out"' EXIT
flags=$(awk '/^\[env:s2_mini_SK6812_RGBW_COLD\]/{getline; print; exit}' platformio.ini)
# Expand only the individual preprocessor arguments.
set --
for arg in $flags; do
    case "$arg" in -D*) set -- "$@" "$arg" ;; esac
done
c++ -std=c++14 "$@" checks/segments.cpp -o "$out"
"$out"
grep -Fq 'slave.begin(VSPI, 10, 34, 13, 8);' src/main.cpp
echo "OK: SPI configuration, 198 LED positions, GPIO 16 + 7, reversed second strip"
