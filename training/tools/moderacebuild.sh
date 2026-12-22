#!/bin/bash
# Builds src/moderace.c's players into DIR, for 340-piece networks: r-rc 51,898 weights, r-s8 13,342, r-s4 4,178 and
# r-cN with N hidden units on 14 hand-made totals (COLUMNS=3): bash tools/moderacebuild.sh DIR [N ...]
set -e; O=$1; shift; mkdir -p $O; C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DLONG_CYCLE=1 -DKIND=3 -DCAP=340"
R="-DSPATIAL=1 -DDELTA=2 -DFAST=1 -mprefer-vector-width=512"
$C $R -DWIDTH=16 src/moderace.c -lm -ldl -o $O/r-rc
$C $R -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 src/moderace.c -lm -ldl -o $O/r-s8
$C $R -DWIDTH=4 -DROWF=8 -DCOLF=4 -DHID=16 src/moderace.c -lm -ldl -o $O/r-s4
for n; do $C -DSPATIAL=0 -DDELTA=0 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=$n src/moderace.c -lm -ldl -o $O/r-c$n; done
