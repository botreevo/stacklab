#!/bin/bash
# Lives under the budget rule of luck, whoever plays and whoever the dealer judges by (PLAN.md, "An endless player trained for −5 luck"). usage, from training/:
#   tools/minuslives.sh build OUT            the player OUT/le and the judge OUT/judge.so
#   PLAYER=net PLAYER_PRICE=points [JUDGE=net JUDGE_PRICE=points JUDGE_HEAD=file LEVEL=-5 CAP=3000000 CORES=4] tools/minuslives.sh play OUT NAME FIRST LIVES
# A price is in points, 1,200 a Tetris. The judge is steady-value unless said. One file a life, OUT/NAME/SEED, luckendless.c's line; finished ones are kept, so run it again to carry on. NAME.csv has them all.
set -e; o=$(mkdir -p $2; cd $2; pwd)
if [ $1 = build ]; then tools/endlessapp.sh $o/le src/luckendless.c
 gcc -std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -shared -fPIC -Isrc -DCAP=1 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DWIDTH=16 -DROWF=24 -DCOLF=16 -DHID=64 -DSTART=-10 -DFAST=1 -DTETRIS_ONLY=1 -DSWIFT=2 -DLONG_CYCLE=1 -DPRUNED=1 src/luckjudge.c -lm -ldl -o $o/judge.so; exit; fi
steady=$PWD/models/tetris-s16-24-16-64-steady40-61-further.bin; head=$PWD/models/app/forecast-endless-further.bin
export MODEL=$PLAYER PRICE=$PLAYER_PRICE HEAD=$head JUDGE=${JUDGE:-$steady} JUDGE_PRICE=${JUDGE_PRICE:-1907694129.84} JUDGE_HEAD=${JUDGE_HEAD:-$head} JUDGE_LIB=$o/judge.so LEVEL=${LEVEL:--5} NES=$PWD/app/nes-value.weights WORTH=look TABLE=$PWD/results/luck/budget/endless/table.txt SEARCH=3 o d=$o/$3 cap=${CAP:-3000000}
mkdir -p $d; seq $4 $(($4+$5-1)) | xargs -P${CORES:-4} -I{} bash -c '[ -s $d/{} ] || { $o/le {} 1 $cap > $d/{}.part && mv $d/{}.part $d/{}; }'
{ echo game,pieces,tetrises,other_lines,topped_out,push_spent,most_in_a_deal,most_over,left; for i in $(seq $4 $(($4+$5-1))); do cat $d/$i; done; } > $o/$3.csv
