#!/bin/bash
# Teaches the left-well Endless network close calls that were played out for real, and its controls (PLAN.md, "How the close pairs are taught").
#   tools/closetrain.sh lessons OUT PAIRS                 PAIRS is tools/makepairs.sh's folder. Lessons to teach (all, a half, a quarter), and the tuning pairs'. The test pairs aren't touched
#   tools/closetrain.sh train OUT NAME SEED UPDATES [LESSONS.csv WEIGHT [EACH]]     without LESSONS it's a control. Four threads, so EACH (4) pairs beside every 100 boards should be a multiple of four. RISK_WEIGHT as in src/pairlesson.h. Rerun to resume
#   tools/closetrain.sh calls OUT PAIRS tune|test NAME=MODEL...    how well each calls them (tools/closecalls.py). The first is what the others are less
# Everything but the pairs is as left-wells-71 was trained (tools/leftwells.sh), with a constant learning rate and an average over 1,000 updates, as in round one.
set -e; cd "$(dirname "$0")/.."; what=$1; mkdir -p "$2"; O=$(cd "$2" && pwd); shift 2; M=$PWD/models/tetris-s16-24-16-64-left-wells-71.bin
case $what in
lessons) p=$(cd "$1" && pwd); [ $(ls -d $p/train-*/done | wc -l) = 10 ]; [ -e $p/tune/done ]
 python3 tools/closelessons.py $O/all.csv $p/train-?; PART=.5 python3 tools/closelessons.py $O/half.csv $p/train-?; PART=.25 python3 tools/closelessons.py $O/quarter.csv $p/train-?; python3 tools/closelessons.py $O/tune.csv $p/tune;;
train) n=$1 s=$2 to=$3 B=$O/four; [ -x $B/selfprice ] || make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2 CFLAGS="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1 -DSWIFT=0 -DTHREADS=4 -DEXPECT=1 -fopenmp" BUILD=$B $B/selfprice
 [ "$4" ] && export PAIRS=$(realpath $4) PAIR_WEIGHT=$5 PAIR_EACH=${6:-4}
 mkdir -p $O/$n; cd $O/$n; AVERAGES=1000,3000 LEFT=.25 RAMP=200 LOSS=mean ADAPT=1 AIM=.4 BANK=16 BANK_FROM=own BANK_SAFE=-9 BANK_BOARDS=none $B/selfprice run $s $to 0 ${KEEP:-5000} 1752000000 both:$M >> out 2>&1;;
calls) p=$(cd "$1" && pwd) k=$2; shift 2; [ -x $O/closesay ] || tools/endlessapp.sh $O/closesay src/closesay.c
 if [ $k = tune ]; then d=$p/tune; else d="$p/test-a $p/test-b"; fi; for x in $d; do [ -e $x/done ]; cat $x/pairs.txt; done > $O/$k-pairs.txt; [ -e $O/$k.csv ] || python3 tools/closelessons.py $O/$k.csv $d
 a=(); for x; do m=${x#*=} v=${x##*-}; v=${v%.bin}; [[ $x = *@* ]] && a+=("$x") || a+=("$x@$(python3 -c "print($v*1.58)")"); done; OUT=$O/$k-said.csv python3 tools/closecalls.py $O/closesay $O/$k.csv $O/$k-pairs.txt "${a[@]}";;
esac
