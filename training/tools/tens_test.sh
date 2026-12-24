#!/bin/bash
# tens_test.sh DIR FIRST GAMES SETTING NAME=MODEL... : ten players with search on the same deals, 1,000 games a file; resumes
# SETTING: fast (.1 ms a move) or slow (.5 ms), as in PLAN.md. TENPLAY, TEN_TABLE and PRUNER_NET in the environment
D=$1 A=$2 N=$3 S=$4;shift 4; mkdir -p $D
case $S in fast) export MARGIN=.5 PRUNE=4,.8 REPLIES=0 LOOK=3;; slow) export MARGIN=.2 PRUNE=4,.8 REPLIES=2 LOOK=3;; *) exit 1;; esac
for i in $(seq 0 $((N/1000-1))); do for m in "$@"; do echo ${m%%=*} ${m#*=} $i; done; done | D=$D A=$A S=$S xargs -P${P:-4} -L1 bash -c 'o=$D/$S-$0-$2; [ -f $o.csv ] || { $TENPLAY $((A+1000*$2)) 1000 $LOOK $1 > $o.tmp 2> $o.txt && mv $o.tmp $o.csv; }'
