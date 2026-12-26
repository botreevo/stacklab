#!/bin/bash
# The games that a shown chance of a perfect ten is fitted and tested on: ten-ending-2 with a third piece on 1% of moves, exact from 8 to come, the app's own ending. Its goings-on are what the app's % means.
#   tools/tenhonest.sh OUT FIRST GAMES tidy|untidy|lucky20|lucky10|lucky5 [CORES]     GAMES in thousands: OUT/KIND-0.csv, .claims and .boards, a file a thousand. Finished ones are kept: run it again to go on
# untidy: the first 10 to 60 pieces are placed without a search, one in ten of them badly (SLIPS in src/tenplay.c). On four cores a thousand tidy games take about 1.5 minutes and untidy ones half a minute. lucky20: the first 10 to 80 pieces are dealt as the app deals them at +20 (LUCKY there), even ones after that. For tools/tenlive.py and tools/tenshown.py. Needs build/table10.bin (make test-ten makes it, about 7 minutes)
set -e; mkdir -p $1; export O=$(cd $1 && pwd) F=$2 K=$4; cd "$(dirname "$0")/.."; [ -s build/table10.bin ] || make build/table10.bin
[ -x $O/play ] || { gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1 src/tenplay.c -lm -o $O/play.x; mv $O/play.x $O/play; }
export KIND=1 DEPTH=8 SAYS=8 COUNT=20000 DEEP=.03 PRUNE=8,.95 REPLIES=3 TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net MARGIN=1
unset SLIPS LUCKY; case $K in tidy) ;; untidy) export SLIPS=10,60,.1,.25;; lucky20) export LUCKY=10,80,1.4691;; lucky10) export LUCKY=10,80,.5608;; lucky5) export LUCKY=10,80,.27657;; *) exit 2;; esac
one(){ o=$O/$K-$1; [ -s $o.csv ] && return; CLAIMS=$o.claims BOARDS=$o.boards $O/play $((F+1000*$1)) 1000 3 models/hundred/ten-ending-2.bin > $o.part 2> /dev/null && mv $o.part $o.csv || exit 255; }; export -f one
seq 0 $(($3/1000-1)) | xargs -P${5:-4} -I{} bash -c 'one {}'; echo "$K $F: all there $(date -u +%H:%M)"
