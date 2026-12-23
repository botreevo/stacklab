#!/bin/bash
# The first look's fits: PLAN.md, "Does repeating the step from the new network gain again?"
#   tools/again_fit.sh WORK KIND SEEDS DIR...     KIND is a name, e.g. far; SEEDS e.g. "1 2"; every DIR/*.csv is a chunk of labels
# Search values and leaves are remade by C (four cores), then a fit a seed, one core each. Writes WORK/KIND-SEED.bin. Finished steps are kept.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export W=$(cd $1 && pwd); K=$2; SEEDS=$3; shift 3; M=$PWD/models; export C=$M/playouts/tetris-only-1-leaffit-then-playouts-1.bin
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
[ -x $W/searchfit ] || { gcc $F $R src/leaves.c -lm -o $W/leaves; gcc $F $R src/revalue.c -lm -o $W/revalue; gcc $F fitted/searchfit.c -lm -o $W/searchfit; }
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$M/pruner/five-642556484-8200-medium.net ADAPT=$M/adaptive/run1-two-ahead.txt
if [ ! -f $W/$K.leaves ]; then
 for d in "$@"; do find "$d" -name '*.csv'; done | awk -F/ '{print $NF" "$0}' | sort | cut -d' ' -f2- > $W/$K.list; xargs cat < $W/$K.list > $W/$K.raw
 # four parts, cut only between positions
 awk -F, -v n=$(wc -l < $W/$K.raw) -v o=$W/$K.part '$5==0&&NR>(p+1)*n/4{p++}{print>(o p+0)}' $W/$K.raw
 for p in 0 1 2 3; do ($W/revalue $C < $W/$K.part$p > $W/$K.v$p && $W/leaves $C < $W/$K.v$p > $W/$K.l$p) & done; for j in $(jobs -p); do wait $j; done
 cat $W/$K.v[0-3] > $W/$K.txt; cat $W/$K.l[0-3] > $W/$K.tmp; rm $W/$K.part? $W/$K.v? $W/$K.l? $W/$K.raw; mv $W/$K.tmp $W/$K.leaves
fi
echo "$K: $(wc -l < $W/$K.list) chunks, $(awk -F, '$5==0' $W/$K.txt | wc -l) positions, $(wc -l < $W/$K.txt) landings"
# searchfit wants a set to print progress on; the first 200 positions of the labels do, as nothing is chosen by it
if [ ! -f $W/$K.few.leaves ]; then awk -F, '$5==0{n++}n>200{exit}{print}' $W/$K.txt > $W/$K.few; $W/leaves $C < $W/$K.few > $W/$K.few.leaves; fi
for s in $SEEDS; do [ -f $W/$K-$s.bin ] || (SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=1375 $W/searchfit $s 5500 $C $W/$K-$s.tmp $W/$K.txt $W/$K.few $W/$K.leaves $W/$K.few.leaves > $W/$K-$s.log && mv $W/$K-$s.tmp $W/$K-$s.bin) & done; for j in $(jobs -p); do wait $j; done
for s in $SEEDS; do sha1sum $W/$K-$s.bin; done
