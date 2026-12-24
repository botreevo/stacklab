#!/bin/bash
# The new pruner on play for the 1,000-piece record player (PLAN.md, "The same for the 1,000-piece record player").  tools/pruneplay1000.sh WORK NEW.net     Finished parts are kept.
set -e; mkdir -p $1; export H=$(cd $1 && pwd) NET=$(realpath $2); cd "$(dirname "$0")/.."; . tools/recordplayer.env; export CHEAP=$PWD/models/adaptive/run1-two-ahead.txt
export PRICE=.0004 LATER_WORTH=44 RECORD_NET=$PWD/models/survival/tetris-only-1-leaffit-then-playouts-1-dial-risk.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DMEMO=18 -DWAYS=2048 -DREPLIES=3 -DRACE_H=1000 -DLATER=1"
[ -x $H/playout ] || for p in race choices playout; do gcc $F src/$p.c -lm -o $H/$p; done
race(){ o=$H/$1-$2; [ -f $o.times ] || { RACES=$2-$(($2+63)) TIMES=$o.t $H/race $1 $1 $RECORD_NET > $o.csv 2>/dev/null; mv $o.t $o.times; }; }
one(){ PRUNE=99,$1 PRUNER_NET=$NET $H/choices $RECORD_NET < $H/share.pos > $H/s@$1; }
look(){ [ -f $H/p$1.new ] || { $H/choices $RECORD_NET < $H/p$1.pos > $H/p$1.old; PRUNE=99,$SHARE PRUNER_NET=$NET $H/choices $RECORD_NET < $H/p$1.pos > $H/p$1.tmp; mv $H/p$1.tmp $H/p$1.new; }; }
play(){ [ -f $H/p$1.v ] || { ADAPT=$CHEAP PRICE=.01 LATER_TRUTH=88 $H/playout 3 256 30 $RECORD_NET < $H/p$1.ask > $H/p$1.tv; mv $H/p$1.tv $H/p$1.v; }; }; export -f race one look play
for b in $(seq 5030 5037); do for r in 0 64 128 192; do echo $b $r; done; done | xargs -P4 -L1 bash -c 'set -e; race $0 $1'; date -u
[ -f $H/p99.pos ] || python3 tools/pruneplay.py positions $H
$H/choices $RECORD_NET < $H/share.pos > $H/s.old; printf '%s\n' .55 .6 .65 .7 .75 .8 | xargs -P4 -I{} bash -c 'set -e; one {}'
export SHARE=$(python3 tools/pruneplay.py share $H $H/s.old $H/s@.55 $H/s@.6 $H/s@.65 $H/s@.7 $H/s@.75 $H/s@.8); echo share $SHARE
seq 0 99 | xargs -P4 -I{} bash -c 'set -e; look {}'; date -u; python3 tools/pruneplay.py ask $H ${MOST:-1700}
seq 0 99 | xargs -P4 -I{} bash -c 'set -e; play {}'; date -u; python3 tools/pruneplay.py read $H $H/result.csv
