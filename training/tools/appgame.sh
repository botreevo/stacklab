#!/bin/bash
# Builds src/appgame.c. usage, from training/: tools/appgame.sh OUT [extra flags]     SWIFT=1 for the faster build, which plays the same
gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DWAYS=1024 -DSWIFT=${SWIFT:-0} "${@:2}" src/appgame.c -lm -o "$1"
