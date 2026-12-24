#!/bin/bash
# The working recipe at another size (PLAN.md, "What teaching adds at each size"): labels, fits and races for two starts. Finished files are kept, so run it again to carry on.
#   tools/size_step.sh WORK SIZE LUCK     SIZE is 32809, 4245 or 1001; LUCK the luck program, as tools/speed_curve.sh builds it. Then python3 tools/size_step.py WORK
cd "$(dirname "$0")/.."; mkdir -p $1/{gen,end,race}; export W=$(cd $1 && pwd) LUCK=$3 M=$PWD/models C=$PWD/models/playouts/tetris-only-1-leaffit-then-playouts-1.bin PRUNE=99,.8
case $2 in 32809) S="-DWIDTH=16 -DROWF=24 -DHID=64" F="-DSWIFT=1" FAST=.214 SLOW=.00096 Q=64000 A=rows-642556484-105600-avg1000 Z=rows-2469936583-105600-avg1000;;
 4245) S="-DWIDTH=4 -DROWF=8 -DHID=24" F= FAST=.0663 SLOW=.000501 Q=64200 A=rows4245-1103189712-52800-avg1000 Z=rows4245-3626284108-52800-avg1000;;
 1001) S="-DWIDTH=2 -DROWF=4 -DHID=10" F= FAST=.0651 SLOW=.000653 Q=64400 A=rows1001-642556484-52800-avg1000 Z=rows1001-1103189712-52800-avg1000;; esac
export FAST=${P40:-$FAST} SLOW=${P1000:-$SLOW} Q AT="env PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-three-ahead.txt" TWO="env PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt PRICE=.01"
[ -f $W/a.bin ] || { cp $M/$A.bin $W/a.bin; cp $M/$Z.bin $W/b.bin; }
B="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1" R="-DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
S="$S -DCOLF=0 -DRESIDUAL=0"; [ -x $W/clock ] || { set -e; gcc $B $R $S $F src/ownmoves.c -lm -o $W/own; gcc $B $R $S $F -DDEEPER=0 src/leaves.c -lm -o $W/leaves; gcc $B $R -DWIDTH=16 -DSWIFT=1 src/revalue.c -lm -o $W/two; gcc $B $S -DLEAVES=7 fitted/searchfit.c -lm -o $W/fit
 gcc $B $R $S $F -DMEMO=18 -DWAYS=1024 src/race.c -lm -o $W/race-net; gcc $B $R $S -DMEMO=18 -DWAYS=1024 src/race.c -lm -o $W/clock; set +e; } 2>/dev/null
# 1. chunks of 10,000 positions of each start's own races at its 40 us setting, valued by the large network two ahead: seeds Q+1 to Q+98 for a, Q+101 to Q+198 for b; Q+99 and Q+199 are held out of the fits
chunk(){ i=$((Q+$1)) o=$W/gen/$1; [ -f $o.txt ] && return; n=a; [ $1 -gt 100 ] && n=b
 $AT PRICE=$FAST $W/own $i 10000 $W/$n.bin > $o.a 2> $o.err && $AT PRICE=.01 $W/leaves $W/$n.bin < $o.a > $o.leaves 2>> $o.err && $TWO $W/two $C < $o.a > $o.b && awk -F, 'BEGIN{OFS=","}NR==FNR{o[FNR]=$7;next}{$10=$11=$12=$13=o[FNR];print}' $o.b $o.a > $o.tmp && rm $o.a $o.b && mv $o.tmp $o.txt || echo "FAILED chunk $1"; }; export -f chunk
if [ ! -f $W/b.leaves ]; then (seq 1 99; seq 101 199) | xargs -P4 -I{} bash -c 'chunk {}'; [ $(ls $W/gen/*.txt | wc -l) = 198 ] || exit 1
 for n in a b; do k=0; [ $n = b ] && k=100; cat $(seq -f "$W/gen/%.0f.txt" $((k+1)) $((k+98))) | awk -F, '$5==0{k++}k>974060{exit}{print}' > $W/$n.txt; cat $(seq -f "$W/gen/%.0f.leaves" $((k+1)) $((k+98))) | head -c $(($(wc -l < $W/$n.txt)*294)) > $W/$n.tmp
 cp $W/gen/$((k+99)).txt $W/$n-few.txt; cp $W/gen/$((k+99)).leaves $W/$n-few.leaves; mv $W/$n.tmp $W/$n.leaves; done; fi
# 2. a fit from each start at rate 1e-3 (the recipe) and at 3e-4 (beside it)
fit(){ o=$W/end/$1$2; [ -f $o.bin ] && return; SQUARES=1 CHOICE=0 RATE=$2 HOLD=.01 LEVEL=.1 FREE=0 MARK=10 EVERY=26560 $W/fit 2 106240 $W/$1.bin $o.tmp $W/$1.txt $W/$1-few.txt $W/$1.leaves $W/$1-few.leaves > $o.log && mv $o.tmp $o.bin || echo "FAILED $o"; }; export -f fit
printf '%s\n' "a 1e-3" "b 1e-3" "a 3e-4" "b 3e-4" | xargs -P4 -L1 bash -c 'fit $0 $1'; [ $(ls $W/end/*[34].bin | wc -l) = 4 ] || exit 1
# 3. each fit's prices: where its evaluations a move equal its start's, between three prices on a line in the logarithms, on races 0-63 of block 60. No score is kept.
net(){ case $1 in a|b) echo $W/$1.bin;; *) echo $W/end/$1.bin;; esac; }; count(){ echo $1 $2 $3 $($AT RACES=0-63 PRICE=$3 $W/race-net 60 60 $(net $1) 2>&1 >/dev/null | grep -oE '[0-9.]+ networks' | cut -d' ' -f1); }; export -f net count
[ -f $W/prices ] || { for t in 40 1000; do p=$FAST; [ $t = 1000 ] && p=$SLOW; echo a $t $p; echo b $t $p; for n in a1e-3 b1e-3 a3e-4 b3e-4; do for k in .7 1 1.4; do echo $n $t $(awk "BEGIN{printf \"%.7f\",$p*$k}"); done; done; done | xargs -P4 -L1 bash -c 'count $0 $1 $2' > $W/counts
 python3 - $W/counts > $W/prices.tmp <<'P' && mv $W/prices.tmp $W/prices || exit 1
import math, sys
d = {}
for l in open(sys.argv[1]): n, t, p, e = l.split(); d.setdefault((n, t), []).append((math.log(float(p)), math.log(float(e))))
for (n, t), v in sorted(d.items()):
    if len(v) == 1: print(n, t, f'{math.exp(v[0][0]):.6g}'); continue
    y = d[n[0], t][0][1]; v.sort(); i = 0 if y >= v[1][1] else 1; (p, e), (q, f) = v[i:i + 2]; print(n, t, f'{math.exp(p + (y - e) * (q - p) / (f - e)):.4g}')
P
}
# 4. races, blocks 0-15, with their luck: the starts and the 1e-3 fits at both times, the 3e-4 fits at 40 us
race(){ o=$W/race/$1-$2-$3; [ -f $o.luck.csv ] && return; p=$(awk -v n=$1 -v t=$2 '$1==n&&$2==t{print $3}' $W/prices)
 $AT PRICE=$p TIMES=$o.times $W/race-net $3 $3 $(net $1) > $o.tmp 2> $o.err && $LUCK $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.ltmp 2>/dev/null && mv $o.tmp $o.csv && mv $o.ltmp $o.luck.csv && rm $o.times || echo "FAILED $o"; }; export -f race
for t in 40 1000; do for b in $(seq 0 15); do for n in a b a1e-3 b1e-3 a3e-4 b3e-4; do [ $t$n = 1000a3e-4 ] || [ $t$n = 1000b3e-4 ] || echo $n $t $b; done; done; done | xargs -P4 -L1 bash -c 'race $0 $1 $2'
[ $(ls $W/race/*.luck.csv | wc -l) = 160 ] || exit 1
# 5. times: the ordinary build, one at a time on an idle machine, four rounds
[ -f $W/times ] || { for r in 1 2 3 4; do awk '$2==40||$1!~/3e-4/' $W/prices | while read n t p; do k=0-79; [ $t = 1000 ] && k=0-47; echo $n $t $($AT RACES=$k PRICE=$p $W/clock 60 60 $(net $n) 2>&1 >/dev/null | grep -oE '[0-9.]+ us' | cut -d' ' -f1); done; done > $W/times.tmp; mv $W/times.tmp $W/times; }
touch $W/alldone
