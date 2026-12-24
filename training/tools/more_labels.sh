#!/bin/bash
# The record network's own fit with twice the playout labels: PLAN.md, "Twice the playout labels".
#   tools/more_labels.sh WORK OLD BIG DIR...     OLD: the first labels, and BIG: the held-out positions, as learn.sh's MIX and BIG; every DIR/*.csv is a chunk of new labels. Finished steps are kept.
# Search values and leaves are remade by the starting network (four cores), then a fit a seed, one core each, and their search values on BIG. Read with ERRORS=1 tools/learnable.py.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export W=$(cd $1 && pwd) S=models/leaves/tetris-only-1-leaffit-1.bin; OLD=$(realpath $2); export BIG=$(realpath $3); shift 3
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
[ -x $W/revalue ] || { gcc $F $R src/leaves.c -lm -o $W/leaves; gcc $F fitted/searchfit.c -lm -o $W/fit; gcc $F $R src/revalue.c -lm -o $W/revalue; }
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$PWD/models/pruner/five-642556484-8200-medium.net ADAPT=$PWD/models/adaptive/run1-two-ahead.txt
if [ ! -f $W/all.leaves ]; then
 [ -f $W/raw.done ] || { awk -F, '$1<20000' $OLD > $W/raw; for d in "$@"; do find "$d" -name '*.csv'; done | awk -F/ '{print $NF" "$0}' | sort | cut -d' ' -f2- > $W/list; xargs cat < $W/list >> $W/raw
  [ -z "$(cut -d/ -f1- $W/list | awk -F/ '{print $NF}' | uniq -d)" ] || { echo "a chunk is there twice"; exit 1; }
  awk -F, -v n=$(wc -l < $W/raw) -v o=$W/part '$5==0&&NR>(p+1)*n/16{p++}{print>(o sprintf("%02d",p))}' $W/raw; rm $W/raw; touch $W/raw.done; } # sixteen parts, cut only between positions
 one(){ [ -f $W/l$1 ] || { $W/revalue $S < $W/part$1 > $W/v$1 && $W/leaves $S < $W/v$1 > $W/l$1.tmp && mv $W/l$1.tmp $W/l$1; }; }; export -f one; seq -f %02g 0 15 | xargs -P4 -I{} bash -c 'one {}'
 cat $W/v?? > $W/all.txt; for p in $W/l??; do cat $p; rm $p; done > $W/all.tmp; rm $W/v?? $W/part??; mv $W/all.tmp $W/all.leaves
fi
P=$(awk -F, '$5==0' $W/all.txt | wc -l); echo "$(cut -d, -f1 $W/all.txt | uniq | sort -u | wc -l) chunks, $P positions"
[ -f $W/few.leaves ] || { awk -F, '$5==0{n++}n>200{exit}{print}' $W/all.txt > $W/few; $W/leaves $S < $W/few > $W/few.tmp; mv $W/few.tmp $W/few.leaves; } # searchfit wants a set to print progress on; nothing is chosen by it
export U=$((P*3000/110000)) # the record's 21,303 steps for its 781,118 positions
fit(){ o=$W/same-16-$1; [ -f $o.bin ] || { SAVE=$o.state SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=99999 $W/fit $1 $U $S $o.tmp $W/all.txt $W/few $W/all.leaves $W/few.leaves >> $o.log && mv $o.tmp $o.bin && rm -f $o.state; }; }
value(){ [ -f $W/big-$1.csv ] || { $W/revalue $2 < $BIG > $W/big-$1.tmp && mv $W/big-$1.tmp $W/big-$1.csv; }; }; export -f fit value
{ echo fit 1; echo fit 2; echo value start $S; for s in 1 2; do echo value same-8-$s models/playouts/tetris-only-1-leaffit-then-playouts-$s.bin; done; } | xargs -P4 -L1 bash -c '$0 "$@"'
for s in 1 2; do value same-16-$s $W/same-16-$s.bin; done; sha1sum $W/same-16-?.bin; echo "all there"
