#!/bin/bash
# The search's lessons almost from the start (PLAN.md, "The search's lessons from 12,000 updates on"): one core a run, as tools/tenseek.sh with KINDS=lesson, but each from its own network and to a number of updates.
#   tools/tenearly.sh OUT UPDATES SEED:START.bin...     START has its well on the right (tools/tenturn.py IN OUT same). In legs of 1,000 updates with the state kept: run it again to go on. A file OUT/stop-SEED or OUT/stop ends runs after their leg
set -e; mkdir -p $1; export O=$(realpath $1) U=$2 LEG=${LEG:-1000}; shift 2; T="$*"; for t in $T; do [ -s ${t#*:} ] || { echo no ${t#*:}; exit 1; }; done; A=$(for t in $T; do echo ${t%%:*} $(realpath ${t#*:}); done)
cd "$(dirname "$0")/.."; export TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net OMP_NUM_THREADS=1 BELIEVE=10 RAMP=200 TENSEARCH_AS="3 1 .5,1,.5,1"
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DAVERAGE=1000 -DSURVIVAL=0 -DTEN=1 -DTENQUIT=0 -DRESTART=2 -DTRACE=.5f -DRATE=.001f -DFAST=1 -DSWIFT=1"
[ -x $O/lesson ] || gcc $F -DTENSEARCH=1 -DTENLESSON=1 src/pool.c -lm -o $O/lesson
one(){ d=$O/$1; mkdir -p $d/last-state; cd $d; exec 9>lock; flock -n 9 || { echo $1 is running already; exit 1; }
 while :; do at=0; [ ! -s last-state/at ] || { at=$(cat last-state/at); cp last-state/state.bin last-state/training.csv .; }
  [ $at -lt $U ] && [ ! -e $O/stop ] && [ ! -e $O/stop-$1 ] || break
  if [ $at = 0 ]; then FROM=$2 $O/lesson $1 $LEG >> out 2>&1 || exit 1; else $O/lesson --resume state.bin $((at+LEG)) >> out 2>&1 || exit 1; fi
  cp state.bin last-state/state.new; cp training.csv last-state/training.new; mv last-state/state.new last-state/state.bin; mv last-state/training.new last-state/training.csv; echo $((at+LEG)) > last-state/at.new; mv last-state/at.new last-state/at; done
 echo "$1 at $at, $(tail -1 training.csv | cut -d, -f2) s, $(date -u +%H:%M)"; }; export -f one
echo "$A" | xargs -P4 -L1 bash -c 'one $0 $1'
