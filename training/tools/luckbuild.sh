#!/bin/bash
# Builds what deals luck to the 51,898-weight network into DIR: forecast (src/forecast.c), judgeluck.so and race (src/moderace.c).
#   tools/luckbuild.sh DIR
set -e; cd "$(dirname "$0")/.."; O=$1; mkdir -p $O; C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -mprefer-vector-width=512"
$C src/forecast.c -lm -o $O/forecast; $C -shared -fPIC -fvisibility=hidden src/judgeluck.c -lm -o $O/judgeluck.so; $C -DKIND=3 src/moderace.c -lm -ldl -o $O/race
