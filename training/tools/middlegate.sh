#!/bin/bash
# The gate of PLAN.md, "A network for the long middle of 1,000 pieces". Finished parts are kept.
#   tools/middlegate.sh WORK races [CORES]                 1,024 races by the 1,000-piece record player, blocks 5200-5203, and the positions
#   MOST=n PLAYOUTS=n tools/middlegate.sh WORK NAME=NET.bin [CORES]     its survival output, its price, its choices, and the playouts of those that differ
#     CALM=n: that many playouts for boards under 13 rows and 5 covered gaps. PLAYOUTS=16 CALM=8 costs a third of 32 everywhere and makes the error about 1.3 times (results/middle/spend.csv)
# Then python3 tools/middlegate.py read WORK NAME...
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; export CHEAP=$PWD/models/adaptive/run1-two-ahead.txt LATER_WORTH=44 REC=$PWD/models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin AT=.0004
[ -z "$NEWPRUNER" ] || export PRUNER_NET=$(realpath $NEWPRUNER) PRUNE=99,.7018
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DMEMO=18 -DWAYS=2048 -DREPLIES=3 -DRACE_H=1000 -DLATER=1"
for p in race choices playout alive; do [ -x $W/$p ] || gcc $F -DFROM_LEFT=341 src/$p.c -lm -o $W/$p; done
race(){ o=$W/$1-$2; [ -f $o.times ] || { RACES=$2-$(($2+63)) TIMES=$o.t PRICE=$AT $W/race $1 $1 $REC > $o.csv 2>/dev/null; mv $o.t $o.times; }; }
# all positions, in 8 parts
choose(){ o=$W/$1.all.$4; [ -f $o ] || { awk "NR%8==$4" $W/all.pos | PRICE=$3 $W/choices $2 > $o.t; mv $o.t $o; }; }
play(){ o=$W/$1.$2; [ $2 -lt 40 ] || PLAYOUTS=$CALM; [ -f $o.v ] || { ADAPT=$CHEAP PRICE=.01 LATER_TRUTH=88 $W/playout 5 $PLAYOUTS 30 $REC < $o.ask > $o.t; mv $o.t $o.v; }; }; export -f race choose play
all(){ [ -f $W/$1.all ] || { seq 0 7 | xargs -P$4 -I{} bash -c "set -e; choose $1 $2 $3 {}"; cat $W/$1.all.? > $W/$1.t; mv $W/$1.t $W/$1.all; }; }
if [ $2 = races ]; then N=${3:-4}; for b in 5200 5201 5202 5203; do for r in 0 64 128 192; do echo $b $r; done; done | xargs -P$N -L1 bash -c 'set -e; race $0 $1'
 [ -f $W/all.pos ] || python3 tools/middlegate.py positions $W 0; [ -f $W/record.price ] || { PRICE=$AT $W/choices $REC < $W/price.pos > $W/t; mv $W/t $W/record.price; }; all record $REC $AT $N; exit; fi
n=${2%%=*} N=${3:-4}; export CALM PLAYOUTS=${PLAYOUTS:-32}; [ -f $W/$n.bin ] || python3 tools/middlehead.py $W/alive $W/5200-0.times ${2#*=} $REC $W/$n.bin
if [ ! -f $W/$n.at ]; then for p in .00034 .0004 .00047; do echo $p; done | xargs -P3 -I{} bash -c "PRICE={} $W/choices $W/$n.bin < $W/price.pos > $W/$n.p{}"; python3 tools/middlegate.py price $W/record.price .00034=$W/$n.p.00034 .0004=$W/$n.p.0004 .00047=$W/$n.p.00047 > $W/$n.at; fi
all $n $W/$n.bin $(cat $W/$n.at) $N; [ -f $W/$n.json ] || python3 tools/middlegate.py ask $W $n ${MOST:-1000000}
seq 0 $([ -z "$CALM" ] && echo 39 || echo 79) | xargs -P$N -I{} bash -c "set -e; play $n {}"; date -u
