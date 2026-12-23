#!/bin/bash
# Is the best player wrong about boards in trouble? One CSV a chunk of races. Resumable: run it again and it makes what's missing.
#   tools/trouble.sh OUT FIRST LAST [CORES]     a chunk's number is its seed. RACES=100 and PLAYOUTS=4 a chunk unless set.
set -e; cd "$(dirname "$0")/.."; export O=$1 M=$PWD/models; mkdir -p $O; O=$(cd $O && pwd)
if [ ! -x $O/trouble ]; then
 F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DPRUNER=1 -DADAPTIVE=1 -DSEARCH=1 -DREPLIES=3 -DMEMO=18 -DFAST=1 -DWAYS=1024 -DRACE_H=340"
 gcc $F -DTETRIS_ONLY=0 -DNES_HALF=1 -c src/trouble.c -o $O/nes.o; gcc $F -DTETRIS_ONLY=1 src/trouble.c $O/nes.o -lm -o $O/trouble
fi
export PRUNE=99,.8 PRICE=.00026 PRUNER_NET=$M/pruner/tetris-only-1-24000-avg3000-medium.net ADAPT=$M/adaptive/tetris-only-1-24000-avg3000-three-ahead.txt
export NES_PRICE=.00025 NES_PRUNER=$M/pruner/taught-five-pair-1-24000-avg3000-medium.net NES_ADAPT=$M/adaptive/taught-five-pair-1-24000-avg3000-three-ahead.txt
one(){ o=$O/$1; [ -f $o.csv ] && return; $O/trouble $1 ${RACES:-100} ${PLAYOUTS:-4} $M/playouts/tetris-only-1-searchfit-440k-1.bin $M/taught/five-pair-1-24000-avg3000.bin > $o.tmp 2> $o.log && mv $o.tmp $o.csv || { echo "FAILED $1" >&2; exit 255; }; }; export -f one
seq $2 $3 | xargs -P${4:-4} -I{} bash -c 'one {}'
