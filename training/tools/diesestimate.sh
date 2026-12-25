#!/bin/bash
# Replay estimates of the player reallives.sh calls DIES, as for real-lives/estimates.csv: diesestimate.sh OUT.csv WORK SEEDS
# ONLY=play stops after the ordinary play. Its seeds are dealt over WORKERS=4, whatever the machine, so that they repeat.
set -e; mkdir -p "$2"; O=$(realpath -m "$1"); W=$(realpath "$2"); cd "$(dirname "$0")/.."
export WORKERS=4 WIDTH=24 SPATIAL=1 DELTA=2 PRUNE_MASS=.9 PRUNE_BELOW=-10 PRUNER_NET=$PWD/models/pruner/endless-steady40-54-by-losses-1.net PIECES=500000 TIMES=10,20,10,10 SEEDS=$3 WORK=$W
FLAGS="-DROWF=36 -DCOLF=24 -DHID=96 -DSTART=-10 -DFAST=1 -mprefer-vector-width=512 -DTETRIS_ONLY=1 -DSWIFT=2 -DPRUNED=1" python3 tools/searchlives.py "$O" models/tetris-s24-36-24-96-steady40-61-long.bin 3869700486.4553767 '3@-16+2x3@-12*0.0001'
