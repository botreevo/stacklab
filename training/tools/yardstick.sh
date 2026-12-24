#!/bin/bash
# Values the held-out positions with every network in the size comparison, two pieces ahead: PLAN.md. tools/yardstick.sh WORK BIG FIVE1 FIVE2     minutes in all
# FIVE1 and FIVE2: the 5 times networks after their 5,000 updates for Tetrises only, averaged over 1,000. Read with tools/yardstick.py WORK.
set -e; mkdir -p $1; export W=$(cd $1 && pwd) BIG=$(realpath $2) A=$(realpath $3) B=$(realpath $4); cd "$(dirname "$0")/.."; M=$PWD/models
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=1 -DEXPECT=1 -DTETRIS_ONLY=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
gcc $F -DWIDTH=16 src/revalue.c -lm -o $W/v-normal; gcc $F -DWIDTH=40 -DROWF=56 -DCOLF=32 -DHID=160 src/revalue.c -lm -o $W/v-five; gcc $F -DWIDTH=16 -DCOLF=0 -DRESIDUAL=0 src/revalue.c -lm -o $W/v-rows; gcc $F -DWIDTH=24 -DROWF=40 -DCOLF=0 -DHID=112 -DRESIDUAL=0 src/revalue.c -lm -o $W/v-rowsbig
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt
one(){ $W/v-$1 $3 < $BIG > $W/$2.tmp && mv $W/$2.tmp $W/$2.csv; }; export -f one
{ for i in 1 2; do echo normal record$([ $i = 2 ] && echo -twin || true)-$i $M/playouts/tetris-only-1-leaffit-then-playouts-$i.bin; echo normal taught-$i $M/taught/tetris-only-$i-24000-avg3000.bin; done
 echo normal fitted-1 $M/leaves/tetris-only-1-leaffit-1.bin; echo five five-tetris-1 $A; echo five five-tetris-2 $B; i=0
 for s in 1275129357 2469936583 2501002904 642556484; do i=$((i+1)); echo normal normal-27800-$i $M/onephase-tetris-$s-27800-avg1000.bin; echo normal normal-51800-$i $M/onephase-tetris-$s-51800-avg3000.bin
  for u in 27800 52800 79200 105600; do echo rows rows-$u-$i $M/rows-$s-$u-avg1000.bin; done; done; i=0
 for s in 642556484 1103189712 3626284108; do i=$((i+1)); echo rowsbig rowsbig-27800-$i $M/rows92497-$s-27800-avg1000.bin; done; } | xargs -P4 -L1 bash -c 'one "$@"' x
echo "all there"
