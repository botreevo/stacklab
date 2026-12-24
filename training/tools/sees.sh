#!/bin/bash
# Is it what the network can see? PLAN.md. tools/sees.sh WORK LEARN BIG     LEARN: tools/learn.sh's folder, for its labels, BIG: the held-out positions
# Fits from the same start and labels as learn.sh's "same, all", with one more way of reading the board, two seeds each, four at a time. Finished steps are kept, and stopped
# fits go on. KINDS="patterns" runs that one, which the plan holds back. Read with tools/learnable.py, HOLES=2 too. holesfast and cellsfast give the new weights ten times the learning rate.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export W=$(cd $1 && pwd) L=$(cd $2 && pwd) BIG=$(realpath $3) S=models/leaves/tetris-only-1-leaffit-1.bin
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
for k in holes:-DSEES=1 cells:-DSEES=2 patterns:-DDEEP=1; do n=${k%%:*}; [ -x $W/revalue-$n ] || { gcc $F ${k#*:} fitted/searchfit.c -lm -o $W/fit-$n; gcc $F $R ${k#*:} src/revalue.c -lm -o $W/revalue-$n; }; for s in 1 2; do python3 tools/sees.py $S $W/$n-$s.start $n $s; done; done
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$PWD/models/pruner/five-642556484-8200-medium.net ADAPT=$PWD/models/adaptive/run1-two-ahead.txt
one(){ k=$1 s=$2 n=${1%fast} o=$W/$1-8-$2; [ $k = $n ] && r=1 || r=10
 [ -f $o.bin ] || { NEWRATE=$r SAVE=$o.state SAVES=500 SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=99999 $W/fit-$n $s 21303 $W/$n-$s.start $o.tmp $L/8.txt $L/few $L/8.leaves $L/few.leaves >> $o.log && mv $o.tmp $o.bin && rm -f $o.state; }
 c=$W/big-$k-8-$s; [ -f $c.csv ] || { $W/revalue-$n $o.bin < $BIG > $c.tmp && mv $c.tmp $c.csv; }; }; export -f one
for k in ${KINDS:-holes cells holesfast cellsfast}; do for s in 1 2; do echo $k $s; done; done | xargs -P4 -L1 bash -c 'one "$@"' x
sha1sum $W/*-8-[12].bin; echo "all there"
