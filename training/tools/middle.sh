#!/bin/bash
# A network for the long middle of 1,000-piece races: PLAN.md, "A network for the long middle of 1,000 pieces". One command; run it again and it restarts whatever is missing.
#   tools/middle.sh WORK     deals 711 and 712, 6,000 updates of searching self-play at clocks 301 to 340 only, the record network frozen below, playout labels in every small batch. About two and a half hours, a core a run.
# LABELS_FILE and LEAVES_FILE as in tools/keep.sh
set -e; mkdir -p $1/bin; W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; C=$PWD/models/playouts/tetris-only-1-leaffit-then-playouts-1.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DFAST=1 -DSWIFT=1 -DTETRIS_ONLY=1"
export PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net FROZEN=$C LABELS_FILE=$(realpath ${LABELS_FILE:?}) LEAVES_FILE=$(realpath ${LEAVES_FILE:?}) PER=8 WEIGHT=3000 SELF=1
[ -x $W/bin/middle ] || gcc $F -DLABELS=1 -DLOOK=3 -DLOOKPLAY=1 -DLOOKMASS=.9f -DMID=300 -DCACHES=2 src/pool.c -lm -o $W/bin/middle
R=$W/main; if [ ! -f $R/runs.json ]; then mkdir -p $R
 for d in 711 712; do LABELS_SEED=$d python3 tools/startfrom.py $W/bin/middle $C $d $R/from-$d > $R/from-$d.txt & done; for j in $(jobs -p); do wait $j; done; cat $R/from-*.txt
 python3 - $W $R $C <<'P'
import json, sys
W, R, C = sys.argv[1:]
json.dump([dict(name=f'middle-{d}', train=W + '/bin/middle', state=f'{R}/from-{d}/state.bin', log=f'{R}/from-{d}/training.csv', model=C, updates=6000, chunk=60, size=1, rate=3e-5, env=dict(LABELS_SEED=str(d))) for d in (711, 712)], open(R + '/runs.tmp', 'w'), indent=1)
P
 mv $R/runs.tmp $R/runs.json
fi
exec python3 tools/carry.py $R
