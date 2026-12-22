#!/bin/sh
# Builds ../player.wasm, and ./native to check it against. Needs clang and lld.
set -e
cd "$(dirname "$0")"
clang --target=wasm32 -O3 -msimd128 -mbulk-memory -ffp-contract=off -ffreestanding -nostdlib -Wall -Wextra \
  -Wl,--no-entry,-z,stack-size=1048576,--initial-memory=16777216,--strip-all -o ../player.wasm player.c
clang -O3 -ffp-contract=off -Wall -Wextra -o native native.c -lm
# TRAINING=<turbostack/training> also builds the comparison with the trainer's own player. It needs GCC and AVX-512. DIALFLAGS are the network's own
# settings, such as -DDIAL_LOW=1200*3 -DDIAL_HIGH=1200*6e4 -DDISCOUNT=.997 -DREBORN=1.
if [ -n "$TRAINING" ]; then
  clang -O3 -ffp-contract=off -c -o player.o player.c
  objcopy $(for s in network networkSize judgeNetwork judgeSize rankPieces state played room ready setPrice resume begin play playPicked foresee; do echo "--redefine-sym $s=P_$s"; done) player.o
  gcc -std=gnu11 -O3 -march=native -fopenmp-simd -mprefer-vector-width=512 -w -I"$TRAINING/src" -DWIDTH=16 -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 \
    -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DTETRIS_ONLY=1 -DDIAL=64 $DIALFLAGS -o trainer trainer.c player.o -lm -ldl
  gcc -std=gnu11 -O3 -march=native -fopenmp-simd -w -shared -fPIC -fvisibility=hidden -I"$TRAINING/src" -DWIDTH=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 \
    -DBANDROWS=5 -DSPATIAL=0 -DDELTA=0 -DSTART=-10 -DLONG_CYCLE=1 -o judge.so "$TRAINING/src/judge.c" -lm
fi
