#!/bin/bash
# Can a network learn to open a hole? (PLAN.md, "Can a network learn to open a hole?") Self-play by the careless recipe (tools/tencareless.sh), half of the games from boards with a hole:   STARTS=file tools/tenopening.sh OUT START.bin HOURS SEED...     one core each
# STARTS: tools/tenopenstarts.py join's. START has its well on the left (models/hundred/ten-careless-1.bin). No board is given up, or these would be the first to go. In legs of 1,000 updates, the state kept after each: run it again to go on. OUT/SEED/last names the last network saved within HOURS.
set -e; mkdir -p $1; O=$(realpath $1) S=$(realpath $2); export T=$(python3 -c "print(int(3600*$3))") LEG=${LEG:-1000} O S TEN_FROM=$(realpath $STARTS); shift 3; cd "$(dirname "$0")/.."; export TEN_TABLE=${TEN_TABLE:-$PWD/build/table10.bin} OMP_NUM_THREADS=1 RAMP=200
[ -x $O/open ] || gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DAVERAGE=1000 -DSURVIVAL=0 -DTEN=1 -DTENQUIT=0 -DRESTART=2 -DTRACE=.5f -DRATE=.001f -DFAST=1 -DSWIFT=1 -DSIDE=1 -DCLUMSY=50 -DCLUMSYQUIT=0 -DLATEEACH=10 -DTENFROM=1 $SHAPE src/pool.c -lm -o $O/open
one(){ d=$O/$1; mkdir -p $d/last-state; cd $d
 while :; do at=0; [ ! -s last-state/at ] || { at=$(cat last-state/at); cp last-state/state.bin last-state/training.csv .; awk -F, -v t=$T 'END{exit $2<t}' training.csv && break; }
  if [ $at = 0 ]; then FROM=$S $O/open $1 $LEG >> out 2>&1 || exit 1; else $O/open --resume state.bin $((at+LEG)) >> out 2>&1 || exit 1; fi
  cp state.bin last-state/state.new; cp training.csv last-state/training.new; mv last-state/state.new last-state/state.bin; mv last-state/training.new last-state/training.csv; echo $((at+LEG)) > last-state/at.new; mv last-state/at.new last-state/at; done
 awk -F, -v t=$T 'NR>1&&$1%1000==0&&$2<t{u=$1;s=$2}END{printf "model-%d.bin %.2f\n",u,s/3600}' training.csv > last; echo "$1 $(cat last) $(date -u +%H:%M)"; }; export -f one
for s in "$@"; do echo $s; done | xargs -P4 -L1 bash -c 'one $0'
