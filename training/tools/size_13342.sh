#!/bin/bash
# more-2 and its start, 13,342 weights, at about 1 ms, blocks 0-15 (PLAN.md, "What teaching adds at each size"):   tools/size_13342.sh WORK LUCK     Finished files are kept.
cd "$(dirname "$0")/.."; mkdir -p $1/race; export W=$(cd $1 && pwd) LUCK=$2 M=$PWD/models P=$PWD/results PRUNE=99,.8; export PRUNER_NET=$M/pruner/xs-copy1-0001-20000-medium.net ADAPT=$M/adaptive/xs2-tetris-4-20000-two-ahead.txt
B="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32"
[ -x $W/clock ] || { gcc $B -DSWIFT=1 src/race.c -lm -o $W/race-net; gcc $B src/race.c -lm -o $W/clock; } 2>/dev/null
net(){ [ $1 = more-2 ] && echo $P/small-step/more-2.bin || echo $P/size/xs2-tetris-4-20000.bin; }; export -f net
count(){ echo $1 $2 $(RACES=0-63 PRICE=$2 $W/race-net 60 60 $(net $1) 2>&1 >/dev/null | grep -oE '[0-9.]+ networks' | cut -d' ' -f1); }; export -f count
# the taught network plays at .00015, its start where its evaluations a move on races 0-63 of block 60 are the same
[ -f $W/prices ] || { printf '%s\n' "more-2 .00015" "start .0001" "start .00015" "start .0002" | xargs -P4 -L1 bash -c 'count $0 $1' > $W/counts; python3 - $W/counts > $W/prices.tmp <<'P' && mv $W/prices.tmp $W/prices || exit 1
import math, sys
r = [l.split() for l in open(sys.argv[1])]; y = next(math.log(float(e)) for n, p, e in r if n == 'more-2'); v = sorted((math.log(float(p)), math.log(float(e))) for n, p, e in r if n == 'start')
(p, e), (q, f) = v[:2] if y >= v[1][1] else v[1:]; print('more-2 .00015'); print(f'start {math.exp(p + (y - e) * (q - p) / (f - e)):.4g}')
P
}
race(){ o=$W/race/$1-$2; [ -f $o.luck.csv ] && return; p=$(awk -v n=$1 '$1==n{print $2}' $W/prices)
 PRICE=$p TIMES=$o.times $W/race-net $2 $2 $(net $1) > $o.tmp 2> $o.err && $LUCK $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.ltmp 2>/dev/null && mv $o.tmp $o.csv && mv $o.ltmp $o.luck.csv && rm $o.times || echo "FAILED $o"; }; export -f race
for b in $(seq 0 15); do echo more-2 $b; echo start $b; done | xargs -P4 -L1 bash -c 'race $0 $1'; [ $(ls $W/race/*.luck.csv | wc -l) = 32 ] || exit 1
[ -f $W/times ] || { for r in 1 2 3 4; do while read n p; do echo $n $(RACES=0-47 PRICE=$p $W/clock 60 60 $(net $n) 2>&1 >/dev/null | grep -oE '[0-9.]+ us' | cut -d' ' -f1); done < $W/prices; done > $W/times.tmp; mv $W/times.tmp $W/times; }; touch $W/alldone
