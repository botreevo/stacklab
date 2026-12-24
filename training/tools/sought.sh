#!/bin/bash
# Does learning from its own search make the 40% endless player live longer? PLAN.md.   tools/sought.sh WORK     Rerun to carry on.
# Trains the two arms one after the other on four threads, sets each to 40% and the start's share of moves searched, then estimates lives. Four cores.
cd "$(dirname "$0")/.."; T=$PWD; mkdir -p $1/{sought,plain}; W=$(cd $1 && pwd); N=$T/models/tetris-s24-36-24-96-steady40-54.bin; P=2855364593.917567; exec 9>$W/lock; flock -n 9 || exit 1
f="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"; export WIDTH=24 SPATIAL=1 DELTA=2
[ -x $W/four/selfprice ] || make -s ARCH=native CAP=1 WIDTH=24 SPATIAL=1 DELTA=2 CFLAGS="$f -DLONG_CYCLE=1 -DSWIFT=1 -DTHREADS=4 -DEXPECT=1 -fopenmp" BUILD=$W/four $W/four/selfprice || exit 1
train(){ [ -f $W/$1.bin ] && return; (cd $W/$1; shift; env LOSS=mean ADAPT=1 AIM=.4 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=$T/results/sought/bank.txt "$@" $W/four/selfprice run 101 4000 4000 1000 $P both:$N >> out 2>&1) && cp $W/$1/final-101-*.bin $W/$1.bin || exit 1; }
train sought SOUGHT=3 SOUGHT_ABOVE=-14.6; train plain PLAIN=1
export FLAGS="$f -DSWIFT=2"; cp $N $W/start.bin
python3 tools/sought_settings.py $W || exit 1
while read n price above; do SEEDS=55,56,57,58 WORK=$W/lives python3 tools/searchlives.py $W/$n.csv $W/$n.bin $price 3@$above || exit 1; done < $W/settings
touch $W/alldone
