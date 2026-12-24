#!/bin/bash
# Does a look at close calls pay at 1,000 pieces? (PLAN.md).  tools/closelook.sh WORK STEP [CORES]     Finished parts are kept.
#   build, races (blocks 5210-5213 by the 1,000-piece record player, and the positions), look NAME DEEP, search NAME KEEP PRICE HOLES_KEEP HOLES_PRICE, play. Then tools/closelook.py read WORK
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env
export PRUNER_NET=$PWD/models/pruner/tetris-only-1-by-losses-1-medium.net PRUNE=99,.7018 PRICE=.0004 LATER_WORTH=44 HOLES_FROM=1 HOLES_KEEP=.92 HOLES_PRICE=.0001 MARGIN=${MARGIN:-80}
export REC=$PWD/models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin CHEAP=$PWD/models/adaptive/run1-two-ahead.txt N=${N:-4}
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DMEMO=18 -DWAYS=2048 -DREPLIES=3 -DRACE_H=1000 -DLATER=1"
race(){ o=$W/$1-$2; [ -f $o.times ] || { RACES=$2-$(($2+31)) TIMES=$o.t $W/race $1 $1 $REC > $o.csv 2> /dev/null; mv $o.t $o.times; }; }
part(){ o=$W/$1.$3; [ -f $o ] || { $W/$2 $REC < $W/pos.$3 > $o.t; mv $o.t $o; }; }
play(){ o=$W/play.$1; [ -f $o.v ] || { n=16; [ $1 -ge 40 ] && n=8; PRUNE=99,.7018 ADAPT=$CHEAP PRICE=.01 LATER_TRUTH=88 $W/playout 5 $n 30 $REC < $o.ask > $o.t; mv $o.t $o.v; }; }; export -f race part play
each(){ xargs -P$N -L1 bash -c "set -e; $1"; }
case $2 in
build) for p in race choices closelook; do gcc $F -DMORE_ON_HOLES=1 src/$p.c -lm -o $W/$p; done; gcc $F src/playout.c -lm -o $W/playout;;
races) for b in 5210 5211 5212 5213; do for r in $(seq 0 32 224); do echo $b $r; done; done | each 'race $0 $1'; python3 tools/closelook.py positions $W;;
look) export DEEP=$4 K=$3; seq 0 ${LAST:-63} | each 'part $K closelook $0';;
search) export K=$3 PRUNE=99,$4 PRICE=$5 HOLES_KEEP=$6 HOLES_PRICE=$7; seq 0 ${LAST:-63} | each 'part $K choices $0';;
play) python3 tools/closelook.py ask $W; seq 0 79 | each 'play $0';;
all) # every setting of the plan on all positions, and the playouts
 MARGIN=80 bash tools/closelook.sh $W look look0 0; MARGIN=40 bash tools/closelook.sh $W look look9 .9; MARGIN=40 bash tools/closelook.sh $W look look97 .97
 bash tools/closelook.sh $W search price .7018 .0002 .92 .00005; bash tools/closelook.sh $W search k85 .85 .0004 .96 .0001; bash tools/closelook.sh $W search k95 .95 .0004 .97 .0001; bash tools/closelook.sh $W search k95p .95 .0002 .98 .00005; bash tools/closelook.sh $W play;;
esac
