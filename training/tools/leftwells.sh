#!/bin/bash
# The app's small endless network trained on with a share of its games by a player that keeps its well on the left (PLAN.md, "An endless network that knows left wells").
#   tools/leftwells.sh train OUT SEED [UPDATES] [LEFT]     80,000 updates, a quarter left. Rerun to resume. Four cores, about 2.3 hours
#   tools/leftwells.sh judge OUT NAME MODEL PRICE          the price for the app's search at 40.4% (PRICE is where to start from), lives, forecasts by height on both sides, and what moves are charged
#   tools/leftwells.sh sides OUT NAME MODEL PRICE HEAD     forecasts and charges alone, at a price already known, with a third output already fitted (or none: it's fitted)
# Finished parts are kept.
set -e; cd "$(dirname "$0")/.."; what=$1; mkdir -p "$2"; O=$(cd "$2" && pwd); shift 2; OLD=$PWD/models/tetris-s16-24-16-64-steady40-61-further.bin OLDPRICE=1907694129.84
shape="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
[ -x $O/app ] || tools/endlessapp.sh $O/app
each(){ xargs -P4 -I{} bash -c "$1"; }
sides(){ # NAME MODEL PRICE [HEAD]
 export n=$1 m=$2 PRICE=$3 O; mkdir -p $O/$n
 for s in 1 2 3 4; do for l in 0 1; do echo $s $l; done; done | each 'set -- {}; [ -e $O/$n/fit-$2-$1.bin ] || { LEFT=$2 PLAYS=1 $O/app sides $m $((7100+$1)) ${FIT:-2500} $O/$n/fit-$2-$1.part > /dev/null && mv $O/$n/fit-$2-$1.part $O/$n/fit-$2-$1.bin; }'
 HEAD=${4:-$O/$n/head.bin}; f=$(ls $O/$n/fit-?-?.bin | grep -v -- '-4.bin' | paste -sd,); t=$(ls $O/$n/fit-?-4.bin | paste -sd,); [ -e $HEAD ] || python3 tools/appforecast.py $HEAD $f $t $O/$n/fit.csv; export HEAD
 for s in 1 2 3 4; do for l in 0 1; do echo $s $l; done; done | each 'set -- {}; [ -e $O/$n/test-$2-$1.csv ] || { LEFT=$2 PLAYS=4 $O/app sides $m $((7200+$1)) ${TEST:-700} /dev/null > $O/$n/test-$2-$1.part && mv $O/$n/test-$2-$1.part $O/$n/test-$2-$1.csv; }'
 for s in 1 2 3 4; do for l in 0 1; do [ -e $O/led-$l-$s.txt ] || env -u HEAD PRICE=$OLDPRICE LEFT=$l $O/app led $OLD $((7300+s)) ${MOVES:-3000} > $O/led-$l-$s.txt; echo $s $l; done; done | each 'set -- {}; [ -e $O/$n/dear-$2-$1.csv ] || { PLAYS=4 $O/app dear $m $((7300+$1)) < $O/led-$2-$1.txt > $O/$n/dear-$2-$1.part && mv $O/$n/dear-$2-$1.part $O/$n/dear-$2-$1.csv; }'; }
case $what in
train) s=$1 to=${2:-80000} left=${3:-.25} B=$O/four; [ -x $B/selfprice ] || make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2 CFLAGS="$shape -DLONG_CYCLE=1 -DSWIFT=0 -DTHREADS=4 -DEXPECT=1 -fopenmp" BUILD=$B $B/selfprice
 mkdir -p $O/$s; cd $O/$s; LEFT=$left RAMP=200 LOSS=mean ADAPT=1 AIM=.4 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none $B/selfprice run $s $to $((to/4)) 10000 1207401600 both:$OLD >> out 2>&1;;
judge) n=$1 m=$2 p=$3; mkdir -p $O/$n; export WIDTH=16 SPATIAL=1 DELTA=2 FLAGS="$shape -DSWIFT=2"
 [ -s $O/$n/price ] || { SEEDS=170 NEAR=.3 WORK=$O/work python3 tools/endless_price.py $O/$n/rates.csv $m $p 3@-99 40.4 ${START:-1.58} | tail -1 > $O/$n/price.part; mv $O/$n/price.part $O/$n/price; }
 echo "$n: $(cat $O/$n/price)"; full=$(cat $O/$n/price)
 sides $n $m $full
 SEEDS=171,172,173,174,175,176,177,178 WORK=$O/work python3 tools/searchlives.py $O/$n/lives.csv $m $full 3@-99;;
sides) sides $1 $2 $3 $4;;
esac
