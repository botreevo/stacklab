#!/bin/bash
# The favour at which each smaller or slipping player wins half its 340-piece races against taught seed 1:
#   bash tools/favour.sh DIR
# DIR keeps every race, so a stopped run carries on. About 2.5 hours on four cores. Tables go to DIR; results/favour has ours.
set -e; mkdir -p $1/nets $1/build; O=$(cd $1; pwd); bash tools/moderacebuild.sh $O/build 59 14
C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DLONG_CYCLE=1 -DCAP=340 -fPIC -shared -fvisibility=hidden"
R="-DSPATIAL=1 -DDELTA=2 -DFAST=1 -mprefer-vector-width=512"
$C $R -DWIDTH=16 src/judgerace.c -lm -o $O/build/j-rc.so
$C $R -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 src/judgerace.c -lm -o $O/build/j-s8.so
$C $R -DWIDTH=4 -DROWF=8 -DCOLF=4 -DHID=16 src/judgerace.c -lm -o $O/build/j-s4.so
for n in 14 59; do $C -DSPATIAL=0 -DDELTA=0 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=$n src/judgerace.c -lm -o $O/build/j-c$n.so; done
cp models/taught/five-pair-1-24000-avg3000.bin $O/nets/rc.bin; cp results/size/xs-1103189712-16000.bin $O/nets/s8.bin
cp results/size4000/rc15-100000005-steered-40000.bin $O/nets/s4.bin
cp models/small/totals-1003-642556484-10000.bin $O/nets/c59.bin; cp models/small/totals-238-642556484-10000.bin $O/nets/c14.bin
cp results/favour/players.txt results/favour/again.csv $O; F=$PWD/tools/favour.py; cd $O
M="c14 c59 s4 s8 rc-near5 rc-near10 rc-near20"; J="c14-judged s8-judged"
python3 $F sweep players.txt rc sweep.csv $M
FROM=sweep.csv python3 $F refine players.txt rc refine.csv $M          # THREE=1 plays three budgets a match, as our first five rows did
FROM=refine.csv RACES=races.csv.gz python3 $F final players.txt rc final.csv $M
FROM=again.csv FIRST=30001 RACES=races-again.csv.gz python3 $F final players.txt rc final-again.csv c59 rc-near5 rc-near20
python3 $F sweep players.txt rc sweep-judged.csv $J                    # the strong network judges the weaker one's pieces
FROM=sweep-judged.csv python3 $F refine players.txt rc refine-judged.csv $J
FROM=refine-judged.csv RACES=races-judged.csv.gz python3 $F final players.txt rc final-judged.csv $J
export WAYS=help # beginners: slips on 10% and 20% of moves against 5%, and 20% against 10%
level(){ python3 $F sweep players.txt $1 sweep-$2.csv $3; FROM=sweep-$2.csv python3 $F refine players.txt $1 refine-$2.csv $3; FROM=refine-$2.csv RACES=races-$2.csv.gz python3 $F final players.txt $1 final-$2.csv $3; }
level opponent beginner "rc-near10 rc-near20"; level opponent10 beginner10 rc-near20
