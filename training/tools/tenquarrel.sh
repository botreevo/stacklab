#!/bin/bash
# Whose early landings make more perfect tens, where two networks' favourites differ? (PLAN.md, "Are ten-ending-4's early landings good risks or blunders?")
#   tools/tenquarrel.sh OUT FIRST HUNTS SHARE EACH [CORES]      hunts in lots of 500; both landings of each quarrel played on EACH times by either network with the small search and the pruner taught by chance (taught50 in tools/tentime.txt). Finished lots are kept. Read with tools/tenquarrel.py OUT
set -e; mkdir -p $1; export O=$(cd $1 && pwd) SHARE=$4 EACH=$5 SEED=900000000000; cd "$(dirname "$0")/.."
export A=models/shared/teachers/ten-ending-4-mirrored.bin B=models/hundred/ten-ending-2.bin TEN_TABLE=$PWD/build/table10.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DFAST=1 -DCAP=100 -DCLOCK=340 -DTEN=1"
[ -x $O/tenrival ] || gcc $F -DCACHES=2 -DSURVIVAL=0 -DRESTART=2 -DEXPECT=1 src/tenrival.c -lm -o $O/tenrival
[ -x $O/tentime ] || gcc $F -DSPREAD=1 -DKNOWNI=1 -DEVENLY=1 -DCACHES=3 -DPRUNER=1 -DSWIFT=1 src/tentime.c -lm -o $O/tentime
export MARGIN=1 REPLIES=3 BELIEVE=1.5 FLOOR=1e-6 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net PRUNE=8,.50 ONE="5 1.5" SHAPE1=.50,3,.50,1 TWO=.025 SHAPE2=.50,3,.50,1,3,.50,1
one(){ o=$O/$1; [ -f $o.done ] && return; $O/tenrival quarrels $B $A $1 500 $SHARE $o.spots > $o.csv 2> $o.count; n=$(($(wc -l < $o.csv)-1))
 for x in A B; do TRACE=$o-$x.trace FROM=$o.spots $O/tentime 0 $((2*n)) ${!x} > $o-$x.csv; [ $(wc -l < $o-$x.csv) = $((2*n*EACH+1)) ] || { echo "FAILED $1" >&2; exit 255; }; done; echo x > $o.done; }; export -f one
seq $2 500 $(($2+$3-1)) | xargs -P${6:-4} -I{} bash -c 'one {}'
