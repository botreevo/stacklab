#!/bin/bash
# One part of a perfect-ten match, for a machine that has nothing yet but this repository:   STORE="python3 PATH/store.py" tools/tensjob.sh match|title|sides|whole FIRST OUT
#   match   10,000 deals from FIRST by both players of PLAN.md, "Are small mistakes worth tens?" (tools/tensmall.sh). Kept as w5/tensmall-FIRST.tgz. FIRST is 106,000,000 to 106,230,000 in steps of 10,000
#   title   the same two, both asking ten-counted-1 with 11 or fewer to come, as the best player does. Kept as w5/tenstitle-FIRST.tgz. FIRST is 107,000,000 to 107,230,000 in steps of 10,000
#   sides   10,000 deals from FIRST by the player that asks both ways round, "Know both sides". Kept as w5/tensides-FIRST.tgz. FIRST is 100,000,000 or 100,010,000
#   whole   10,000 deals from FIRST by the network taught by whole games, "Learn from what the best player made of its boards". Kept as w5/tenswhole-FIRST.tgz. FIRST is 106,000,000 to 106,050,000 in steps of 10,000. About half as long as the others
# About 55 minutes on four cores with AVX-512. Stopped, it goes on from the finished files in OUT. It prints no score, and none should be read: the marks are read once, over all parts together.
# Ends with JOBDONE, only once the store has the part. A part the store already has is left alone. GAMES=250 is a trial: nothing is kept in the store.
set -e -o pipefail; kind=$1 first=$2; [ -n "$STORE" ] && [ -n "$3" ]; mkdir -p "$3"; O=$(realpath "$3"); cd "$(dirname "$0")/.."; games=${GAMES:-10000}
case $kind in match) name=tensmall-$first.tgz;; title) name=tenstitle-$first.tgz;; sides) name=tensides-$first.tgz;; whole) name=tenswhole-$first.tgz;; *) exit 2;; esac
have(){ $STORE ls w5/$name | grep -q "$name"; }
if have; then echo "the store has w5/$name already"; echo JOBDONE; exit; fi
grep -q avx512f /proc/cpuinfo || { echo "no AVX-512 here"; exit 1; }
sum(){ [ "$(sha1sum 2>/dev/null $1 | cut -d" " -f1)" = $2 ]; }
mkdir -p build; sum build/table10.bin ce766811a4ee83bb980a877ef0c08e3822cdd13a || { $STORE get turbo13/table10.bin.gz $O/table10.gz.tmp > /dev/null; gunzip -c < $O/table10.gz.tmp > build/table10.bin.t; mv build/table10.bin.t build/table10.bin; rm $O/table10.gz.tmp; sum build/table10.bin ce766811a4ee83bb980a877ef0c08e3822cdd13a; }
[ $kind != title ] || export SECOND=$PWD/models/hundred/ten-counted-1.bin
if [ $kind = match ] || [ $kind = title ]; then T=$O/twice-2.bin; sum $T 6344cf0171ed7dd6c3cdd89a7ac458de8cd09578 || { rm -f $T; $STORE get turbo4/ten-candidate-1-lessons-gap200-twice-seed2.bin $T > /dev/null; sum $T 6344cf0171ed7dd6c3cdd89a7ac458de8cd09578; }
 tools/tensmall.sh $O $T $first $games 4; players="today taught"
else
 F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512"
 [ -x $O/turned ] || { gcc $F src/tentime.c -lm -o $O/turned.x; mv $O/turned.x $O/turned; }
 if [ $kind = sides ]; then who=both; export TURN=1 M=b:$PWD/models/hundred/ten-candidate-1.bin; else who=whole; export M=$O/whole.bin; sum $M 3f10fc81f98eed0e129ae14876dff1899937ab4f || { rm -f $M; $STORE get w5/ten-candidate-1-whole-games-1.bin $M > /dev/null; sum $M 3f10fc81f98eed0e129ae14876dff1899937ab4f; }; fi
 export who O MARGIN=1 PRUNE=8,.85 REPLIES=3 BELIEVE=10 FLOOR=1e-6 TABLE=10 LASTDEEP=1 TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net SETTINGS=$PWD/tools/tentime.txt
 SPLIT=$(grep '^deep80-12-85-t80-last ' $SETTINGS | cut -d' ' -f2); export SPLIT; [ -n "$SPLIT" ]
 one(){ o=$O/$who-$1; [ -f $o.csv ] && return; TRACE=$o.trace.t $O/turned $1 250 $M > $o.t && [ $(wc -l < $o.t) = 251 ] && mv $o.trace.t $o.trace && mv $o.t $o.csv || { echo "FAILED $who $1" >&2; exit 255; }; }; export -f one
 for((d=first;d<first+games;d+=250)); do echo $d; done | xargs -P4 -L1 bash -c 'one $0'; players=$who
fi
for((d=first;d<first+games;d+=250)); do for p in $players; do echo $p-$d.csv; echo $p-$d.trace; done; done > $O/list-$first; t=$O/$name.tmp; tar czf $t -C $O -T $O/list-$first
if [ $games = 10000 ]; then have || $STORE put $t w5/$name > $O/put.log 2>&1 || { echo "not kept: w5/$name"; exit 1; }; have; rm $t; fi
echo JOBDONE
