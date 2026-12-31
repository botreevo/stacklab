#!/bin/bash
# Makes the close pairs of PLAN.md, "Close calls and unfamiliar boards", in order: test pairs and the second judge's word on them first, then tuning pairs, then training pairs in tens of 500.
# usage, from training/: tools/makepairs.sh OUT [TRAIN...]     TRAIN is which of the ten training parts to make, 0 to 9, and then nothing else, so that two machines can share them. Rerun to go on: finished files are kept. Each part has pairs.txt and play-*.bin; read with tools/closepairs.py
set -e; O=$(cd "$1" && pwd); M=$PWD/models/tetris-s16-24-16-64-left-wells-71.bin; J=$PWD/models/tetris-s24-36-24-96-steady40-61-long.bin
[ -x $O/pairs ] || tools/endlessapp.sh $O/pairs src/closepairs.c; [ -x $O/pairs-big ] || BIG=1 tools/endlessapp.sh $O/pairs-big src/closepairs.c
part(){ # NAME SEED PLAIN HIGH RARE PLAYS: kinds take seeds SEED to SEED+2, the plays SEED+3
 d=$O/$1; mkdir -p $d; [ -e $d/done ] && return
 [ -s $d/pairs.txt ] || { PRICE=2768232886 $O/pairs find $M $2 plain $3 > $d/plain & PRICE=2768232886 $O/pairs find $M $(($2+1)) high $4 > $d/high & PRICE=2768232886 $O/pairs find $M $(($2+2)) rare $5 > $d/rare & wait; cat $d/plain $d/high $d/rare > $d/part; mv $d/part $d/pairs.txt; rm $d/plain $d/high $d/rare; }
 # in 20 pieces, each kept once whole, so a restart loses little. A pair's plays are the same however they're shared out
 seq 0 19 | D=$d P=$O/pairs M=$M SEED=$(($2+3)) N=$6 xargs -P4 -I{} bash -c 'f=$D/play-{}; [ -e $f.bin ] || { PRICE=2768232886 MARGIN=.1 SHARE={}/20 $P play $M $SEED $N $f.part < $D/pairs.txt > $f.csv && mv $f.part $f.bin; }'
 [ $(ls $d/play-*.bin | wc -l) = 20 ]; touch $d/done; echo "$1 $(date -u +%T)"; }
train(){ part train-$1 $((78000+100*$1)) 250 125 125 1000; }; if [ $# -gt 1 ]; then shift; for k; do train $k; done; echo PAIRSDONE; exit; fi
part test-a 77000 150 75 75 2000
d=$O/judge; mkdir -p $d; [ -e $d/done ] || { for i in 0 1 2 3; do PRICE=${JUDGE_PRICE:-7004157880} MARGIN=.1 SHARE=$i/4 $O/pairs-big play $J 77009 1000 $d/play-$i.bin < $O/test-a/pairs.txt > $d/play-$i.csv & done; wait; touch $d/done; }; echo "JUDGED $(date -u +%T)"
part test-b 77100 350 175 175 2000; part tune 77200 250 125 125 1000
for k in 0 1 2 3 4 5 6 7 8 9; do train $k; done; echo PAIRSDONE
