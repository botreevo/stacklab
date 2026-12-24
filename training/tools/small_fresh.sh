#!/bin/bash
# The best small network on fresh races: PLAN.md.   tools/small_fresh.sh WORK     WORK holds race-sm and luck, as for tools/small_step.sh. Finished files are kept.
cd "$(dirname "$0")/.."; export W=$(cd $1 && pwd) M=$PWD/models R=$PWD/results; mkdir -p $W/fresh
export PRUNE=99,.8 PRUNER_NET=$M/pruner/xs-copy1-0001-20000-medium.net ADAPT=$M/adaptive/xs2-tetris-4-20000-two-ahead.txt
one(){ o=$W/fresh/$1-$2; [ -f $o.luck.csv ] && return; case $1 in more-2) m=$R/small-step/more-2.bin p=.27;; said-2) m=$R/small-step/said-2.bin p=.30;; start) m=$R/size/xs2-tetris-4-20000.bin p=.25;; esac
 PRICE=$p TIMES=$o.times $W/race-sm $2 $2 $m > $o.tmp 2> $o.err && $W/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.ltmp 2>/dev/null && mv $o.tmp $o.csv && mv $o.ltmp $o.luck.csv && rm $o.times || echo "FAILED $o"; }; export -f one
for b in $(seq 32 59); do for p in more-2 start said-2; do echo $p $b; done; done | xargs -P4 -L1 bash -c 'one $0 $1'
[ $(ls $W/fresh/*.luck.csv | wc -l) = 84 ] && touch $W/freshdone
