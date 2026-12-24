#!/bin/bash
# Playout labels for fitted/searchfit.c, one CSV a chunk of 1,000 positions, about 55 s a core. Resumable: run it again and it makes what's missing.
#   tools/playout_labels.sh OUT FIRST LAST [CORES]     a chunk's number is its seed: it names its races, so no two may be the same
# NET=models/other.bin plays and labels with another network of the same well side; Tetris-only 1 if not given. SHAPE="-DCOLF=0 -DRESIDUAL=0" gives its shape if it isn't the usual one.
# PIECES=1000 is for races of that length and a network that plans as far; 340 if not given.
# PRUNER= and TABLE= (two ahead) are the search's, borrowed ones if not given.
set -e; cd "$(dirname "$0")/.."; export NET=$(realpath "${NET:-models/taught/tetris-only-1-24000-avg3000.bin}"); export O=$1 M=$PWD/models T=$PWD/tools; mkdir -p $O; O=$(cd $O && pwd)
[ -x $O/headroom ] || gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=${PIECES:-340} -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=${SWIFT:-0} -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=${PIECES:-340} -DMEMO=18 -DWAYS=1024 $SHAPE src/headroom.c -lm -o $O/headroom
PRUNER=$(realpath "${PRUNER:-$M/pruner/five-642556484-8200-medium.net}") TABLE=$(realpath "${TABLE:-$M/adaptive/run1-two-ahead.txt}")
export PRUNE=99,.8 PRUNER_NET=$PRUNER ADAPT=$TABLE ADAPT2=$TABLE PRICE=.01 PRICE2=.01 WITHIN=10 GAP=75 STEP=4
one(){ o=$O/$1; [ -f $o.csv ] && return; BOARDS=$o.b $O/headroom $1 1000 6 $NET > $o.p 2>/dev/null && python3 $T/playout_labels.py $o.p $o.b $1 > $o.tmp && mv $o.tmp $o.csv && rm $o.p $o.b || { echo "FAILED $1" >&2; exit 255; }; }; export -f one
seq $2 $3 | xargs -P${4:-4} -I{} bash -c 'one {}'
