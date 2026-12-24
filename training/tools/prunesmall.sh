#!/bin/bash
# A pruner taught by what it loses, for the best small network (PLAN.md).  tools/prunesmall.sh WORK STEP     STEP: start, train, judge or play. Finished parts are kept.
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; M=$PWD/models; export NET=$PWD/results/small-step/more-2.bin H=$W/play
export PRUNE=99,.8 OLD=$M/pruner/xs-copy1-0001-20000-medium.net ADAPT=$M/adaptive/xs2-tetris-4-20000-two-ahead.txt PRICE=.27; export PRUNER_NET=$OLD
S="-DROWF=12 -DCOLF=8 -DHID=32"; F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2"
labels(){ for i in 1 2 3 4; do [ -f $W/$1$i.bin ] || { $W/b/prunedata $2$i $3 $NET > $W/$1$i.tmp && mv $W/$1$i.tmp $W/$1$i.bin; } & done; wait; }
judge(){ $W/prunetrain judge $1 $2 > $3; }
case $2 in
start) make -s ARCH=native SPATIAL=1 WIDTH=8 CAP=340 DELTA=2 CFLAGS="-DTETRIS_ONLY=1 $S" BUILD=$W/b $W/b/prunedata; gcc $F -ffast-math -fopenmp -DWIDTH=16 -DSEARCH=0 src/prunetrain.c -lm -o $W/prunetrain
 labels first 7787000 15; cat $W/first?.bin > $W/first.bin; judge $OLD $W/first.bin $W/first-old.csv; judge $M/pruner/tetris-only-1-by-losses-3-medium.net $W/first.bin $W/first-large.csv; python3 tools/prunejudge.py old=$W/first-old.csv large=$W/first-large.csv;;
train) labels learn 7785000 480; T=10 $W/prunetrain $3 $W/new.net 1 40000 .001 0 3 $W/learn?.bin;; # $3: where it starts from
judge) labels test 7786000 60; cat $W/test?.bin > $W/test.bin; judge $OLD $W/test.bin $W/old.csv; judge $W/new.net $W/test.bin $W/new.csv; judge $M/pruner/tetris-only-1-by-losses-3-medium.net $W/test.bin $W/large.csv; python3 tools/prunejudge.py old=$W/old.csv new=$W/new.csv large=$W/large.csv;;
play) mkdir -p $H; export NEW=$W/new.net
 for p in race choices playout; do [ -x $H/$p ] || gcc $F -fopenmp-simd -DWIDTH=8 $S -DFAST=1 -DSWIFT=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=2048 -DREPLIES=3 src/$p.c -lm -o $H/$p; done
 race(){ [ -f $H/$1.times ] || { TIMES=$H/$1.t $H/race $1 $1 $NET > $H/$1.csv 2>/dev/null; mv $H/$1.t $H/$1.times; }; }
 one(){ PRUNE=99,$1 PRUNER_NET=$NEW $H/choices $NET < $H/share.pos > $H/s@$1; }
 look(){ [ -f $H/p$1.new ] || { $H/choices $NET < $H/p$1.pos > $H/p$1.old; PRUNE=99,$SHARE PRUNER_NET=$NEW $H/choices $NET < $H/p$1.pos > $H/p$1.tmp; mv $H/p$1.tmp $H/p$1.new; }; }
 play(){ [ -f $H/p$1.v ] || { $H/playout 3 256 30 $NET < $H/p$1.ask > $H/p$1.tv; mv $H/p$1.tv $H/p$1.v; }; }; export -f race one look play
 seq 5040 5047 | xargs -P4 -I{} bash -c 'set -e; race {}'; [ -f $H/p99.pos ] || python3 tools/pruneplay.py positions $H
 $H/choices $NET < $H/share.pos > $H/s.old; printf '%s\n' .5 .55 .6 .65 .7 .75 .8 .85 | xargs -P4 -I{} bash -c 'set -e; one {}'
 export SHARE=$(python3 tools/pruneplay.py share $H $H/s.old $H/s@.5 $H/s@.55 $H/s@.6 $H/s@.65 $H/s@.7 $H/s@.75 $H/s@.8 $H/s@.85); echo share $SHARE
 seq 0 99 | xargs -P4 -I{} bash -c 'set -e; look {}'; date -u; python3 tools/pruneplay.py ask $H ${MOST:-1700}
 seq 0 99 | xargs -P4 -I{} bash -c 'set -e; play {}'; date -u; python3 tools/pruneplay.py read $H $H/result.csv;;
esac
