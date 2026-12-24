#!/bin/bash
# tools/deathbank.sh WORK SEED FIRST LAST RACES PLAYOUTS [CORES] : src/deathbank.c by the 1,000-piece record player, one file a seed from SEED+FIRST. Finished ones are kept.
set -e; mkdir -p $1; export W=$(cd $1 && pwd) S=$2 R=$5 N=$6; cd "$(dirname "$0")/.."; . tools/recordplayer.env
export PRUNER_NET=$PWD/models/pruner/tetris-only-1-by-losses-1-medium.net PRUNE=99,.7018 PRICE=.0004 LATER_WORTH=44 LATER_TRUTH=88 HOLES_FROM=1 HOLES_KEEP=.92 HOLES_PRICE=.0001
export ADAPT2=$PWD/models/adaptive/run1-two-ahead.txt PRICE2=.01 REC=$PWD/models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DMEMO=18 -DWAYS=2048 -DREPLIES=3 -DRACE_H=1000 -DLATER=1 -DMORE_ON_HOLES=1"
[ -x $W/deathbank ] || gcc $F src/deathbank.c -lm -o $W/deathbank
seq $3 $4 | xargs -P${7:-4} -I{} bash -c 'o=$W/$(($S+{})); [ -f $o.bank ] || { $W/deathbank $(($S+{})) $R $N $REC > $o.t 2> $o.err && mv $o.t $o.bank; }'
