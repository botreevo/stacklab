#!/bin/bash
# How much of what playouts know can a network learn, by labels and by size? PLAN.md, "Can a network learn what the playouts know?"
#   tools/learn.sh WORK MIX BIG     MIX: the playout labels, BIG: the held-out positions, both as again_fit.sh's KIND.txt. Finished steps are kept.
# An eighth, a quarter, a half and all of the old labels, nested and in whole chunks, two sizes, seeds 1 and 2, four fits at a time, then the held-out choices.
# At the record's size all of them is the record network and its second seed, which are there already. Read with tools/learnable.py.
set -e; cd "$(dirname "$0")/.."; mkdir -p $1; export W=$(cd $1 && pwd) S=models/leaves/tetris-only-1-leaffit-1.bin X="-DROWF=48 -DCOLF=32 -DHID=64"
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DEXPECT=1 -DTETRIS_ONLY=1"; R="-mprefer-vector-width=512 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DRACE_H=340"
[ -x $W/revalue-wide ] || { gcc $F $R src/leaves.c -lm -o $W/leaves; gcc $F fitted/searchfit.c -lm -o $W/fit-same; gcc $F $X fitted/searchfit.c -lm -o $W/fit-wide; gcc $F $R src/revalue.c -lm -o $W/revalue-same; gcc $F $R $X src/revalue.c -lm -o $W/revalue-wide; }
export PRUNE=99,.8 PRICE=.01 PRUNER_NET=$PWD/models/pruner/five-642556484-8200-medium.net ADAPT=$PWD/models/adaptive/run1-two-ahead.txt
if [ ! -f $W/8.leaves ]; then # the chunks in an order where the first eighth, quarter and half are nested
 awk -F, '$1<20000' $2 > $W/old; awk -F, '!s[$1]++{print $1}' $W/old | sort -n | awk '{i=NR-1;print $1,i%8==0?1:i%4==0?2:i%2==0?3:4}' > $W/chunks
 for g in 1 2 3 4; do awk -v g=$g 'NR==FNR{if($2==g)k[$1]=1;next}{split($0,a,",")}a[1] in k' $W/chunks $W/old > $W/g$g & done; wait
 for g in 1 2 3 4; do # each group in four parts, cut only between positions
  awk -F, -v n=$(wc -l < $W/g$g) -v o=$W/part '$5==0&&NR>(p+1)*n/4{p++}{print>(o p+0)}' $W/g$g
  for p in 0 1 2 3; do ($W/revalue-same $S < $W/part$p > $W/v$p && $W/leaves $S < $W/v$p > $W/l$p) & done; for j in $(jobs -p); do wait $j; done; cat $W/v[0-3] > $W/g$g.txt; cat $W/l[0-3] > $W/g$g.leaves
 done; rm $W/part? $W/v? $W/l? $W/g? $W/old
 cat $W/g1.txt > $W/1.txt; cat $W/g[12].txt > $W/2.txt; cat $W/g[1-3].txt > $W/4.txt; cat $W/g[1-4].txt > $W/8.txt
 cat $W/g1.leaves > $W/1.leaves; cat $W/g[12].leaves > $W/2.leaves; cat $W/g[1-3].leaves > $W/4.leaves; cat $W/g[1-4].leaves > $W/8.tmp; rm $W/g?.txt $W/g?.leaves; mv $W/8.tmp $W/8.leaves
fi
for n in 1 2 4 8; do echo "$n eighths: $(cut -d, -f1 $W/$n.txt | uniq | sort -u | wc -l) chunks, $(awk -F, '$5==0' $W/$n.txt | wc -l) positions"; done
if [ ! -f $W/few.leaves ]; then awk -F, '$5==0{n++}n>200{exit}{print}' $W/1.txt > $W/few; $W/leaves $S < $W/few > $W/few.tmp; mv $W/few.tmp $W/few.leaves; fi # searchfit wants a set to print progress on; nothing is chosen by it
for s in 1 2; do cp $S $W/same-$s.start; python3 tools/widen.py $S $W/wide-$s.start 48 32 64 $s; done
fit(){ k=$1 n=$2 s=$3 o=$W/$1-$2-$3; [ -f $o.bin ] || { SAVE=$o.state SQUARES=1 CHOICE=0 RATE=3e-4 HOLD=.01 LEVEL=.1 FREE=1 MARK=10 EVERY=99999 $W/fit-$k $s $((21303*n/8)) $W/$k-$s.start $o.tmp $W/$n.txt $W/few $W/$n.leaves $W/few.leaves >> $o.log && mv $o.tmp $o.bin && rm -f $o.state; }; }
value(){ o=$W/big-$1; [ -f $o.csv ] || { $W/revalue-${3:-same} $2 < $BIG > $o.tmp && mv $o.tmp $o.csv; }; }; export -f fit value; export BIG=$(realpath $3)
for s in 1 2; do for k in wide; do echo fit $k 8 $s; done; done > $W/jobs; for n in 4 2 1; do for s in 1 2; do for k in wide same; do echo fit $k $n $s; done; done; done >> $W/jobs
xargs -P4 -L1 bash -c '$0 "$@"' < $W/jobs; sha1sum $W/*-[1248]-[12].bin
{ echo value start $S; for s in 1 2; do echo value same-8-$s models/playouts/tetris-only-1-leaffit-then-playouts-$s.bin; for n in 1 2 4; do echo value same-$n-$s $W/same-$n-$s.bin; done; for n in 1 2 4 8; do echo value wide-$n-$s $W/wide-$n-$s.bin wide; done; done; } | xargs -P4 -L1 bash -c '$0 "$@"'
echo "all there"
