#!/bin/bash
# Why is the one network for every rate short at 40%: too few low-rate games, or room? The runs and marks are in PLAN.md, "If 40% misses: which of two causes?"
#   tools/lowratecause.sh WORK      four cores, about 40 minutes to train and 30 to measure. Rerun to carry on; measuring starts over
# WORK/lives.txt gets every life. Jobs over two hours are stopped here, so start it detached. CORES=2 trains the same networks on two: setsid nohup tools/lowratecause.sh WORK > LOG 2>&1 &
set -e; mkdir -p "$1"; W=$(cd "$1" && pwd); cd "$(dirname "$0")/.."; T=$PWD; NET=$T/models/tetris-s24-36-24-96-every-rate-long.bin
UPDATES=${UPDATES:-5000} FALL=${FALL:-1250}
[ -x $W/build/selfprice ] || make -s ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2 BUILD=$W/build CFLAGS="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DSWIFT=1 -DREBORN=1 -DDIAL=64 -DDIAL_LOW=1200*30. -DDIAL_HIGH=1200*1e8 -DDISCOUNT=.99 -DTHREADS=4 -DEXPECT=1 -fopenmp" $W/build/selfprice
one(){ mkdir -p $W/$1; cd $W/$1; ls final-* >/dev/null 2>&1 && return; echo "$1 began $(date -u +%H:%M)"
 LOSS=mean ADAPT=0 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none BANK_TURNS=1 RAMP=200 OMP_NUM_THREADS=${CORES:-4} OMP_WAIT_POLICY=passive $W/build/selfprice run 3 $UPDATES $FALL 1000 3600000000 both:$NET > out 2>&1; }
(one now); (export NEAR=.5,1e6,1e7; one half); (export NEAR=1,1e6,1e7; one only)
[ "$TRAIN_ONLY" ] && exit
export SEEDS=${SEEDS:-175,176,177,178}; rm -f $W/measured/*.csv
for k in now half only; do python3 tools/nosearchlives.py $W/measured $k $W/$k/final-*.bin; done | tee $W/lives.txt
{ python3 tools/nosearchlives.py $W/measured start $NET; python3 tools/nosearchlives.py $W/measured parent $T/models/tetris-s24-36-24-96-steady40-61-long.bin parent; } | tee -a $W/lives.txt
echo ended
