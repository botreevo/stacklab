#!/bin/bash
# Players from tools/simple.sh in races of 10,000 pieces against the record player there. PLAN.md, "The simplest from-scratch recipe for 10,000 pieces", arm A.
#   mkdir -p runs-tetris340/tenthousand; cp tools/tenthousand/* runs-tetris340/tenthousand/; cd runs-tetris340/tenthousand
#   ./build.sh; ./prices.sh (nothing else running); ./races.sh (run again if stopped); python3 means.py
set -e; to=$(cd "$(dirname "$0")" && pwd); cd "$to/../.."
c="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
d="-DCAP=1 -DSTART=-10 -DLONG_CYCLE=1 -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."
gcc $c $d -DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96 -DDIALRACE=1 -DPRUNER=1 -DRACE_H=10000 -DPLAY_H=10000 -DSEARCH=3 -DREPLIES=1 src/race.c -o "$to/drace" -lm -ldl  # the record player
gcc $c $d -DWIDTH=16 src/dialluck.c -o "$to/dialluck" -lm -ldl
gcc $c -DCAP=340 -DWIDTH=16 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=10000 -DMEMO=18 -DWAYS=1024 -DCOLF=0 -DRESIDUAL=0 src/race.c -o "$to/rrace" -lm
