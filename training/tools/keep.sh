#!/bin/bash
# Self-play from the best player's network with playout labels in every small batch: PLAN.md, "Self-play that keeps the playout labels". One command a stage; run it again and it restarts whatever is missing.
#   tools/keep.sh WORK trial             960 updates at each of four weights of the labels, deal 703
#   tools/keep.sh WORK main WEIGHT       deals 701 and 702, 6,000 updates with the labels kept ("kept"), and with the labels alone ("labels")
# WORK/labels.pack: fitted/labelpack.c on the labels of tools/learn.sh, whose 8.leaves is LEAVES_FILE. A core a run.
set -e; mkdir -p $1/bin; W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; C=$PWD/models/playouts/tetris-only-1-leaffit-then-playouts-1.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DFAST=1 -DSWIFT=1 -DTETRIS_ONLY=1"
export PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net LABELS_FILE=$W/labels.pack LEAVES_FILE=${LEAVES_FILE:?} PER=8
[ -x $W/bin/kept-1 ] || gcc $F -DLABELS=1 -DLOOK=3 -DLOOKPLAY=1 -DLOOKMASS=.9f src/pool.c -lm -o $W/bin/kept-1
R=$W/$2; if [ ! -f $R/runs.json ]; then mkdir -p $R
 if [ $2 = trial ]; then N=960; echo "w300 300 1 703
w1000 1000 1 703
w3000 3000 1 703
w10000 10000 1 703" > $R/list; else N=6000; echo "kept-701 $3 1 701
kept-702 $3 1 702
labels-701 $3 0 701
labels-702 $3 0 702" > $R/list; fi
 while read name weight self deal; do (WEIGHT=$weight SELF=$self LABELS_SEED=$deal python3 tools/startfrom.py $W/bin/kept-1 $C $deal $R/from-$name > $R/from-$name.txt) & done < $R/list; for j in $(jobs -p); do wait $j; done; cat $R/from-*.txt
 python3 - $W $R $C $N <<'P'
import json, sys
W, R, C, N = sys.argv[1:]; L = [l.split() for l in open(R + '/list')]
json.dump([dict(name=n, train=W + '/bin/kept-1', state=f'{R}/from-{n}/state.bin', log=f'{R}/from-{n}/training.csv', model=C, updates=int(N), chunk=60, size=1, rate=3e-5, env=dict(WEIGHT=w, SELF=s, LABELS_SEED=d)) for n, w, s, d in L], open(R + '/runs.tmp', 'w'), indent=1)
P
 mv $R/runs.tmp $R/runs.json
fi
exec python3 tools/carry.py $R
