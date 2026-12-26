#!/bin/bash
# Where a deeper search gains (PLAN.md, "most of the deep search's gain at 5 ms a move?"): tools/tenwhere.sh OUT FIRST GAMES   4 cores.
# Boards from taught90's games on those deals, then the landing of every setting of SETTINGS (results/tens/pruner/settings-where.txt) on them, in OUT/FIRST: bank and all0-3.csv.
# With JUDGE=network also the chance of the landings that differ, by a search four pieces ahead ending in it: judged0-3.csv. A finished step is kept. tools/tenwhere.py reads the folder.
set -e; mkdir -p $1/$2; O=$(cd $1 && pwd); K=$O/$2; cd "$(dirname "$0")/.."; R=$PWD
export SCRATCH=columns BELIEVE=1.5 FLOOR=1e-6 MARGIN=1 REPLIES=3 PRUNE=8,.90 PRUNER_NET=$R/models/pruner/ten-ending-4-by-chance-1.net TEN_TABLE=$R/build/table10.bin
M=m:$R/models/hundred/ten-ending-4.bin; T=$O/tentime; S=${SETTINGS:-$R/results/tens/pruner/settings-where.txt}; [ -x $T ] || SETTINGS= tools/tentime.sh $O taught90 1 0
all(){ for p in ${P[@]}; do wait $p; done; P=(); }; n=$(($3/4))
[ -s $K/bank ] || { for i in 0 1 2 3; do ONE="5 1.5" SHAPE1=.90,3,.90,1 TWO=.025 SHAPE2=.90,3,.90,1,3,.90,1 BANK=$K/b$i SHARE=.01 $T $(($2+i*n)) $n $M > $K/games$i.csv & P+=($!); done; all; cat $K/b[0-3] > $K/bank.t; mv $K/bank.t $K/bank; rm $K/b[0-3]; }
[ -s $K/all3.csv ] || { for i in 0 1 2 3; do PART=$i,4 $T scores $K/bank $S $M > $K/t$i & P+=($!); done; all; for i in 0 1 2 3; do mv $K/t$i $K/all$i.csv; done; }
[ -z "$JUDGE" ] || [ -s $K/judged3.csv ] || { for i in 0 1 2 3; do REF=.9,2,.9,1,3,.9,1,4,.9,1.5 $T judge $K/bank $K/all$i.csv $JUDGE > $K/t$i & P+=($!); done; all; for i in 0 1 2 3; do mv $K/t$i $K/judged$i.csv; done; }
echo "$2 done $(date -u +%T)"
