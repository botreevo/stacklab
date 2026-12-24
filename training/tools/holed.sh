#!/bin/bash
# Do the labels on boards with holes teach more if they count for more? PLAN.md. tools/holed.sh WORK LEARN BIG     folders and files as for tools/sees.sh
# The same start, labels and steps as learn.sh's "same, all", with positions of two or more holes counting 8 times as much as the others, seeds 1 and 2. Finished steps
# are kept, and stopped fits go on. Read with ERRORS=1 tools/learnable.py, HOLES=2 too.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export W=$(cd $1 && pwd) L=$(cd $2 && pwd) BIG=$(realpath $3) S=models/leaves/tetris-only-1-leaffit-1.bin
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
[ -x $W/revalue ] || { gcc $F fitted/searchfit.c -lm -o $W/fit; gcc $F $R src/revalue.c -lm -o $W/revalue; }
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$PWD/models/pruner/five-642556484-8200-medium.net ADAPT=$PWD/models/adaptive/run1-two-ahead.txt
one(){ s=$1 o=$W/holed-8-$1
 [ -f $o.bin ] || { HOLED=8 SAVE=$o.state SAVES=500 SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=99999 $W/fit $s 21303 $S $o.tmp $L/8.txt $L/few $L/8.leaves $L/few.leaves >> $o.log && mv $o.tmp $o.bin && rm -f $o.state; }
 c=$W/big-holed-8-$s; [ -f $c.csv ] || { $W/revalue $o.bin < $BIG > $c.tmp && mv $c.tmp $c.csv; }; }; export -f one
seq 1 2 | xargs -P2 -I{} bash -c 'one {}'
sha1sum $W/holed-8-[12].bin; echo "all there"
