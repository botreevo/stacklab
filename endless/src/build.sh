#!/bin/sh
# Builds the player for each shape of network, ../player.wasm and ../player-large.wasm, and ./native and ./native-large to check them against.
# Needs clang and lld.
set -e
cd "$(dirname "$0")"
LARGE='-DSHAPE=H=24,R=36,C=24,D=96'
wasm() { out=$1; shift; clang --target=wasm32 -O3 -msimd128 -mbulk-memory -ffp-contract=off -ffreestanding -nostdlib -Wall -Wextra \
  -Wl,--no-entry,-z,stack-size=1048576,--initial-memory=$((MB*1048576)),--strip-all "$@" -o "../$out" player.c; }
MB=16 wasm player.wasm; MB=32 wasm player-large.wasm "$LARGE"
clang -O3 -ffp-contract=off -Wall -Wextra -o native native.c -lm
clang -O3 -ffp-contract=off -Wall -Wextra "$LARGE" -o native-large native.c -lm
