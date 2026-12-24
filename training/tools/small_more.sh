#!/bin/bash
# What should a small network be taught from a large one's search? PLAN.md. Labels, six fits and their race; finished files are kept, so run it again to carry on.
#   tools/small_more.sh WORK MIX     WORK as tools/small_step.sh left it, with said0.txt, play0.leaves and few0; MIX is the text of today's positions
# Then python3 tools/small_step.py WORK/race. The start, the large network and the said fits keep their races from small_step.sh.
cd "$(dirname "$0")/.."; export W=$(cd $1 && pwd) M=$PWD/models XS=$PWD/results/size/xs2-tetris-4-20000.bin C=$PWD/models/playouts/tetris-only-1-leaffit-then-playouts-1.bin; MIX=$2; mkdir -p $W/gen $W/end $W/race; export PRUNE=99,.8
export SMALL="env PRUNER_NET=$M/pruner/xs-copy1-0001-20000-medium.net ADAPT=$M/adaptive/xs2-tetris-4-20000-two-ahead.txt" LARGE="env PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt PRICE=.01"
B="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
[ -x $W/gen/own ] || { gcc $B -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 src/ownmoves.c -lm -o $W/gen/own; gcc $B -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 -DDEEPER=0 src/leaves.c -lm -o $W/gen/leaves; gcc $B -DWIDTH=16 src/revalue.c -lm -o $W/gen/two; gcc $B -DWIDTH=16 -DDEEPER=2 -DMEMO=18 src/revalue.c -lm -o $W/gen/three; } 2>/dev/null
target(){ awk -F, 'BEGIN{OFS=","}NR==FNR{o[FNR]=$7;next}{$10=$11=$12=$13=o[FNR];print}' $1 $2; }; export -f target # the teacher's values as the labels, the small network's own kept
# chunks of 10,000 positions from the small network's own races, seeds 60001 on, valued by the large network two ahead
chunk(){ o=$W/gen/$1; [ -f $o.txt ] && return; $SMALL PRICE=.25 $W/gen/own $1 10000 $XS > $o.a 2> $o.err && $SMALL PRICE=.01 $W/gen/leaves $XS < $o.a > $o.leaves 2>> $o.err && $LARGE $W/gen/two $C < $o.a > $o.b && target $o.b $o.a > $o.tmp && rm $o.a $o.b && mv $o.tmp $o.txt || echo "FAILED chunk $1"; }; export -f chunk
seq 60001 60488 | xargs -P4 -I{} bash -c 'chunk {}'; [ $(ls $W/gen/60*.txt | wc -l) = 488 ] || exit 1
take(){ [ -f $W/$1.leaves ] && return; N=$2; cat $(seq -f "$W/gen/%.0f.txt" 60001 60488) | awk -F, -v n=$N '$5==0{k++}k>n{exit}{print}' > $W/$1.txt; cat $(seq -f "$W/gen/%.0f.leaves" 60001 60488) | head -c $(($(wc -l < $W/$1.txt)*294)) > $W/$1.tmp && mv $W/$1.tmp $W/$1.leaves; } # the first N positions
take own 974060; take more 4870300
# today's positions, valued by the large network three ahead
part(){ [ -f $W/gen/deep$1 ] || { $LARGE $W/gen/three $C < $W/gen/part$1 > $W/gen/deep$1.tmp && mv $W/gen/deep$1.tmp $W/gen/deep$1; }; }; export -f part
if [ ! -f $W/deep.txt ]; then [ -f $W/gen/part39 ] || awk -F, -v n=$(wc -l < $MIX) -v o=$W/gen/part '$5==0&&NR>(p+1)*n/40{p++}{print>(o p+0)}' $MIX
 seq 0 39 | xargs -P4 -I{} bash -c 'part {}'; cat $(seq -f "$W/gen/deep%.0f" 0 39) > $W/gen/deep; [ $(wc -l < $W/gen/deep) = $(wc -l < $W/said0.txt) ] || exit 1; target $W/gen/deep $W/said0.txt > $W/deep.tmp; ln -sf $W/play0.leaves $W/deep.leaves; mv $W/deep.tmp $W/deep.txt; fi
fit(){ o=$W/end/$1-$2; [ -f $o.bin ] && return; SQUARES=1 CHOICE=0 RATE=1e-3 HOLD=.01 LEVEL=.1 FREE=0 MARK=10 EVERY=26560 $W/fit0 $2 106240 $XS $o.tmp $W/$1.txt $W/few0 $W/$1.leaves $W/few0.leaves > $o.log && mv $o.tmp $o.bin || echo "FAILED $o"; }; export -f fit
printf '%s\n' "own 2" "deep 2" "own 3" "deep 3" "more 2" "more 3" | xargs -P4 -L1 bash -c 'fit $0 $1'; for k in own more deep; do for s in 2 3; do [ -f $W/end/$k-$s.bin ] || exit 1; done; done
# each fit's price: the one of .25 to .38 whose evaluations a move on block 60 are nearest the start's at .25. No score is kept.
count(){ $SMALL PRICE=$2 $W/race-sm 60 60 $1 2>&1 >/dev/null | grep -oE '[0-9.]+ networks' | cut -d' ' -f1; }; export -f count
if [ ! -f $W/prices ]; then a=$(count $XS .25); for n in own-2 own-3 more-2 more-3 deep-2 deep-3; do echo $n $(for p in .25 .26 .27 .28 .29 .30 .31 .32 .33 .34 .35 .36 .37 .38; do echo $p; done | xargs -P4 -I{} bash -c 'echo {} $(count '$W/end/$n.bin' {})' | sort -n | awk -v a=$a '{d=$2-a;if(d<0)d=-d;if(NR==1||d<b){b=d;p=$1;e=$2}}END{print p,e}'); done > $W/prices.tmp; mv $W/prices.tmp $W/prices; fi
export J=$M/taught/five-pair-1-24000-avg3000.bin
race(){ o=$W/race/$1-$2; [ -f $o.luck.csv ] && return; p=$(awk -v n=$1 '$1==n{print $2}' $W/prices)
 $SMALL PRICE=$p TIMES=$o.times $W/race-sm $2 $2 $W/end/$1.bin > $o.tmp 2> $o.err && $W/luck $o.times $J > $o.ltmp 2>/dev/null && mv $o.tmp $o.csv && mv $o.ltmp $o.luck.csv && rm $o.times || echo "FAILED $o"; }; export -f race
for b in $(seq 0 31); do for p in own-2 own-3 more-2 more-3 deep-2 deep-3; do echo $p $b; done; done | xargs -P4 -L1 bash -c 'race $0 $1'
[ $(ls $W/race/{own,more,deep}-*.luck.csv | wc -l) = 192 ] && touch $W/moredone
