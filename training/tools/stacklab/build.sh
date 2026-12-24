#!/bin/sh
# Builds the comparison of the demo's player (botreevo/stacklab, endless/src/player.c) with the trainer's own. usage: build.sh STACKLAB
# It needs clang, GCC and AVX-512. DIALFLAGS are the network's own settings, such as -DDIAL_LOW=1200*3 -DDIAL_HIGH=1200*6e4 -DDISCOUNT=.997 -DREBORN=1.
# SIZE=large makes it for the larger shape.
set -e
PLAYER=$(realpath "$1")/endless/src; cd "$(dirname "$0")"
LARGE='-DSHAPE=H=24,R=36,C=24,D=96'
WIDE=16; [ "$SIZE" = large ] && { WIDE=24; DIALFLAGS="-DROWF=36 -DCOLF=24 -DHID=96 $DIALFLAGS"; } || LARGE=-DUNUSED
clang -O3 -ffp-contract=off "$LARGE" -c -o player.o "$PLAYER/player.c"
objcopy $(for s in network networkSize judgeNetwork judgeSize rankPieces state played room ready setPrice resume begin play playPicked foresee; do echo "--redefine-sym $s=P_$s"; done) player.o
gcc -std=gnu11 -O3 -march=native -fopenmp-simd -mprefer-vector-width=512 -w -I"../../src" -DWIDTH=$WIDE -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 \
  -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DTETRIS_ONLY=1 -DDIAL=64 $DIALFLAGS -o trainer trainer.c player.o -lm -ldl
gcc -std=gnu11 -O3 -march=native -fopenmp-simd -w -shared -fPIC -fvisibility=hidden -I"../../src" -DWIDTH=32 -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 \
  -DBANDROWS=5 -DSPATIAL=0 -DDELTA=0 -DSTART=-10 -DLONG_CYCLE=1 -o judge.so "../../src/judge.c" -lm
