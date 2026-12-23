#!/bin/bash
# The luck, from -2 to 2, at which each smaller or slipping player wins half its 340-piece races against taught seed 1:
#   bash tools/lucklevel.sh DIR
# As tools/favour.sh, with each player's forecast from models/luck. About 1.5 hours on four cores. Our tables: results/luck/level.
set -e; mkdir -p $1/nets $1/build $1/fore; O=$(cd $1; pwd); bash tools/moderacebuild.sh $O/build 59 14
C="gcc -std=gnu11 -O3 -march=native -fopenmp-simd -Isrc -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DCAP=340 -shared -fPIC -fvisibility=hidden"
R="-DSPATIAL=1 -DDELTA=2 -DFAST=1 -mprefer-vector-width=512"; J=src/judgeluck.c
$C $R -DWIDTH=16 $J -lm -ldl -o $O/build/l-rc.so
$C $R -DWIDTH=8 -DROWF=12 -DCOLF=8 -DHID=32 $J -lm -ldl -o $O/build/l-s8.so
$C $R -DWIDTH=4 -DROWF=8 -DCOLF=4 -DHID=16 $J -lm -ldl -o $O/build/l-s4.so
for n in 14 59; do $C -DSPATIAL=0 -DDELTA=0 -DCOLUMNS=3 -DBUMPS=0 -DWIDTH=$n $J -lm -ldl -o $O/build/l-c$n.so; done
$C $R -DWIDTH=16 src/features.c -lm -ldl -o $O/build/features.so
cp models/taught/five-pair-1-24000-avg3000.bin $O/nets/rc.bin; cp results/size/xs-1103189712-16000.bin $O/nets/s8.bin
cp results/size4000/rc15-100000005-steered-40000.bin $O/nets/s4.bin
cp models/small/totals-1003-642556484-10000.bin $O/nets/c59.bin; cp models/small/totals-238-642556484-10000.bin $O/nets/c14.bin
f(){ cp models/luck/$2-forecast.net $O/fore/$1.net; cp results/luck/$3-table.csv $O/fore/$1.csv; }; T=five-pair-1-24000
f rc $T taught; f slip.05 $T-slips-05 $T-slips-05; f slip.1 $T-slips-10 slips; f slip.2 $T-slips-20 $T-slips-20
f s8 weights-13342 weights-13342; f s4 weights-4178 weights-4178; f c59 weights-1003 weights-1003; f c14 weights-238 weights-238
cp results/luck/level/players.txt results/luck/level/again.csv $O; F=$PWD/tools/favour.py; cd $O
export DEAL=luck GRID=0,.25,.5,.75,1,1.25,1.5,2 FEATURES=build/features.so FEATURES_MODEL=nets/rc.bin; M="c14 c59 s4 s8 rc-near5 rc-near10 rc-near20"
python3 $F sweep players.txt rc sweep.csv $M; FROM=sweep.csv python3 $F refine players.txt rc refine.csv $M
FROM=refine.csv RACES=races.csv.gz python3 $F final players.txt rc final.csv $M; export WAYS=help
FROM=again.csv FIRST=30001 RACES=races-again.csv.gz python3 $F final players.txt rc final-again.csv s4
python3 $F sweep players.txt opponent sweep-beginner.csv rc-near10 rc-near20; python3 $F sweep players.txt opponent10 sweep-beginner10.csv rc-near20
