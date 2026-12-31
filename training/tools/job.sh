#!/bin/bash
# One network's training and its readings in one go, for a machine of 4 cores that takes jobs from a list (PLAN.md, "One list for many machines"). Rerun to resume. What others need is left in OUT/share.
#   job.sh ordinary OUT SEED          ordinary Endless training from random weights: 100,000 updates, read at a quarter, half and all of them
#   job.sh steering OUT SEED          13,000 updates of steering, then 80,000 of play, which cost the same together. Read after 30,000 and 80,000
#   job.sh further OUT SEED FROM TO   goes on from FROM, a folder with resume-SEED.bin and log-SEED.csv, to TO updates, and reads there
#   job.sh control OUT SEED           from the left-well network, no close pairs, 100,000 updates, then read
#   job.sh taught OUT SEED LESSONS WEIGHT [UPDATES]   the same with close pairs, 93,000 updates, which cost the same. Fewer than that: not read
#   job.sh together OUT SEED PAIRS    reads one network that learned in pairs
# The end is always a number of updates, never of hours, so that machines of different speed train the same network.
set -e; cd "$(dirname "$0")/.."; what=$1; mkdir -p $2; O=$(cd $2 && pwd) s=$3; shift 3; mkdir -p $O/share
export H=16 R=24 C=16 D=64 SWIFT=1 AVERAGES=1000,3000 ALL=1000000
read_(){ m=$(ls $1/avg-$s-$2-1000-*.bin); tools/roundone.sh $O/read $what-$s-$2 $m $3; cp $m $O/share/; mkdir -p $O/share/$s-$2; cp $O/read/$what-$s-$2/{price,rates.csv,lives.csv} $O/share/$s-$2/; echo "read $s at $2 $(date -u +%T)"; }
state(){ cp $1/resume-$s.bin $1/log-$s.csv $O/share/; }
case $what in
ordinary) [ -e $O/$s/ended ] || tools/endless40.sh starts $O $s
 for x in 25000:4 50000:4 100000:8; do n=${x%:*}; ls $O/$s/avg-$s-$n-1000-*.bin 2> /dev/null || tools/endless40.sh on $O $s $n; done; state $O/$s
 for x in 25000:4 50000:4 100000:8; do read_ $O/$s ${x%:*} ${x#*:}; done;;
steering) ls $O/$s/avg-$s-80000-1000-*.bin 2> /dev/null || tools/steerfirst.sh $O $s; state $O/$s; read_ $O/$s 30000 4; read_ $O/$s 80000 8;;
further) f=$(cd $1 && pwd) to=$2; mkdir -p $O/$s; [ -e $O/$s/resume-$s.bin ] || { cp $f/log-$s.csv $O/$s/; cp $f/resume-$s.bin $O/$s/r.part; mv $O/$s/r.part $O/$s/resume-$s.bin; }
 ls $O/$s/avg-$s-$to-1000-*.bin 2> /dev/null || tools/endless40.sh on $O $s $to; state $O/$s; read_ $O/$s $to 8;;
control) tools/closetrain.sh train $O control-$s $s 100000; state $O/control-$s; read_ $O/control-$s 100000 8;;
taught) n=${3:-93000}; tools/closetrain.sh train $O taught-$s $s $n $1 $2; state $O/taught-$s; for m in $O/taught-$s/avg-$s-{10000,20000,30000}-1000-*.bin; do [ ! -e $m ] || cp $m $O/share/; done; [ $n -lt 93000 ] || read_ $O/taught-$s $n 8;;
together) read_ $1 25000 4; read_ $1 50000 4; read_ $1 100000 8;;
esac
echo "JOB ENDED $what $s"
