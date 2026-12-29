#!/bin/bash
# Luck's strengths in hunts for new networks behind the app's chance, from nothing to a table that passed its test (PLAN.md, "Handover from Turbo7").   tools/luckfit.sh WORK NET [CORES]
# NET as for tools/luckswap.sh's dealer, e.g. x:l:models/hundred/ten-ending-4.bin+x:l:models/hundred/ten-careless-1.bin: x: from random weights, l: well on the left and r: on the right (asked by the lower edge), A+B the average.
# 1. 29 strengths, 3,000 hunts each, from 750,000.  2. tools/luckstrength.py: the strength for each level, WORK/fit/new.csv (the app's strengths.csv is made from this and first-odds.csv).  3. The first piece's odds by level.  4. Fresh hunts from 760,000: 1,000 a level, 4,000 at +5, +7 and +12, WORK/look/levels.csv. The mark: push within 3% of what's set, or two errors, at every level (new_passes).
# DOWN= (empty): no levels below 0.
# About 8 core-hours. Finished files are kept: run it again to go on. The searching player is tools/luckswap.sh's: PLAYER= for another.
set -e; mkdir -p $1/{fit,test,look}; W=$(cd $1 && pwd); N=$2; C=${3:-4}; cd "$(dirname "$0")/.."; export CLAIMCAP=1
for a in 750000 751000 752000; do for s in ${DOWN--1.6 -1.35 -1.15 -.95 -.78 -.62 -.48 -.36 -.26 -.18 -.12 -.08 -.05} .045 .07 .1 .14 .18 .23 .28 .34 .41 .5 .6 .72 .88 1.08 1.3 1.6; do echo "g$s $a 1000 $s $N"; done; done > $W/grid.txt
tools/luckswap.sh $W/fit $W/grid.txt $C; python3 tools/luckstrength.py $W/fit hunt > $W/fit/new.csv
[ -x $W/tensays ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DCLOCK=340 -DTWOCLOCKS=100 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 src/tensays.c -lm -o $W/tensays
python3 tools/luckfit.py $W $N
ln -f $W/fit/table8.bin $W/test/table8.bin; DUMPS=1 tools/luckswap.sh $W/test $W/fresh.txt $C; python3 tools/luckswap.py $W/test $W/look
