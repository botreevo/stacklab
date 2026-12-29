#!/bin/bash
# Builds src/luckcoop.c into $1/coop, with what it needs beside it, and says how to run it.   tools/luckcoop.sh DIR; then from training/: . DIR/env; DIR/coop today 5 0 1 100 400
set -e; mkdir -p $1; d=$(cd $1 && pwd); cd "$(dirname "$0")/.."
gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -w -Isrc -DCAP=340 -DTETRIS_ONLY=1 -DSURVIVAL=0 -DWIDTH=16 -DSPATIAL=1 -DDELTA=2 -DCACHES=2 -DFAST=1 -DSWIFT=1 -DDECAY=0 -DBANDROWS=5 -DROLL=0 -DSLIDING=0 src/luckcoop.c -lm -o $d/coop
${PYTHON:-python3} -c "import numpy as np;h=np.load('models/race/longer-2-honest.npz');np.concatenate([h['sums'].astype('<f8').ravel(),h['to_go'].astype('<f8').ravel()]).tofile('$d/honest.f64')"
echo "export MODEL=$PWD/models/race/longer-2.bin RULE_FILE=$PWD/models/race/longer-2.rule HONEST=$d/honest.f64 NES=$PWD/app/nes-value.weights" > $d/env
