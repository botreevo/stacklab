#!/bin/sh
# Builds longtrainer.c against the page's long-game player. usage: longbuild.sh STACKLAB SWIFT OUT
set -e
PLAYER=$(realpath "$1")/endless/src; cd "$(dirname "$0")"
clang -O3 -ffp-contract=off -DPRUNE=1 '-DSHAPE=H=24,R=36,C=24,D=96' -c -o long.o "$PLAYER/player.c"
objcopy $(for s in network networkSize judgeNetwork judgeSize rankPieces state played room ready setPrice resume begin play playPicked foresee pruneNetwork pruneSize deepen; do echo "--redefine-sym $s=P_$s"; done) long.o
gcc -std=gnu11 -O3 -march=native -fopenmp-simd -mprefer-vector-width=512 -w -I"../../src" -DWIDTH=24 -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 \
  -DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DPRUNED=1 -DSWIFT="$2" -o "$3" longtrainer.c long.o -lm -ldl
rm long.o
