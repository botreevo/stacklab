#!/bin/bash
# Races by the best 340 player playing its close calls out while it plays: PLAN.md, "How many Tetrises are left to win by judging moves better?"
#   K=64 tools/playrace.sh OUT FIRST LAST [CORES]     K is the most playouts a landing; blocks FIRST to LAST, 4 races a file. Finished files are kept: run it again to go on.
# RACES0=128 RACES1=252 plays only the files starting at those races, to split a block between machines.
# Writes OUT/kK-BLOCK-RACE.csv: src/playrace.c's lines with the luck of the pieces, in points by the usual judge (taught seed 1), added at the end.
set -e; mkdir -p $1; export O=$(cd $1 && pwd) K=${K:-64}; cd "$(dirname "$0")/.."; export M=$PWD/models
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DSWIFT=${SWIFT:-0}"
[ -x $O/luck ] || { gcc $F -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DTETRIS_ONLY=1 -DRACE_H=340 -DMEMO=18 -DWAYS=1024 src/playrace.c -lm -o $O/playrace; gcc $F src/luck.c -lm -o $O/luck; }
export PRUNE=99,.8 PRUNER_NET=$M/pruner/tetris-only-1-24000-avg3000-medium.net ADAPT=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt PRICE=.00028 ADAPT2=$M/adaptive/run1-two-ahead.txt PRICE2=.01 MARGIN=35 WITHIN=10 SPREAD=27 NOISE=195 DROP=2
one(){ o=$O/k$K-$1-$2; [ -f $o.csv ] && return
 TIMES=$o.times RACES=$2-$(($2+3)) $O/playrace $1 $1 $M/playouts/tetris-only-1-leaffit-then-playouts-1.bin > $o.races && $O/luck $o.times $M/taught/five-pair-1-24000-avg3000.bin > $o.luck &&
 [ $(wc -l < $o.races) = 5 ] && paste -d, $o.races <(cut -d, -f6 $o.luck) > $o.tmp && mv $o.tmp $o.csv && rm $o.times $o.races $o.luck || { echo "FAILED $1 $2" >&2; exit 255; }; }; export -f one
for b in $(seq $2 $3); do for a in $(seq ${RACES0:-0} 4 ${RACES1:-252}); do echo $b $a; done; done | xargs -P${4:-4} -L1 bash -c 'one $0 $1'
echo "k$K: $(ls $O/k$K-*.csv | wc -l) files of 4 races"
