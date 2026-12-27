#!/bin/bash
# The search of the training games (src/tensearch.h) against the player's own (src/tentime.c): the same games move for move, down to 12 pieces to come.   tests/tensearch.sh OUT MODEL GAMES     MODEL: columns, well on the right (tools/tenturn.py ... same). SHAPE in the environment for a larger one, as in tools/tenscratch.sh
set -e; mkdir -p $1; O=$(realpath $1) M=$(realpath $2) N=${3:-500}; cd "$(dirname "$0")/.."; export TEN_TABLE=$PWD/build/table10.bin PRUNER_NET=$PWD/models/pruner/ten-ending-4-by-chance-1.net BELIEVE=1.5
gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=100 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DSURVIVAL=0 -DTEN=1 -DTENQUIT=0 -DRESTART=2 -DFAST=1 -DSWIFT=1 $SHAPE tests/tensearch.c -o $O/check -lm
for s in "one 3 1 .5,1,.5,1" "two 5 1.5 .5,1,.5,1 .025 .5,1,.5,1,1,.5,1"; do n=${s%% *}; echo "$s" > $O/$n.set; TENSEARCH_AS="${s#* }" $O/check 47100000 $N $M > $O/$n.txt
 FLOOR=2e-6 SCRATCH=columns SETTINGS=$O/$n.set PRUNE=8,.90 MODEL=$M tools/tentime.sh $O/games $n 47100000 $N; python3 tests/tensearch.py $O/$n.txt $O/games/$n 47100000 $N; done
