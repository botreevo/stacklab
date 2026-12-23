#!/bin/bash
# Does a larger network hold more of the same labels? PLAN.md. tools/wide.sh WORK DIR...     every DIR/*.csv is a chunk of playout labels
# Values and leaves by the best player's network, then four fits, one core each (about 3 hours), then their tests (about 2 hours). Finished steps are kept.
# PY is a python with numpy. Read the result with tools/again_read.py WORK/test once everything is done.
set -e; cd "$(dirname "$0")/.."; T=$PWD/tools; tools/again_fit.sh $1 mix "" "${@:2}"; W=$(cd $1 && pwd); C=models/playouts/tetris-only-1-leaffit-then-playouts-1.bin; X="-DROWF=48 -DCOLF=32 -DHID=64"
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=1024"
[ -x $W/fit-wide ] || gcc $F $X fitted/searchfit.c -lm -o $W/fit-wide; [ -x $W/changes-wide ] || gcc $F $R $X src/changes.c -lm -o $W/changes-wide; cp -n $W/searchfit $W/fit-same
for s in 1 2; do ${PY:-python3} tools/widen.py $C $W/wide-$s.start 48 32 64 $s; cp $C $W/same-$s.start; done
for s in 1 2; do for k in wide same; do [ -f $W/$k-$s.bin ] || (SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=${EVERY:-6640} $W/fit-$k $s ${STEPS:-26560} $W/$k-$s.start $W/$k-$s.tmp $W/mix.txt $W/mix.few $W/mix.leaves $W/mix.few.leaves > $W/$k-$s.log && mv $W/$k-$s.tmp $W/$k-$s.bin) & done; done; for j in $(jobs -p); do wait $j; done
sha1sum $W/*-[12].bin
for s in 1 2; do SEED=46002 RACER=$W/changes-wide $T/again_test.sh $W $W/wide-$s.bin wide-$s $TESTS; SEED=46002 $T/again_test.sh $W $W/same-$s.bin same-$s $TESTS; done
