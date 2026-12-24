#!/bin/bash
# Builds src/recordgame.c. usage, from training/: tools/recordgame.sh OUT [extra flags]     SWIFT=1 for the faster build, which plays the same
# Run it with . tools/recordplayer.env, which sets the record player's search.
gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=${MEMO:-18} -DWAYS=1024 -DSWIFT=${SWIFT:-0} "${@:2}" src/recordgame.c -lm -o "$1"
