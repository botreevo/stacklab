#!/bin/bash
# A pruner taught by what it loses, for a new network of the record's shape (PLAN.md, "A third round at 340 pieces").  tools/prunefor.sh NETWORK WORK
# 8 minutes of labels, 25 of training and 2 of testing, on four cores. Writes WORK/new.net and WORK/result.txt. Finished parts are kept.
set -e; NET=$(realpath $1); mkdir -p $2; W=$(cd $2 && pwd); cd "$(dirname "$0")/.."; P=$PWD/models/pruner; FROM=$P/tetris-only-1-by-losses-3-medium.net OLD=$P/tetris-only-1-24000-avg3000-medium.net; SEED=${SEED:-7792000}
make -s ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2 CFLAGS="-DTETRIS_ONLY=1" BUILD=$W/b $W/b/prunedata
gcc -O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp -DBANDROWS=5 -DCAP=340 -DDECAY=0 -DDELTA=2 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DWIDTH=16 -Isrc -DSEARCH=0 src/prunetrain.c -lm -o $W/prunetrain
labels(){ for i in 1 2 3 4; do [ -f $W/$1$i.bin ] || { $W/b/prunedata $2$i $3 $NET > $W/$1$i.tmp && mv $W/$1$i.tmp $W/$1$i.bin; } & done; wait; }
labels learn $SEED ${LABEL:-480}; [ -f $W/trained ] || { T=10 $W/prunetrain $FROM $W/new.net 1 ${STEPS:-40000} .001 0 3 $W/learn?.bin > $W/train.log; touch $W/trained; }
labels test $((SEED+1000)) ${TEST:-90}; cat $W/test?.bin > $W/test.bin; for p in old:$OLD from:$FROM new:$W/new.net; do $W/prunetrain judge ${p#*:} $W/test.bin > $W/${p%%:*}.csv; done
python3 tools/prunejudge.py old=$W/old.csv from=$W/from.csv new=$W/new.csv > $W/result.txt; grep -v apart $W/result.txt; echo finished
