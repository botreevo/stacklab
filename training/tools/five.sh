#!/bin/bash
# Self-play from random weights for the network with 5 times today's arithmetic, on four cores. From training/:
#   tools/five.sh SEED OUTDIR [CORES]
# Constant rate, saved every 200 updates. At 3,000, 7,000 and 15,000 a copy is finished with 1,000 updates of falling
# rate, giving OUTDIR/decay-{4000,8000,16000}/model-*.bin. Run the same command again after an interruption.
set -e
seed=$1; mkdir -p "$2"; out=$(realpath "$2"); export OMP_NUM_THREADS=${3:-4}; b=$PWD/build-five
F="ARCH=native SPATIAL=1 WIDTH=40 CAP=340 DELTA=2"
X="-DEXPECT=1 -DFAST=1 -DRATE=.0005f -DROWF=56 -DCOLF=32 -DHID=160 -mprefer-vector-width=512"
make -s $F CFLAGS="$X -DTHREADS=4 -fopenmp" BUILD=$b $b/train
make -s $F DECAY=1000 CFLAGS="$X -DTHREADS=4 -fopenmp" BUILD=$b-decay $b-decay/train
make -s $F CFLAGS="$X" BUILD=$b $b/race
cd "$out"; if [ -f ok/state.bin ]; then cp ok/state.bin ok/training.csv .; at=$(tail -n1 training.csv | cut -d, -f1); else at=0; fi
finish(){ # a decayed copy from the state just saved, unless it exists
 case $at in 3000|7000|15000) end=$((at+1000)); [ -f decay-$end/model-$end.bin ] && return; mkdir -p decay-$end; cp ok/state.bin ok/training.csv decay-$end/; (cd decay-$end; $b-decay/train --resume state.bin $end >> log.txt);; esac
}
finish
while [ $at -lt 15000 ]; do
 at=$((at+200))
 if [ $at = 200 ]; then TRAIN_STOP=$at $b/train $seed 16000 >> log.txt; else TRAIN_STOP=$at $b/train --resume state.bin 16000 >> log.txt; fi
 mkdir -p ok next; cp state.bin training.csv next/; mv next/training.csv next/state.bin ok/; finish
done
