#!/bin/bash
# A deeper look for the 10,000-piece dial (PLAN.md).  tools/deeperlook.sh WORK STEP     STEP: build, or DEPTH KIND FIRST LAST (seeds, 1,000 positions each; danger 250) [extra: 240 more playouts for changed choices in band 3 and up]. Finished parts are kept
set -e; mkdir -p $1/pos; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; export M=$PWD/models/tetris-s24-36-24-96-high-dial-3.bin RATES=$PWD/results/grown-dial/rate-table-leg-2.csv PRUNE_MASS=.97 PRUNER_NET=$PWD/models/pruner/larger-high-dial-3.net
if [ $2 = build ]; then gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 \
 -DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000. -DWIDTH=24 -DROWF=36 -DCOLF=24 -DHID=96 -DPRUNED=1 src/diallabels.c -o $W/new -lm -ldl; mv $W/new $W/extra; [ -f $W/diallabels ] || cp $W/extra $W/diallabels; exit; fi
export D=$2 K=$3; mkdir -p $W/far$D
one(){ p=$W/pos/$K-$1; o=$W/far$D/$K-$1; n=1000; [ $K = danger ] && n=250; T="timeout 7000 $W/diallabels"
 [ -s $p.pos ] || { $T positions $1 $n $K $M > $p.tmp 2> $p.err && mv $p.tmp $p.pos; }
 [ -s $o.values ] || { $T look $M $D $o.vtmp < $p.pos > $o.new && mv $o.vtmp $o.values; }
 [ -s $o.csv ] || { python3 tools/dialchoices.py pair $p.pos $o.new | $T play $M 24 30 $1 > $o.tmp && mv $o.tmp $o.csv; }; }; export -f one
extra(){ p=$W/pos/$K-$1; o=$W/far$D/$K-$1; [ -s $o.extra ] || { python3 tools/dialchoices.py pair $p.pos $o.new | BANDS=3 timeout 7000 $W/extra play $M 240 30 $((50000+$1)) > $o.xtmp && mv $o.xtmp $o.extra; }; }; export -f extra
seq $4 $5 | xargs -P 4 -I{} bash -c "${6:-one} {}"
