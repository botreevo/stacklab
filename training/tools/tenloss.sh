#!/bin/bash
# What each move of today's best perfect-ten player loses (PLAN.md, "What a move costs the perfect-ten player").   tools/tenloss.sh WORK GAMES TABLE [CORES]
# GAMES: where d-0.claims to d-99.claims and their .boards are, 1,000 games each by that player from deal 42,000,000 on. TABLE: table10.bin (TENS.md says where both are kept). Parts are WORK/p/FROM-FILE.csv; finished ones are kept: run it again to go on. Read with tools/tenloss.py.
set -e; mkdir -p $1/p; export O=$(realpath $1) GAMES=$(realpath $2) TEN_TABLE=$(realpath $3); cd "$(dirname "$0")/.."; export PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net DEPTH=8 MARGIN=1 PRUNE=8,.95 REPLIES=3 KIND=1 SAYS=8 CURVE=$PWD/results/tens/curve-10-to-come.txt
[ -x $O/tenloss ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1 src/tenloss.c -lm -o $O/tenloss
one(){ o=$O/p/$1-$5; [ -s $o.csv ] || { $O/tenloss models/hundred/ten-ending-2.bin $1 $2 $3 6 $4 $GAMES/d-$5 > $o.part && mv $o.part $o.csv || { echo "FAILED $*" >&2; exit 255; }; }; }; export -f one
for ((i=0;i<50;i++)); do echo "76 100 10 .1 $i"; echo "51 75 12 .1 $i"; echo "31 50 10 .1 $i"; echo "16 30 9 .1 $i"; echo "12 15 20 .5 $i"; done | xargs -P${4:-4} -L1 bash -c 'one $0 "$@"'
echo "all there"
