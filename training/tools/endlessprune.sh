#!/bin/bash
# The endless player's search with a pruner (PLAN.md, "Can a pruner make the endless player's search cheap?").  tools/endlessprune.sh WORK STEP
#   starts   boards on the way to danger: replay seed 60 to teach on, 61 to judge on (4 cores, 10 minutes)
#   teach    10 minutes of labels, 10 of training: WORK/new.net. The one made is models/pruner/endless-steady40-54-by-losses-1.net
#   judge    what the search's choices lose by it, offline (5 minutes)
#   times    time a move and Tetris rate, 2 million pieces a setting
#   lives [SETTING ...]    lives by replay into WORK/lives.csv. SEEDS (51,52). Finished parts are kept
# Share kept: PRUNE_MASS (.9). PRUNE_BELOW=-10 values every reply where the log risk is above -10. Finished work is kept by program, network, setting, share and PRUNE_BELOW, so another PRUNER_NET needs another WORK.
# LEVELS: tools/searchlives.py. SEEDS=61 makes only the boards to judge on.
# NETWORK (a full path) and PRICE_ON_DYING: another player of the same shape, in a WORK of its own.
set -e; mkdir -p $1; export W=$(cd $1 && pwd); step=$2; shift 2; cd "$(dirname "$0")/.."; export WIDTH=24 SPATIAL=1 DELTA=2 N=${NETWORK:-$PWD/models/tetris-s24-36-24-96-steady40-54.bin} V=${PRICE_ON_DYING:-2855364593.917567}
B="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2"; share=${PRUNE_MASS:-.9}; NET=${PRUNER_NET:-$PWD/models/pruner/endless-steady40-54-by-losses-1.net}; FROM=$PWD/models/pruner/larger-high-dial-3-by-losses-1.net
[ -x $W/ep ] || { gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DWIDTH=24 $B -DLONG_CYCLE=1 -DPRUNED=1 src/endlessprune.c -o $W/ep -lm -ldl
 gcc -O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp -DBANDROWS=5 -DCAP=340 -DDECAY=0 -DDELTA=2 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DWIDTH=16 -Isrc -DSEARCH=0 src/prunetrain.c -lm -o $W/prunetrain; }
offline="env PRICE=$V SEARCH=3 SEARCH_ABOVE=-14.6 SEARCHED=1"
case $step in
starts) export SEEDS=${SEEDS:-60,61}; FLAGS="$B" WORK=$W/sl python3 tools/searchlives.py $W/spells.csv $N $V 3@-14.6
 for s in ${SEEDS//,/ }; do python3 -c "
import glob,random
random.seed(1);o=[]
for k in range(4):o+=[','.join(x.split(',')[:2]+['0']) for x in random.choices(open(glob.glob('$W/sl/*/3@-14.6-*-$s$LEVELS/level%d'%k)[0]).read().splitlines(),k=2000)]
open('$W/starts$s','w').write('\n'.join(o)+'\n')"; done;;
teach) for i in 1 2 3 4; do $offline $W/ep labels $N $W/starts60 7793000$i 600 > $W/learn$i.bin & done; wait; UNIT=100 T=10 $W/prunetrain $FROM $W/new.net 1 20000 .001 0 3 $W/learn?.bin;;
judge) export PRUNER_NET=$NET; one(){ $offline $W/ep compare $N $W/starts61 $2 $3 $1 .8 .9 .95 .98 .99 .995 .999 > $W/cmp-$1-$2.csv; }; export -f one; export offline
 for s in 1 2 3 4 5 6 7 8; do echo 1 77940$s 20000; echo 2 77950$s 700; done | xargs -P4 -L1 bash -c 'one $0 $1 $2'; for d in 1 2; do echo "$d ahead"; python3 tools/endlessprune.py $W/cmp-$d-*.csv; done;;
times|lives) [ $step = lives ] || { export ONLY=play SEEDS=${SEEDS:-61}; }; [ $# -gt 0 ] || set -- 3@-14.6+2x3@-12 3@-14.6+2x3@-14 3@-15+2x3@-14 3@-16+2x3@-12*1.85 3@-16+2x3@-14*1.85
 TIMES=${TIMES:-10,20,20,20} PRUNER_NET=$NET PRUNE_MASS=$share FLAGS="$B -DPRUNED=1" WORK=$W/w$share$PRUNE_BELOW python3 tools/searchlives.py $W/$step.csv $N $V "$@";;
esac
