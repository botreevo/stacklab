#!/bin/bash
# Self-play from the best player's network, with search and without: PLAN.md, "Does self-play that searches improve today's record?". tools/after.sh WORK
# Two runs of each kind, the same two deals of pieces, 12,000 updates at .00003, a core each. One command: run it again and it restarts whatever is missing.
# WORK/runs/KIND-DEAL/mark-N/avg-1000.bin and avg-3000.bin are the averages at a quarter, half, three quarters and the end; N counts the 200 warming updates.
set -e; mkdir -p $1/bin; W=$(cd $1 && pwd); cd "$(dirname "$0")/.."; C=$PWD/models/playouts/tetris-only-1-leaffit-then-playouts-1.bin
F="-std=gnu11 -O3 -march=native -mprefer-vector-width=512 -fopenmp-simd -Isrc -DWIDTH=16 -DCAP=340 -DROLL=0 -DSLIDING=0 -DDECAY=0 -DBANDROWS=5 -DSPATIAL=1 -DDELTA=2 -DEXPECT=1 -DFAST=1 -DSWIFT=1 -DTETRIS_ONLY=1"
export PRUNER_NET=$PWD/models/pruner/tetris-only-1-24000-avg3000-medium.net
[ -x $W/bin/ordinary-1 ] || { gcc $F src/pool.c -lm -o $W/bin/ordinary-1; gcc $F -DLOOK=3 -DLOOKPLAY=1 -DLOOKMASS=.9f src/pool.c -lm -o $W/bin/searching-1; }
if [ ! -f $W/runs/runs.json ]; then mkdir -p $W/runs
 for d in 701 702; do for k in ordinary searching; do python3 tools/startfrom.py $W/bin/$k-1 $C $d $W/from-$k-$d; done; done
 python3 - $W $C <<'P'
import json, sys
W, C = sys.argv[1:]; json.dump([dict(name=f'{k}-{d}', train=f'{W}/bin/{k}-1', state=f'{W}/from-{k}-{d}/state.bin', log=f'{W}/from-{k}-{d}/training.csv', model=C, updates=12000, chunk=40, size=1, rate=3e-5) for k in ('searching', 'ordinary') for d in (701, 702)], open(W + '/runs/runs.json', 'w'), indent=1)
P
fi
exec python3 tools/carry.py $W/runs
