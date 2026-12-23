#!/bin/bash
# The 36/24/96 arm of tools/wide.sh: PLAN.md, "The same test with more hidden units". tools/hidden.sh WORK     WORK has mix.txt, mix.few and their .leaves, as wide.sh makes them
# Two fits, one core each, then their tests on every core. Finished steps are kept. PY is a python with numpy.
set -e; cd "$(dirname "$0")/.."; T=$PWD/tools; W=$(cd $1 && pwd); C=models/playouts/tetris-only-1-leaffit-then-playouts-1.bin; X="-DROWF=36 -DCOLF=24 -DHID=96"
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=1024"
[ -x $W/fit-hidden ] || gcc $F $X fitted/searchfit.c -lm -o $W/fit-hidden; [ -x $W/changes-hidden ] || gcc $F $R $X src/changes.c -lm -o $W/changes-hidden
for s in 1 2; do [ -f $W/hidden-$s.bin ] || (${PY:-python3} tools/widen.py $C $W/hidden-$s.start 36 24 96 $s; SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=${EVERY:-6640} $W/fit-hidden $s ${STEPS:-26560} $W/hidden-$s.start $W/hidden-$s.tmp $W/mix.txt $W/mix.few $W/mix.leaves $W/mix.few.leaves > $W/hidden-$s.log && mv $W/hidden-$s.tmp $W/hidden-$s.bin) & done; for j in $(jobs -p); do wait $j; done
sha1sum $W/hidden-[12].bin
for s in 1 2; do SEED=46002 RACER=$W/changes-hidden $T/again_test.sh $W $W/hidden-$s.bin hidden-$s $TESTS; done
