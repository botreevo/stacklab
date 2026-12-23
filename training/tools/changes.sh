#!/bin/bash
# Move by move, what a new network gains over an old one: PLAN.md, "Why doesn't less error make more Tetrises?". tools/changes.sh DIR FO NO NF BO BN
# F: first playout fit. N: four times the playouts, seed 1. B: playouts and the search's opinion, play15. O: Tetris-only 1. Choices use the races' own pruner,
# table and prices (the record's search); the playouts use the player that made the training labels.
# 1,500 races a pair in chunks of 25, made in DIR/out. Finished chunks are kept, so it can be stopped and run again. LAST=475 stops at race 499; CORES=4.
T=$(cd "$(dirname "$0")/.." && pwd); mkdir -p "$1"; export W=$(cd "$1" && pwd) M=$T/models; shift
[ -x $W/changes ] || (cd $T && gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=${SWIFT:-0} -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 src/changes.c -lm -o $W/changes) || exit 1
cd $W
export PRUNE=99,.8 CHOOSER=$M/pruner/tetris-only-1-24000-avg3000-medium.net PRUNER_NET=$M/pruner/five-642556484-8200-medium.net THREE=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt TWO=$M/adaptive/run1-two-ahead.txt
one(){ set -o pipefail; P=$1; a=$2; o=$W/out/$P-$a; [ -f $o.csv ] && return; O=$M/taught/tetris-only-1-24000-avg3000.bin; F=$M/playouts/tetris-only-1-searchfit.bin; N=$M/playouts/tetris-only-1-searchfit-440k-1.bin; Y=$M/leaves/tetris-only-1-both-play15.bin
 case $P in FO) A=$F B=$O pa=.0002 pb=.0002;; NO) A=$N B=$O pa=.00026 pb=.0002;; NF) A=$N B=$F pa=.00026 pb=.0002;; BO) A=$Y B=$O pa=.00025 pb=.0002;; BN) A=$Y B=$N pa=.00025 pb=.00026;; esac
 PRUNER_NET=$CHOOSER ADAPT=$THREE PRICE=$pa ./changes races $A 42001 $a $((a+24)) 2>/dev/null | PRUNER_NET=$CHOOSER ADAPT=$THREE PRICE=$pb ./changes choose $B 2>/dev/null | ADAPT=$TWO PRICE=.01 ./changes play $B 16 30 2>/dev/null > $o.p &&
 ADAPT=$TWO PRICE=.01 ./changes values $B < <(cut -d, -f1-9 $o.p) | cut -d, -f10-11 > $o.b && ADAPT=$TWO PRICE=.01 ./changes values $A < <(cut -d, -f1-9 $o.p) | cut -d, -f10-11 > $o.a && paste -d, $o.p $o.b $o.a > $o.tmp && [ $(wc -l < $o.p) = $(wc -l < $o.a) ] && mv $o.tmp $o.csv && rm $o.p $o.a $o.b || { echo "FAILED $P $a"; exit 255; }; }
export -f one; mkdir -p out
for a in $(seq 0 25 ${LAST:-1475}); do for P in "$@"; do echo $P $a; done; done | xargs -P${CORES:-4} -L1 bash -c 'one $0 $1' && echo ALL DONE || echo STOPPED
