#!/bin/sh
# Builds trainer.c against the page's player. usage: build.sh STACKLAB SWIFT OUT [the network's own settings, such as -DDIAL=64 -DDIAL_LOW=1200*3. -DDIAL_HIGH=1200*6e4 -DDISCOUNT=.997 -DREBORN=1]
set -e
PLAYER=$(realpath "$1")/endless/src; SWIFT=$2; OUT=$(realpath "$3"); shift 3; cd "$(dirname "$0")"; O=$(mktemp)
clang -O3 -ffp-contract=off -c -o $O "$PLAYER/player.c"
objcopy $(for s in network networkSize judgeNetwork judgeSize rankPieces state played room ready setPrice resume begin play playPicked foresee pruneNetwork pruneSize think; do echo "--redefine-sym $s=P_$s"; done) $O
gcc -std=gnu11 -O3 -march=native -fopenmp-simd -mprefer-vector-width=512 -w -I"../../src" -DWIDTH=24 -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 \
  -DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DPRUNED=1 -DSWIFT="$SWIFT" "$@" -o "$OUT" trainer.c $O -lm -ldl
rm $O
