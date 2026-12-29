#!/bin/bash
# A perfect-ten network taught its last pieces from the exact count (RESULTS.md, "Taught by the exact count..."). From training/, with build/table10.bin made.
#   tools/tencounted.sh build OUT
#   tools/tencounted.sh lessons OUT LOT 11|12 SECONDS     lessons from OUT/c/LOT.claims and .boards (src/tenreplay.c) to OUT/l/LOT-ROOT.les
#   tools/tencounted.sh fit OUT NAME SEED STEPS           learns from lots 0 to 13, checks on 14 and 15, to OUT/f/NAME.bin
#   tools/tencounted.sh judge OUT NAME NET                NET with the best player's late search on the counted positions in OUT/bank, to OUT/j. Then python3 tools/tencountread.py OUT/j OLD NEW...
set -e; o=$(mkdir -p $2/{l,f,j}; cd $2; pwd); T=$PWD; C=$T/models/hundred/ten-candidate-1.bin
export BELIEVE=10 FLOOR=1e-6 PRUNE=8,.85 PRUNER_NET=$T/models/pruner/ten-ending-4-by-chance-1.net MARGIN=1 REPLIES=3 TEN_TABLE=$T/build/table10.bin
F="-std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DDECAY=0 -DBANDROWS=5 -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DSPATIAL=1 -DDELTA=2 -DCACHES=3 -mprefer-vector-width=512"; P="$F -DEXPECT=1 -DSURVIVAL=0 -DTEN=1 -DPRUNER=1 -DFAST=1 -DSWIFT=1"
case $1 in
build) gcc $P src/tencounts.c -lm -o $o/counts; gcc $P src/tentime.c -lm -o $o/tentime; gcc $P src/tenreplay.c -lm -o $o/replay; gcc $F -DSPREAD=1 -DTETRIS_ONLY=1 fitted/tencountfit.c -lm -o $o/fit;;
lessons) f=$o/l/$3-$4.les; ROOT=$4 $o/counts $C .003 $([ $4 = 12 ] && echo 400 || echo 0) $5 $f.t $o/c/$3; mv $f.t $f;;
fit) L=; for i in 14 15 $(seq 0 13); do L="$L $o/l/$i-12.les $o/l/$i-11.les"; done; GAP=${GAP:-100} LOG=${LOG:-.3} RATE=${RATE:-1e-3} EVERY=${EVERY:-40000} $o/fit $4 $5 $C $o/f/$3.bin 4 $L > $o/f/$3.log;;
judge) export TABLE=10 LASTDEEP=1 SETTINGS=$T/results/tens/last/ways.txt TRY=keep95 PRUNE=8,.85
 for n in 9 10 11 12; do x=$o/bank/x$n.csv; [ $n = 12 ] && x=$o/bank/x12part.csv; VALUES=1 $o/tentime edges $o/bank/all $x $4 > $o/j/$3-${n}v.csv & env -u VALUES $o/tentime edges $o/bank/all $x $4 > $o/j/$3-${n}c.csv; wait; done;;
esac
