#!/bin/bash
# Does the playout step help a small network? PLAN.md. The final fits and their race.
#   tools/small_step.sh WORK DEPTH RATE STEPS     DEPTH 0: taught through one piece of search, 1: through two
# WORK holds fitDEPTH (fitted/searchfit.c in the small shape), playDEPTH.txt and .leaves (the labels valued by the small network), saidDEPTH.txt (the same, the
# large network's search value in place of the playouts), fewDEPTH and its leaves, race-sm and race-lm (src/race.c in both shapes) and luck. Finished files are kept.
cd "$(dirname "$0")/.."; export W=$(cd $1 && pwd) d=$2 r=$3 n=$4 M=$PWD/models XS=$PWD/results/size/xs2-tetris-4-20000.bin; mkdir -p $W/end $W/race
fit(){ o=$W/end/$1-$2; [ -f $o.bin ] && return; SQUARES=1 CHOICE=0 RATE=$r HOLD=.01 LEVEL=.1 FREE=0 MARK=10 EVERY=$((n/4)) $W/fit$d $2 $n $XS $o.tmp $W/$1$d.txt $W/few$d $W/play$d.leaves $W/few$d.leaves > $o.log && mv $o.tmp $o.bin || echo "FAILED $o"; }; export -f fit
printf '%s\n' "play 2" "said 2" "play 3" "said 3" | xargs -P4 -L1 bash -c 'fit $0 $1'; [ $(ls $W/end/*[23].bin | wc -l) = 4 ] || exit 1
[ "$NORACE" ] && exit
export PRUNE=99,.8 J=$M/taught/five-pair-1-24000-avg3000.bin
race(){ o=$W/race/$1-$2; [ -f $o.luck.csv ] && return; case $1 in
 large) b=race-lm m=$M/playouts/tetris-only-1-leaffit-then-playouts-1.bin; export PRICE=1 PRUNER_NET=$M/pruner/tetris-only-1-24000-avg3000-medium.net ADAPT=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt;;
 *) b=race-sm m=$W/end/$1.bin; q=.25; case $1 in start) m=$XS;; play*) q=.31;; said*) q=.30;; esac; export PRICE=$q PRUNER_NET=$M/pruner/xs-copy1-0001-20000-medium.net ADAPT=$M/adaptive/xs2-tetris-4-20000-two-ahead.txt;; esac
 TIMES=$o.times $W/$b $2 $2 $m > $o.tmp 2> $o.err && $W/luck $o.times $J > $o.ltmp 2>/dev/null && mv $o.tmp $o.csv && mv $o.ltmp $o.luck.csv && rm $o.times || echo "FAILED $o"; }; export -f race
for b in $(seq 0 31); do for p in start large play-2 play-3 said-2 said-3; do echo $p $b; done; done | xargs -P4 -L1 bash -c 'race $0 $1'
[ $(ls $W/race/*.luck.csv | wc -l) = 192 ] && touch $W/racedone
