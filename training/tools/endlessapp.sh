#!/bin/bash
# Builds src/endlessapp.c for the small endless player's shape (16/24/16/64), or BIG=1 for 24/36/24/96. DIAL=1 for a dial for high Tetris rates. usage, from training/: tools/endlessapp.sh OUT
s="-DWIDTH=16 -DROWF=24 -DCOLF=16 -DHID=64"; [ "$BIG" ] && s="-DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96"
[ "$DIAL" ] && s="$s -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."
gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 $s -DSTART=-10 -DFAST=1 -DTETRIS_ONLY=1 -DSWIFT=2 -DLONG_CYCLE=1 -DPRUNED=1 ${2:-src/endlessapp.c} -lm -ldl -o "$1"
