#!/bin/bash
# Perfect tens with no search, several networks or pairs on the same deals, for tools/tenbare.py.   tools/tenbare.sh OUT FIRST GAMES CORES NAME=NET...
# NET as for tools/luckswap.sh's dealer: x: from random weights, l: or r: asked by the lower edge with the well on the left or right, A,B the average of two. Every claim is under the app's cap. Files of 2,500 games; finished ones are kept.
set -e; mkdir -p $1; export O=$(cd $1 && pwd); F=$2 G=$3 C=$4; shift 4; cd "$(dirname "$0")/.."; [ -s build/table10.bin ] || make build/table10.bin
[ -x $O/tentime ] || gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=3 -DTEN=1 -DPRUNER=1 -DCLOCK=340 -DTWOCLOCKS=100 -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DFAST=1 -DSWIFT=1 -mprefer-vector-width=512 src/tentime.c -lm -o $O/tentime
export TEN_TABLE=$PWD/build/table10.bin CLAIMCAP=1 MARGIN=1 REPLIES=3 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.90
one(){ o=$O/$1-$2; [ -s $o.csv ] || { TRACE=$o.tr $O/tentime $2 2500 $3 > $o.t && mv $o.tr $o.trace && mv $o.t $o.csv; }; }; export -f one
for i in $(seq $F 2500 $((F+G-1))); do for m in "$@"; do echo ${m%%=*} $i ${m#*=}; done; done | xargs -P$C -L1 bash -c 'one "$0" "$@" || exit 255'
