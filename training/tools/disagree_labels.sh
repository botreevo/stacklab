#!/bin/bash
# Playout labels where the best 340 network and its near-equals choose differently, on its own races: PLAN.md, "Does repeating the step from the new network gain again?", third kind
#   tools/disagree_labels.sh OUT FIRST LAST [CORES]     a chunk is 20 races, named by its seed; about 115 s of core time. Finished chunks are kept: run it again to go on.
# OUT/SEED.csv is as tools/playout_labels.sh makes, but with search values 0 (src/revalue.c fills them in). OUT/SEED.sec is its core time, finding the positions included.
set -e; mkdir -p $1; export O=$(cd $1 && pwd); cd "$(dirname "$0")/.."; export M=$PWD/models T=$PWD/tools
[ -x $O/changes ] || gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=${SWIFT:-0} -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 src/changes.c -lm -o $O/changes
export PRUNE=99,.8 C=$M/playouts/tetris-only-1-leaffit-then-playouts-1.bin
work(){ o=$O/$1; export PRUNER_NET=$M/pruner/tetris-only-1-24000-avg3000-medium.net ADAPT=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt
 PRICE=.00028 $O/changes races $C $1 0 19 > $o.m &&
 PRICE=.00025 $O/changes choose $M/leaves/tetris-only-1-both-play15.bin < $o.m > $o.c1 && PRICE=.00026 $O/changes choose $M/playouts/tetris-only-1-searchfit-440k-1.bin < $o.m > $o.c2 &&
 PRICE=.00026 $O/changes choose $M/playouts/tetris-only-1-searchfit-440k-2.bin < $o.m > $o.c3 && PRICE=.0002 $O/changes choose $M/taught/tetris-only-1-24000-avg3000.bin < $o.m > $o.c4 &&
 python3 $T/disagree.py $o.m $o.c1 $o.c2 $o.c3 $o.c4 > $o.pos &&
 PRICE=.01 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt $O/changes label $C 16 10 < $o.pos > $o.tmp; }
one(){ o=$O/$1; [ -f $o.csv ] && return; TIMEFORMAT=%U; { time work $1 2>/dev/null; } 2> $o.tm && [ -s $o.tmp ] && [ $(cut -d, -f3 $o.tmp | sort -u | wc -l) = $(wc -l < $o.pos) ] && mv $o.tm $o.sec && mv $o.tmp $o.csv && rm $o.m $o.c? $o.pos || { echo "FAILED $1" >&2; exit 255; }; }; export -f work one
seq $2 $3 | xargs -P${4:-4} -I{} bash -c 'one {}'
echo "$(ls $O/*.csv | wc -l) chunks, $(cat $O/*.sec | awk '{a+=$1}END{print int(a)}') core-seconds, $(cat $O/*.csv | awk -F, '$5==0' | wc -l) positions"
