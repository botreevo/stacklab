#!/bin/bash
# Trains a perfect-ten network on, one core (PLAN.md, "A stronger perfect-ten network"):   tools/tentrain.sh OUT NET SEED UPDATES [DEFINES...]
# From NET with a fresh optimiser, 200 warm-up updates included in UPDATES. Rate .001 falling to 3% over the last quarter; OUT/model-UPDATES.bin is the 1,000-update average. Saves every 400 updates: run it again to go on.
# DEFINES: -DKINDDEALS=1 for kind deals; with it -DTENAHEAD=1 for targets from looking ahead (src/zen.c). For another shape set FLAGS too, e.g. FLAGS="-DWIDTH=24". Needs build/table10.bin.
set -e; mkdir -p $1; O=$(cd $1 && pwd); net=$(realpath $2); seed=$3; U=$4; shift 4; cd "$(dirname "$0")/.."; T=$PWD
export TEN_TABLE=$T/build/table10.bin PRUNER_NET=$T/models/pruner/tetris-only-1-24000-avg3000-medium.net; exec 9>$O/lock; flock -n 9
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DCLOCK=340 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DRESTART=2 -DTEN=1 -DTRACE=.5f $FLAGS"
[ -x $O/train ] || { gcc $F $(printf "%s\n" "$@" | grep KINDDEALS) -DDECAY=0 src/pool.c -lm -o $O/plain; gcc $F "$@" -DDECAY=$((U/4)) -DAVERAGE=1000 src/pool.c -lm -o $O/train; }
[ -e $O/ready ] || { rm -f $O/state.bin $O/training.csv; python3 tools/startfrom.py $O/plain $net $seed $O 200; cat $net >> $O/state.bin; touch $O/ready; }
cd $O; while d=$(($(wc -l < training.csv)-1)); [ $d -lt $U ]; do TRAIN_STOP=$((d/400*400+400)) TRAIN_RATE=.001 ./train --resume state.bin $U; done
