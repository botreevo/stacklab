#!/bin/bash
# A pruner taught by what it loses, for the regrown dial at 10,000 pieces (PLAN.md).  tools/prunedial.sh WORK STEP     STEP: build, train, judge, share or races. Finished parts are kept.
set -e; mkdir -p $1; export W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; M=$PWD/models; export NET=$M/tetris-s24-36-24-96-high-dial-3.bin OLD=$M/pruner/larger-high-dial-3.net judge=$M/tetris-rc-high-dial-1.bin RATES=$PWD/results/grown-dial/rate-table-leg-2.csv
cc="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=1 -DSPATIAL=1 -DDELTA=2 -DSTART=-10 -DLONG_CYCLE=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1"
dial="-DREBORN=1 -DDISCOUNT=.997 -DDIAL=64 -DDIAL_LOW=3600. -DDIAL_HIGH=72000000."; shape="-DROWF=36 -DCOLF=24 -DHID=96"; long="-DDIALRACE=1 -DRACE_H=10000 -DPLAY_H=10000"
labels(){ for i in 1 2 3 4; do [ -f $W/$1$i.bin ] || { $W/b/prunedata $2$i $3 $NET > $W/$1$i.tmp && mv $W/$1$i.tmp $W/$1$i.bin; } & done; wait; }
one(){ f=$W/races/$1-$2; [ -s $f.csv ] || { TIMES=$f.moves RACES=$2-$(($2+7)) $W/race $1 $1 $NET > $f.tmp 2> $f.err; mv $f.tmp $f.csv; }
 [ -s $f.luck ] || { $W/dialluck $f.moves $judge results/dial/rate-table-high-1.csv > $f.ltmp 2>> $f.err; mv $f.ltmp $f.luck; rm $f.moves; }; }; export -f one
case $2 in
build) make -s ARCH=native SPATIAL=1 WIDTH=24 CAP=1 DELTA=2 CFLAGS="-DTETRIS_ONLY=1 -DSTART=-10 -DLONG_CYCLE=1 -mprefer-vector-width=512 $dial $long $shape" BUILD=$W/b $W/b/prunedata
 $cc -DWIDTH=24 $shape $dial $long -DPRUNER=1 -DSEARCH=3 -DREPLIES=1 src/race.c -o $W/race -lm -ldl; $cc -DWIDTH=16 $dial src/dialluck.c -o $W/dialluck -lm -ldl
 gcc -O3 -march=native -mprefer-vector-width=512 -ffast-math -fopenmp -DBANDROWS=5 -DCAP=340 -DDECAY=0 -DDELTA=2 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DWIDTH=16 -Isrc -DSEARCH=0 src/prunetrain.c -lm -o $W/prunetrain;;
train) labels learn 7788000 600; T=20 $W/prunetrain $OLD $W/new.net 1 40000 .001 0 3 $W/learn?.bin;;
judge) labels test 7789000 90; cat $W/test?.bin > $W/test.bin; for p in old:$OLD new:$W/new.net; do $W/prunetrain judge ${p#*:} $W/test.bin > $W/${p%%:*}.csv; done
 for s in .8 .97; do echo "at $s"; SHARE=$s python3 tools/prunejudge.py old=$W/old.csv new=$W/new.csv; done;;
share) for s in $3; do for p in $OLD@$s ${4//,/ }; do case $p in *@*) ;; *) p=$W/new.net@$p;; esac; echo $p; done; done | xargs -P4 -I{} bash -c 'p={}; PRUNE=99,${p#*@} PRUNER_NET=${p%@*} RACES=0-7 $W/race 23 23 $NET 2>&1 >/dev/null | tail -1 | sed "s|^|$p: |"';; # what is valued at each share
races) mkdir -p $W/races; export PRUNE=99,$3 PRUNER_NET=$W/new.net; for r in $(seq 0 8 248); do for b in 24 25 26 27; do echo $b $r; done; done | xargs -P4 -L1 bash -c 'set -e; one $0 $1';;
esac
