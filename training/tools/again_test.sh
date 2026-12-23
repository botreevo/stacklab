#!/bin/bash
# The first look's test: what a fit gains over C, move by move, in 1,500 of its own races, seed 46001 (PLAN.md, as in again_fit.sh).
#   tools/again_test.sh WORK NET NAME [FIRST LAST]     writes WORK/test/NAME-RACE.csv, 25 races a file; finished files are kept. CORES=4
# RACER=binary plays the fit's races, for a network of another shape: src/changes.c built as here with its -DROWF= -DCOLF= -DHID=. SEED=46001 names the races.
# Read only when every fit's test is done: python3 tools/again_read.py WORK/test
cd "$(dirname "$0")/.."; mkdir -p $1/test; export W=$(cd $1 && pwd) N=$(realpath $2) NAME=$3 M=$PWD/models; export C=$M/playouts/tetris-only-1-leaffit-then-playouts-1.bin
[ -x $W/changes ] || gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 src/changes.c -lm -o $W/changes || exit 1
export RACER=${RACER:-$W/changes} SEED=${SEED:-46001}
export PRUNE=99,.8 CHOOSER=$M/pruner/tetris-only-1-24000-avg3000-medium.net THREE=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt
one(){ set -o pipefail; a=$1; o=$W/test/$NAME-$a; [ -f $o.csv ] && return
 PRUNER_NET=$CHOOSER ADAPT=$THREE PRICE=.00028 $RACER races $N $SEED $a $((a+24)) 2>/dev/null | PRUNER_NET=$CHOOSER ADAPT=$THREE PRICE=.00028 $W/changes choose $C 2>/dev/null |
 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt PRICE=.01 $W/changes play $C 16 30 2>/dev/null > $o.tmp && mv $o.tmp $o.csv || { echo "FAILED $NAME $a" >&2; exit 255; }; }; export -f one
seq ${4:-0} 25 ${5:-1475} | xargs -P${CORES:-4} -I{} bash -c 'one {}' && echo "$NAME done"
