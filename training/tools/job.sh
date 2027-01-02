#!/bin/bash
# One network's training and its readings in one go, for a machine of 4 cores that takes jobs from a list (PLAN.md, "One list for many machines"). Rerun to resume. What others need is left in OUT/share.
#   job.sh ordinary OUT SEED [END]    ordinary Endless training from random weights: 100,000 updates, read at a quarter, half and all of them. END is another number, for an idea that costs more.
#                                     Ideas that only change this training are asked for in the environment: NOISE=x (src/selfprice.c), TRAINMORE=-DOUTCOMES=1 with OUTCOME_WEIGHT (src/outcomes.h), TRAINMORE=-DRARE=1 (src/rare.h)
#   job.sh steering OUT SEED [STEER PLAY]   13,000 updates of steering, then 80,000 of play, which cost the same together. Read after 30,000 and 80,000, or after half and all of PLAY
#   job.sh further OUT SEED FROM TO   goes on from FROM, a folder with resume-SEED.bin and log-SEED.csv, to TO updates, and reads there
#   job.sh control OUT SEED           from the left-well network, no close pairs, 100,000 updates, then read
#   job.sh taught OUT SEED LESSONS WEIGHT [UPDATES]   the same with close pairs, 93,000 updates, which cost the same. Fewer than that: not read
#   job.sh raw OUT SEED SHARE         reads the playing network itself and not its average, from an ordinary job's share
#   job.sh together OUT SEED PAIRS    reads one network that learned in pairs
#   job.sh attention OUT SEED SHAPE   a network with attention (ATTENTION.md), large or small, from random weights to its cutoff, and its three readings
#   job.sh dropout OUT SEED TRY=LOG...  ordinary training with the share of dropout that tools/dropoutpick.py picks from the tries' logs, the first without any
# The end is always a number of updates, never of hours, so that machines of different speed train the same network.
set -e; cd "$(dirname "$0")/.."; what=$1; mkdir -p $2; O=$(cd $2 && pwd) s=$3; shift 3; mkdir -p $O/share
case ${SIZE:-1} in 1) export H=16 R=24 C=16 D=64;; 2) export H=24 R=36 C=24 D=96;; 5) export H=40 R=60 C=40 D=160;; esac; export WIDTH=$H ROWF=$R COLF=$C HID=$D # SIZE=2 or 5 in the environment, for ordinary and further: about so many times the arithmetic
export SWIFT=1 AVERAGES=1000,3000 ALL=1000000
read_(){ m=$(ls $1/avg-$s-$2-1000-*.bin); tools/roundone.sh $O/read $what-$s-$2 $m $3; cp $m $O/share/; mkdir -p $O/share/$s-$2; cp $O/read/$what-$s-$2/{price,rates.csv,lives.csv} $O/share/$s-$2/; cp $O/read/$what-$s-$2/{tries,unreached} $O/share/$s-$2/ 2> /dev/null || true; echo "read $s at $2 $(date -u +%T)"; }
state(){ cp $1/resume-$s.bin $1/log-$s.csv $O/share/; }
case $what in
ordinary) e=${1:-100000} q=$((e/4000*1000)) h=$((e/2000*1000)); [ -e $O/$s/ended ] || tools/endless40.sh starts $O $s
 for n in $q $h $e; do ls $O/$s/avg-$s-$n-1000-*.bin 2> /dev/null || tools/endless40.sh on $O $s $n; done; state $O/$s; cp $O/$s/model-$s-$e-*.bin $O/share/ 2> /dev/null || cp $O/$s/final-$s-*.bin $O/share/ 2> /dev/null || true; read_ $O/$s $q 4; read_ $O/$s $h 4; read_ $O/$s $e 8;;
steering) e=${2:-80000} h=30000; [ $e = 80000 ] || h=$((e/2000*1000)); ls $O/$s/avg-$s-$e-1000-*.bin 2> /dev/null || tools/steerfirst.sh $O $s ${1:-13000} $e; state $O/$s; read_ $O/$s $h 4; read_ $O/$s $e 8;;
further) f=$(cd $1 && pwd) to=$2; mkdir -p $O/$s; [ -e $O/$s/resume-$s.bin ] || { cp $f/log-$s.csv $O/$s/; cp $f/resume-$s.bin $O/$s/r.part; mv $O/$s/r.part $O/$s/resume-$s.bin; }
 ls $O/$s/avg-$s-$to-1000-*.bin 2> /dev/null || tools/endless40.sh on $O $s $to; state $O/$s; read_ $O/$s $to 8;;
control) tools/closetrain.sh train $O control-$s $s 100000; state $O/control-$s; read_ $O/control-$s 100000 8;;
taught) n=${3:-93000}; tools/closetrain.sh train $O taught-$s $s $n $1 $2; state $O/taught-$s; for m in $O/taught-$s/avg-$s-{10000,20000,30000}-1000-*.bin; do [ ! -e $m ] || cp $m $O/share/; done; [ $n -lt 93000 ] || read_ $O/taught-$s $n 8;;
raw) m=$(ls $1/model-$s-100000-*.bin); tools/roundone.sh $O/read raw-$s-100000 $m 8; mkdir -p $O/share/$s-100000; cp $O/read/raw-$s-100000/{price,rates.csv,lives.csv} $O/share/$s-100000/; cp $O/read/raw-$s-100000/{tries,unreached} $O/share/$s-100000/ 2> /dev/null || true;;
attention) k=$1; if [ $k = large ]; then a="-DATTENTION=2" n="4000 9000 17000"; else a="-DATTENTION=2 -DKNOWS=16 -DHEADS=4 -DWORK=32" n="9000 16000 29000"; fi
 [ -e $O/$s/ended ] || TRAINMORE=$a tools/endless40.sh starts $O $s; for x in $n; do ls $O/$s/avg-$s-$x-1000-*.bin 2> /dev/null || TRAINMORE=$a tools/endless40.sh on $O $s $x; done; state $O/$s; e=${n##* }
 for x in $n; do c=4; [ $x != $e ] || c=8; m=$(ls $O/$s/avg-$s-$x-1000-*.bin); tools/attread.sh $O/read $k $s $x $m $c; mkdir -p $O/share/$s-$x; cp $m $O/share/; r=$O/read/$k-$s-$x; cp $r/{price,rates.csv,lives.csv,levels,above} $O/share/$s-$x/; cp $r/{tries,unreached} $O/share/$s-$x/ 2> /dev/null || true; done;;
dropout) x=$(python3 tools/dropoutpick.py "$@"); echo "dropout $x"; echo $x > $O/share/dropout; export TRAINMORE=-DDROPOUT=$x; exec tools/job.sh ordinary $O $s;;
together) read_ $1 25000 4; read_ $1 50000 4; read_ $1 100000 8;;
esac
echo "JOB ENDED $what $s"
