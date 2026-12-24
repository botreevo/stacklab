#!/bin/bash
# What would more search find on boards with holes? PLAN.md, "More thinking on boards with holes".  tools/holelook.sh WORK     Finished parts are kept.
set -e; mkdir -p $1; export H=$(cd $1 && pwd); cd "$(dirname "$0")/.."; . tools/recordplayer.env; export T=$PWD/tools CHEAP=$PWD/models/adaptive/run1-two-ahead.txt
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=2048"
[ -x $H/playout ] || { gcc $F src/holelook.c -lm -o $H/look; gcc $F -DREPLIES=3 src/race.c -lm -o $H/race; gcc $F -DREPLIES=3 src/playout.c -lm -o $H/playout; }
race(){ [ -f $H/race-$1.csv ] || { TIMES=$H/$1.t $H/race $1 $1 $RECORD_NET > $H/$1.r 2>/dev/null; mv $H/$1.t $H/$1.times; mv $H/$1.r $H/race-$1.csv; }; }
look(){ [ -f $H/p$1.look ] || { $H/look $RECORD_NET < $H/p$1.pos > $H/p$1.tmp; mv $H/p$1.tmp $H/p$1.look; }; }
play(){ o=$H/p$1.v$2; [ -f $o ] || { ADAPT=$CHEAP PRICE=.01 $H/playout $2 $3 30 $RECORD_NET < $H/p$1.l$2 > $o.tmp; mv $o.tmp $o; }; }; export -f race look play
seq 5000 5007 | xargs -P4 -I{} bash -c 'set -e; race {}'
[ -f $H/p99.pos ] || python3 $T/holelook.py positions $H
seq 0 99 | xargs -P4 -I{} bash -c 'set -e; look {}'
python3 $T/holelook.py ask $H
seq 0 99 | xargs -P4 -I{} bash -c 'set -e; play {} 1 64'
seq 0 99 | xargs -P4 -I{} bash -c 'set -e; play {} 2 1024'
# the second look: other settings, and 1,600 positions with one hole (parts 100-119)
[ -x $H/look2 ] || gcc $F -DROUND2=1 src/holelook.c -lm -o $H/look2
[ -f $H/p119.pos ] || python3 $T/holelook.py more $H
look2(){ [ -f $H/p$1.look2 ] || { $H/look2 $RECORD_NET < $H/p$1.pos > $H/p$1.tmp; mv $H/p$1.tmp $H/p$1.look2; }; }; export -f look2
seq 0 119 | xargs -P4 -I{} bash -c 'set -e; look2 {}'
python3 $T/holelook.py ask2 $H
play2(){ o=$H/p$1.v3; [ -f $o ] || { ADAPT=$CHEAP PRICE=.01 $H/playout 2 1024 30 $RECORD_NET < $H/p$1.l3 > $o.tmp; mv $o.tmp $o; }; }; export -f play2
seq 0 119 | xargs -P4 -I{} bash -c 'set -e; play2 {}'
echo "second look done"
