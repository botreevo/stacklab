#!/bin/bash
# A finished dial's rate table and its 1,024 races of 10,000 pieces without search, blocks 20-23, luck out, for tools/growngate.py (PLAN.md).
# usage: tools/dialgate.sh WORK MODEL NAME     about 20 minutes on 4 cores; finished parts are kept. Leaves results/grown-dial/gate-NAME.csv and rate-table-NAME.csv, and prints no score
set -e; mkdir -p $1/$3; W=$(cd $1 && pwd); export out=$W/$3 m=$(realpath $2) B=$W; n=$3; cd "$(dirname "$0")/.."; export judge=$PWD/models/tetris-rc-high-dial-1.bin RATES=$out/rates.csv
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."
[ -x $W/both ] || $cc -DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96 src/both.c -o $W/both -lm -ldl; [ -x $W/dialluck ] || $cc -DWIDTH=16 src/dialluck.c -o $W/dialluck -lm -ldl
[ -f $out/rates.done ] || { LOW=3 HIGH=60000 STEP=2 WORKERS=4 PIECES=500000 SEED=71 timeout 3000 python3 tools/dialrates.py table $W/both $m $RATES > $out/rates.out; touch $out/rates.done; }
one(){ f=$out/$1-$2; [ -s $f.luck ] && return; MOVE=1 TIMES=$f.moves RACES=$2-$(($2+63)) timeout 3000 $B/both race $1 $1 $m 1200000 10000 > $f.csv 2> $f.err && $B/dialluck $f.moves $judge results/dial/rate-table-high-1.csv > $f.tmp 2>> $f.err && mv $f.tmp $f.luck && rm $f.moves; }; export -f one
for b in 20 21 22 23; do for r in 0 64 128 192; do echo $b $r; done; done | xargs -P 4 -L 1 bash -c 'one $0 $1'
{ head -1 $out/20-0.luck; for b in 20 21 22 23; do for r in 0 64 128 192; do tail -n +2 $out/$b-$r.luck; done; done; } > results/grown-dial/gate-$n.csv; cp $RATES results/grown-dial/rate-table-$n.csv
[ $(wc -l < results/grown-dial/gate-$n.csv) = 1025 ]; echo "$n done $(date -u +%T)"
