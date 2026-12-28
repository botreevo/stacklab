#!/bin/bash
# Does self-play whose moves are searched make a better perfect-ten network? (PLAN.md, "Perfect tens: training games that search"). Four runs side by side, one core each, HOURS each, from one finished network:   tools/tenseek.sh OUT START.bin HOURS
# plain-SEED: the ordinary recipe. seek-SEED: the same, but TENSEARCH picks the games' moves. lesson-SEED (KINDS=lesson): and the lessons have what the search found (PLAN.md, "learning from what the search has worked out"). SEEDS="901 902" are the deals. START has its well on the right (tools/tenturn.py IN OUT same). In legs of LEG (1,000) updates, the state kept after each: run it again to go on.
# BELIEVE (10) is the limit on wild values in the training search, as in src/tentime.c. With 1.5, as in the first pair, it threw away good boards (PLAN.md).
# SHAPE="-DWIDTH=20 -DROWF=30 -DCOLF=20 -DHID=80" is a larger network, as in tools/tenscratch.sh; START has to be one. The program is built once in OUT and kept, so give each shape its own OUT.
# SHAPE="-DSIDE=1 -DCLUMSY=50 -DLATEEACH=10" trains it with careless games in it, as tools/tencareless.sh does (PLAN.md, "The search's lessons for the careless network"); START then has its well on the left.
# OUT/KIND-SEED/last names the last network saved within HOURS of training.
set -e; mkdir -p $1; O=$(realpath $1) S=$(realpath $2); export T=$(python3 -c "print(int(3600*$3))") LEG=${LEG:-1000} O S; cd "$(dirname "$0")/.."; export TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net OMP_NUM_THREADS=1 BELIEVE=${BELIEVE:-10} RAMP=200 TENSEARCH_AS="${AS:-3 1 .5,1,.5,1}"
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DAVERAGE=1000 -DSURVIVAL=0 -DTEN=1 -DTENQUIT=0 -DRESTART=2 -DTRACE=.5f -DRATE=.001f -DFAST=1 -DSWIFT=1 $SHAPE"
[ -x $O/seek ] || { gcc $F src/pool.c -lm -o $O/plain; gcc $F -DTENSEARCH=1 src/pool.c -lm -o $O/seek; gcc $F -DTENSEARCH=1 -DTENLESSON=1 src/pool.c -lm -o $O/lesson; }
one(){ d=$O/$1-$2; mkdir -p $d/last-state; cd $d
 while :; do at=0; [ ! -s last-state/at ] || { at=$(cat last-state/at); cp last-state/state.bin last-state/training.csv .; awk -F, -v t=$T 'END{exit $2<t}' training.csv && break; }
  if [ $at = 0 ]; then FROM=$S $O/$1 $2 $LEG >> out 2>&1 || exit 1; else $O/$1 --resume state.bin $((at+LEG)) >> out 2>&1 || exit 1; fi
  cp state.bin last-state/state.new; cp training.csv last-state/training.new; mv last-state/state.new last-state/state.bin; mv last-state/training.new last-state/training.csv; echo $((at+LEG)) > last-state/at.new; mv last-state/at.new last-state/at; done
 awk -F, -v t=$T 'NR>1&&$1%1000==0&&$2<t{u=$1;s=$2}END{printf "model-%d.bin %.2f\n",u,s/3600}' training.csv > last; echo "$1-$2 $(cat last) $(date -u +%H:%M)"; }; export -f one
for s in ${SEEDS:-901 902}; do for k in ${KINDS:-plain seek}; do echo $k $s; done; done | xargs -P4 -L1 bash -c 'one $0 $1'
