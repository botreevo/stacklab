#!/bin/bash
# Tetrises against time a move, today's record player with plain search: PLAN.md, "One curve of Tetrises against time".   tools/timecurve.sh OUT [CORES]     Finished files are kept: run it again to go on.
# Plays every setting below on blocks 896-899, cheapest first. OUT/NAME-BLOCK-RACE.csv: src/lookrace.c's lines for 8 races, with the luck of the pieces added at the end.   TIMING=1 prints ms a move on block 60, one at a time.
set -e; mkdir -p $1; export O=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; . tools/together.env; unset LOOK; export M=$PWD/models
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1"
# name, replies, memo, price, price on holes, kept, kept on holes
export SETTINGS="t0.2 3 16 .006 .004 .7368 .8336
t0.4 3 16 .0022 .00145 .7368 .8336
t2.4 3 18 .0004 .000264 .95 .95
t6 3 18 .00005 .000033 .95 .95
t20 6 18 .00001 .0000066 .95 .95
tlook 12 20 .00000625 .0000041 .98 .98"
[ -x $O/luck ] || { while read n r m x; do gcc $F -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=$r -DTETRIS_ONLY=1 -DRACE_H=340 -DWAYS=1024 -DMORE_ON_HOLES=1 -DMEMO=$m src/lookrace.c -lm -o $O/play-$n; done <<<"$SETTINGS"; gcc $F -DSWIFT=1 src/luck.c -lm -o $O/luck; }
use(){ read n r m p hp k hk < <(grep "^$1 " <<<"$SETTINGS"); export PRICE=$p HOLES_PRICE=$hp PRUNE=99,$k HOLES_KEEP=$hk; }; export -f use
one(){ o=$O/$1-$2-$3; [ -f $o.csv ] && return; use $1
 TIMES=$o.times RACES=$3-$(($3+7)) $O/play-$1 $2 $2 $RECORD_NET > $o.races && $O/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.luck &&
 [ $(wc -l < $o.races) = 9 ] && paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv || { echo "FAILED $1 $2 $3" >&2; exit 255; }; }; export -f one
if [ "$TIMING" ]; then for n in $(cut -d' ' -f1 <<<"$SETTINGS"); do use $n; RACES=0-15 $O/play-$n 60 60 $RECORD_NET 2>/dev/null | awk -F, -v n=$n 'NR>1{s+=$12;p+=$7}END{print n","1000*s/p}'; done; exit; fi
while read n x; do for b in 896 897 898 899; do for a in $(seq 0 8 248); do echo $n $b $a; done; done; done <<<"$SETTINGS" | xargs -P${2:-4} -L1 bash -c 'one $0 $1 $2'
touch $O/alldone
