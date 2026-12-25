#!/bin/bash
# Whole perfect-ten games that differ only in how near ties are chosen, with the luck of the pieces beside each (PLAN.md, "Do short playouts on near ties make more perfect tens?").
#   TABLE=build/table10.bin tools/tenneargames.sh OUT PLAYER[,PLAYER...] FIRST LAST [CORES]     parts FIRST to LAST of 0 to 79, 500 deals each from 57,000,000 on, into OUT/PLAYER-PART.csv
#   TABLE=... tools/tenneargames.sh OUT check          five minutes: 200 games of today's player have to be the stored ones, byte for byte
# Players: today; playouts (QUICK="number,weight,weight of today's value"); rival (WIDER="replies,within"), which must be given. Finished parts are kept: run it again to go on. Prints no score. Read with tools/tenneargames.py.
# TABLE is 241 MB, made by tools/finishall.cpp. TENS.md says where it's kept.
set -e; mkdir -p "$1"; O=$(realpath "$1"); TABLE=$(realpath "${TABLE:-build/table10.bin}"); cd "$(dirname "$0")/.."; export O TEN_TABLE=$TABLE NET=$PWD/models/hundred/ten-ending-2.bin CURVE=$PWD/results/tens/curve-10-to-come.txt
export PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net DEPTH=8 MARGIN=1 PRUNE=8,.95 REPLIES=3 KIND=1 SAYS=8 COUNT=20000 DEEP=.03; [ -s "$TEN_TABLE" ]; Q=$QUICK R=$WIDER; unset QUICK WIDER LUCK; export Q R
[ -x "$O/play" ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DTEN=1 -DPRUNER=1 src/tenplay.c -lm -o "$O/play"
if [ "$2" = check ]; then "$O/play" 42000000 200 3 "$NET" 2> /dev/null | md5sum | grep -q "^$(cat results/tens/first-200.md5)" && echo "the stored games repeat" || { echo "NOT the stored games"; exit 1; }; exit; fi
one(){ f=$O/$1-$2; [ -s $f.csv ] && return; case $1 in today);; playouts) export QUICK=$Q; [ "$Q" ];; rival) export WIDER=$R; [ "$R" ];; *) false;; esac || { echo "no player $1, or its setting is missing"; exit 255; }
 LUCK=1 $O/play $((57000000+500*$2)) 500 3 $NET > $f.part 2> $f.err && mv $f.part $f.csv || { echo "FAILED $1 $2"; exit 255; }; }; export -f one
for i in $(seq $3 $4); do for p in ${2//,/ }; do echo $p $i; done; done | xargs -P${5:-$(nproc)} -L1 bash -c 'one $0 $1'
for p in ${2//,/ }; do echo "$p: $(ls "$O"/$p-*.csv | wc -l) parts"; done
