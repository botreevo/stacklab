#!/bin/bash
# src/level.c in each player's shape into DIR, and as a dealer of luck: bash tools/levelbuild.sh DIR
set -e; cd "$(dirname "$0")/.."; L=$1; mkdir -p $L; C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=340"; R="-DSPATIAL=1 -DDELTA=2 -DFAST=1 -mprefer-vector-width=512"
$C $R -DWIDTH=16 src/level.c -lm -ldl -o $L/l-taught; $C $R -DWIDTH=16 -shared -fPIC -fvisibility=hidden src/level.c -lm -ldl -o $L/dealer.so
$C $R -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 src/level.c -lm -ldl -o $L/l-13342; $C $R -DWIDTH=4 -DROWF=8 -DCOLF=4 -DHID=16 src/level.c -lm -ldl -o $L/l-4178
for n in 59:1003 14:238; do $C -DSPATIAL=0 -DDELTA=0 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=${n%:*} src/level.c -lm -ldl -o $L/l-${n#*:}; done
