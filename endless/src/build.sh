#!/bin/sh
# Builds the player, ../player-two.wasm, and ./native to check it against. Needs clang and lld.
set -e
cd "$(dirname "$0")"
clang --target=wasm32 -O3 -msimd128 -mbulk-memory -ffp-contract=off -ffreestanding -nostdlib -Wall -Wextra \
  -Wl,--no-entry,-z,stack-size=1048576,--initial-memory=50331648,--strip-all -o ../player-two.wasm player.c
clang -O3 -ffp-contract=off -Wall -Wextra -o native native.c -lm
