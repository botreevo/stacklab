#!/bin/bash
# Players from tools/simple.sh in races of 1,000 pieces against the record player there. PLAN.md, "The simplest recipe at 1,000 pieces".
#   mkdir -p runs-tetris340/thousand; cp tools/thousand/* runs-tetris340/thousand/; cd runs-tetris340/thousand
#   ./build.sh; ./prices.sh (nothing else running); ./races.sh (run again if stopped); python3 means.py
set -e; to=$(cd "$(dirname "$0")" && pwd); cd "$to/../.."
f="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2"
g="$f -DFAST=1 -DSWIFT=1 -DEXPECT=1 -DTETRIS_ONLY=1 -mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=1000 -DMEMO=18 -DWAYS=1024"
gcc $g -DLATER=1 src/race.c -lm -o "$to/crace"                  # the record player, with LATER_WORTH=44
gcc $g -DCOLF=0 -DRESIDUAL=0 src/race.c -lm -o "$to/rrace"      # rows only
gcc $f -DRACE_H=1000 src/luck.c -lm -o "$to/luck"
