#!/bin/bash
# Each game twice, forked at 20 to come (TWIN in src/tentime.c): ten-candidate-1 with deep80-12-85-t80, and the same with TABLE=10.   tools/tentwin.sh OUT FIRST GAMES
# Lots of 250 on 4 cores: OUT/cand1-F and OUT/table-F, .csv and .trace. Finished lots are kept: run it again to go on. One OUT folder a build.
cd "$(dirname "$0")/.."; mkdir -p $1; export O=$(realpath $1) BELIEVE=10 FLOOR=1e-6 SCRATCH=columns PRUNE=8,.85 PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net N=deep80-12-85-t80
[ -x $O/bin/tentime ] || MODEL=models/hundred/ten-candidate-1.bin tools/tentime.sh $O/bin $N 0 0
one(){ [ -s $O/table-$1.csv ] && return; d=$O/w$1; mkdir -p $d; ln -sf $O/bin/tentime $d/tentime; TWIN=$d/t MODEL=models/hundred/ten-candidate-1.bin tools/tentime.sh $d $N $1 250 1 && [ $(wc -l < $d/t) = 251 ] && [ $(wc -l < $d/$N-$1.csv) = 251 ] && mv $d/$N-$1.trace $O/cand1-$1.trace && mv $d/$N-$1.csv $O/cand1-$1.csv && mv $d/t.trace $O/table-$1.trace && mv $d/t $O/table-$1.csv || { echo FAILED $1; exit 255; }; }; export -f one
date -u; seq $2 250 $(($2+$3-1)) | xargs -P4 -I{} bash -c 'one {}'; date -u
