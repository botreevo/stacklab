#!/bin/bash
# Builds into OUT: selfprice (src/selfprice.c, -DLUCKY=1, one thread, the small endless player's shape), selfprice-fair without it, and judge.so (src/luckjudge.c). usage, from training/: tools/luckytrain.sh OUT
set -e; o=$1; mkdir -p $o
f="-DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DLONG_CYCLE=1"
make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2 CFLAGS="$f" BUILD=$o/fair $o/fair/selfprice; make -s ARCH=native CAP=1 WIDTH=16 SPATIAL=1 DELTA=2 CFLAGS="$f -DLUCKY=1 -fopenmp" BUILD=$o/luck $o/luck/selfprice
gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -shared -fPIC -Isrc -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DWIDTH=16 -DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -DTETRIS_ONLY=1 -DSWIFT=2 -DLONG_CYCLE=1 -DPRUNED=1 src/luckjudge.c -lm -ldl -o $o/judge.so; for i in 1 2 3; do cp $o/judge.so $o/judge.so.$i; done
