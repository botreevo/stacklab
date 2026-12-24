#!/bin/bash
# The look four ahead at close calls against the record player, race for race: PLAN.md, "The look alone, raced".   tools/lookrace.sh OUT FIRST LAST [CORES]     Finished files are kept: run it again to go on.
# Writes OUT/look-BLOCK-RACE.csv and OUT/plain-...: src/lookrace.c's lines for 8 races with the luck of the pieces, in points by the usual judge (taught seed 1), added at the end.
set -e; mkdir -p $1; export O=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; . tools/together.env; export M=$PWD/models WEIGHTS=${WEIGHTS:-0.130007,-1.2667,1.898,-2.23922}
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1"
[ -x $O/luck ] || { for m in 18 20; do gcc $F -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DWAYS=1024 -DMORE_ON_HOLES=1 -DMEMO=$m src/lookrace.c -lm -o $O/play$m; done; gcc $F -DSWIFT=1 src/luck.c -lm -o $O/luck; }
one(){ for p in look plain; do o=$O/$p-$1-$2; [ -f $o.csv ] && continue
 if [ $p = look ]; then export LOOK=$WEIGHTS; b=$O/play20; else unset LOOK; b=$O/play18; fi
 TIMES=$o.times RACES=$2-$(($2+7)) $b $1 $1 $RECORD_NET > $o.races && $O/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.luck &&
 [ $(wc -l < $o.races) = 9 ] && paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv || { echo "FAILED $p $1 $2" >&2; exit 255; }; done; }; export -f one
for b in $(seq $2 $3); do for a in $(seq 0 8 ${LASTRACE:-248}); do echo $b $a; done; done | xargs -P${4:-4} -L1 bash -c 'one $0 $1'
touch $O/alldone
