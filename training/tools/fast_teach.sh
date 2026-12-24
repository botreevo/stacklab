#!/bin/bash
# Teaching the record network for fast play: PLAN.md, "Can the record network be taught to play fast?". Finished files are kept, so run a step again to carry on.
#   tools/fast_teach.sh WORK teach      labels and four fits
#   tools/fast_teach.sh WORK pick       all four at four prices on blocks 0-15. Then python3 tools/fast_teach.py WORK pick
#   tools/fast_teach.sh WORK judge KIND blocks 16-31: both seeds of KIND, the record network untaught and more-2 at every price, then times. Then python3 tools/fast_teach.py WORK judge KIND
#   tools/fast_teach.sh WORK retime KIND 20 more rounds of times: other work on the machine slowed some runs 1.65 times, in three of the first five rounds for a few settings
cd "$(dirname "$0")/.."; mkdir -p $1/{gen,end,race}; export W=$(cd $1 && pwd) M=$PWD/models Q=66000 C=$PWD/models/playouts/tetris-only-1-leaffit-then-playouts-1.bin PRUNE=99,.8; X=tetris-only-1-24000-avg3000
export AT="env PRUNER_NET=$M/pruner/$X-medium.net ADAPT=$M/adaptive/$X-three-ahead.txt" SM="env PRUNER_NET=$M/pruner/xs-copy1-0001-20000-medium.net ADAPT=$M/adaptive/xs2-tetris-4-20000-two-ahead.txt" SMALL=$PWD/results/small-step/more-2.bin
B="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1" R="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
[ -x $W/luck ] || { set -e; for p in own:ownmoves two:revalue "leaves:leaves -DDEEPER=0"; do s=${p#*:}; gcc $B $R -DWIDTH=16 -DSWIFT=1 ${s#* } src/${s%% *}.c -lm -o $W/${p%%:*} 2>/dev/null || gcc $B $R -DWIDTH=16 -DSWIFT=1 src/$s.c -lm -o $W/${p%%:*}; done
 gcc $B -DWIDTH=16 -DLEAVES=7 fitted/searchfit.c -lm -o $W/fit; T="-DSWIFT=2 -DMEMO=18 -DWAYS=2048"; gcc $B $R $T -DWIDTH=16 src/race.c -lm -o $W/race-rec; gcc $B $R $T -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 src/race.c -lm -o $W/race-more; gcc $B -DWIDTH=16 -DSWIFT=1 src/luck.c -lm -o $W/luck; set +e; }
# 10,000 positions of the network's own races at .1, valued by itself two ahead; seeds 66001 to 66195, and 66200 held out
chunk(){ o=$W/gen/$1; [ -f $o.txt ] && return; $AT PRICE=.1 $W/own $((Q+$1)) 10000 $C > $o.a 2> $o.err && $AT PRICE=.01 $W/leaves $C < $o.a > $o.leaves 2>> $o.err && $AT PRICE=.01 $W/two $C < $o.a > $o.b && awk -F, 'BEGIN{OFS=","}NR==FNR{o[FNR]=$7;next}{$10=$11=$12=$13=o[FNR];print}' $o.b $o.a > $o.tmp && rm $o.a $o.b && mv $o.tmp $o.txt || echo "FAILED chunk $1"; }
fit(){ o=$W/end/$1-$2; [ -f $o.bin ] && return; SQUARES=1 CHOICE=0 RATE=$1 HOLD=.01 LEVEL=.1 FREE=0 MARK=10 EVERY=26560 $W/fit $2 106240 $C $o.tmp $W/all.txt $W/few.txt $W/all.leaves $W/few.leaves > $o.log && mv $o.tmp $o.bin || echo "FAILED $o"; }
use(){ case $1 in more) echo "$SM PRICE=$2 $W/race-more $SMALL";; rec) echo "$AT PRICE=$2 $W/race-rec $C";; *) echo "$AT PRICE=$2 $W/race-rec $W/end/$1.bin";; esac; }
race(){ o=$W/race/$1_$2_$3; [ -f $o.csv ] && return; set -- $(use $1 $2) $3; n=${@:$(($#-1)):1}; b=${@:$#}; c="${@:1:$(($#-2))}"
 TIMES=$o.times $c $b $b $n > $o.races 2> $o.err && $W/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.luck 2>/dev/null && [ $(wc -l < $o.races) = 257 ] && paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv && rm $o.times $o.races $o.luck || echo "FAILED $o"; }
clock(){ set -- $1 $2 $(use $1 $2); n=${@:$#}; c="${@:3:$(($#-3))}"; echo $1 $2 $(RACES=${RACES:-0-63} $c 60 60 $n 2>&1 >/dev/null | grep -oE '[0-9.]+ (us|networks)' | cut -d' ' -f1); }; export -f chunk fit use race clock
case $2 in
teach) (seq 1 195; echo 200) | xargs -P4 -I{} bash -c 'chunk {}'; [ $(ls $W/gen/*.txt | wc -l) = 196 ] || exit 1; mkdir -p $W/end
 [ -f $W/few.leaves ] || { cat $(seq -f "$W/gen/%.0f.txt" 1 195) > $W/all.txt; cat $(seq -f "$W/gen/%.0f.leaves" 1 195) > $W/all.leaves; [ $(($(wc -l < $W/all.txt)*294)) = $(stat -c %s $W/all.leaves) ] || exit 1; cp $W/gen/200.txt $W/few.txt; cp $W/gen/200.leaves $W/few.leaves; }
 printf '%s\n' "1e-3 2" "1e-3 3" "3e-4 2" "3e-4 3" | xargs -P4 -L1 bash -c 'fit $0 $1'; [ $(ls $W/end/*.bin | wc -l) = 4 ] && echo "taught $(date -u +%T)";;
pick) for b in $(seq 0 15); do for p in 1 .1 .03 .01; do for n in rec 1e-3-2 1e-3-3 3e-4-2 3e-4-3; do echo $n $p $b; done; done; done | xargs -P4 -L1 bash -c 'race $0 $1 $2'; echo "picked $(date -u +%T)";;
judge) for b in $(seq 16 31); do for p in 1e9 1 .3 .1 .06 .03 .01 .003 .001 .00028; do for n in rec $3-2 $3-3 more; do [ $n$p = more.00028 ] || echo $n $p $b; done; done; done | xargs -P4 -L1 bash -c 'race $0 $1 $2'
 for r in 1 2 3 4 5; do for p in 1e9 1 .3 .1 .06 .03 .01 .003 .001 .00028; do for n in rec $3-2 $3-3 more; do [ $n$p = more.00028 ] || echo $n $p; done; done | shuf --random-source=<(yes $r); done | xargs -P4 -L1 bash -c 'clock $0 $1' > $W/times; echo "judged $(date -u +%T)";;
retime) for r in $(seq 6 25); do for p in 1e9 1 .3 .1 .06 .03 .01 .003 .001 .00028; do for n in rec $3-2 $3-3 more; do [ $n$p = more.00028 ] || echo $n $p; done; done | shuf --random-source=<(yes $r); done | xargs -P4 -L1 bash -c 'clock $0 $1' >> $W/times; echo "retimed $(date -u +%T)";;
esac
