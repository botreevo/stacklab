#!/bin/bash
# Part B of PLAN.md, "Hunting blind spots for perfect tens": the two networks that began half their games from covered wells go on with ordinary games only, 28,000 updates more, then are read as before.
#   tools/coveredon.sh OUT     Rerun to go on: training keeps its state every 1,000 updates and each game file is kept once whole. Counted in updates, not hours, so a shared machine only makes it slower.
# OUT needs, from the shared store's experiments/covered-wells/: state-912.bin, state-922.bin, training-912.csv, training-922.csv, net-912.bin, net-922.bin. Leaves OUT/net-912on.bin, net-922on.bin, say-*.txt, covered-*.csv and games/
# STOP=30000 ends the training there, for a trial.
set -e; O=$(realpath $1); cd "$(dirname "$0")/.."; T=$PWD; STOP=${STOP:-57000}
[ -s build/table10.bin ] || make build/table10.bin
export TEN_TABLE=$T/build/table10.bin PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net OMP_NUM_THREADS=1 BELIEVE=10 RAMP=200 TENSEARCH_AS="3 1 .5,1,.5,1"
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DTEN=1 -DFAST=1 -DSWIFT=1"
[ -x $O/lesson ] || gcc $F -DAVERAGE=1000 -DTENQUIT=0 -DRESTART=2 -DTRACE=.5f -DRATE=.001f -DTENSEARCH=1 -DTENLESSON=1 src/pool.c -lm -o $O/lesson
train(){ d=$O/on-$1; mkdir -p $d; cd $d; [ -s kept.bin ] || { cp $O/training-$1.csv kept.csv; cp $O/state-$1.bin kept.new; mv kept.new kept.bin; echo 29000 > at; }
 while [ $(cat at) -lt $STOP ]; do n=$(($(cat at)+1000)); cp kept.bin state.bin; cp kept.csv training.csv; $O/lesson --resume state.bin $n >> out 2>&1; cp training.csv kept.csv; cp state.bin kept.new; mv kept.new kept.bin; echo $n > at.new; mv at.new at; done
 cp model-$STOP.bin $O/net-$1on.bin; echo "trained $1 $(date -u +%H:%M)"; }
train 912 & a=$!; train 922 & b=$!; wait $a; wait $b
[ "$STOP" = 57000 ] || exit 0
P="$F -DPRUNER=1 -DCACHES=3"; [ -x $O/say ] || { gcc $P src/tensay.c -lm -o $O/say; gcc $P src/tentime.c -lm -o $O/tentime; }
export FLOOR=1e-6 MARGIN=1 REPLIES=3 PRUNE=8,.85
for s in 912on 922on; do [ -s $O/say-$s.txt ] || { $O/say $O/net-$s.bin /dev/null < results/tens/covered/before.txt > $O/say.t; mv $O/say.t $O/say-$s.txt; }; done
[ -s $O/before.from ] || $O/say $O/net-912.bin $O/before.from < results/tens/covered/before.txt > /dev/null
for s in 912on 922on; do [ -s $O/covered-$s.csv ] || { PRUNE=8,.85 SETTINGS=tools/tentime.txt SPLIT="0:keep95,13:top12-85,26:g9.6-3.2-80" TABLE=10 LASTDEEP=1 SEED=9000000 FROM=$O/before.from EACH=350 $O/tentime 0 11 $O/net-$s.bin > $O/covered-$s.t; mv $O/covered-$s.t $O/covered-$s.csv; } & done; wait
mkdir -p $O/games
for s in 912on 922on; do echo "net-$s 5 1.5 .90,3,.90,1 .025 .90,3,.90,1,3,.90,1" > $O/set-$s.txt; env -u FLOOR SETTINGS=$O/set-$s.txt MODEL=$O/net-$s.bin SCRATCH=columns PRUNE=8,.90 PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net tools/tentime.sh $O/games net-$s 50000000 20000; done
echo "COVEREDON DONE $(date -u +%H:%M)"
