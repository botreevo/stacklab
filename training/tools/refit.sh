#!/bin/bash
# Give a network its own pruning network and search table. About 1 hour 30 minutes on four cores, and it carries on from the last finished step.
# usage, from training/: [FLAGS="-DTETRIS_ONLY=1"] tools/refit.sh NETWORK OUTDIR "MAKE OPTIONS"
# e.g. FLAGS=-DTETRIS_ONLY=1 tools/refit.sh models/taught/tetris-only-1-24000-avg3000.bin fit "ARCH=native SPATIAL=1 WIDTH=16 CAP=340 DELTA=2"
# Settings, in seconds: LABEL=900 (two cores), FIT=3000 (one core), RECORD=1200 (four cores). PYTHON= needs torch and numpy.
# PRUNER_STEPS=n fits for n steps instead of FIT seconds, on PRUNER_THREADS threads (1).
# REPLAY=1 also replays stopping rules on the records (one core, about 20 minutes): a report, not needed for the table.
# Writes OUTDIR/pruner.net, screen.csv (held-out quality), adaptive.txt (two ahead) and three.txt (three ahead: the one to race with).
# Networks that play for Tetrises only need FLAGS=-DTETRIS_ONLY=1 here and in the race build.
set -e
net=$(realpath "$1"); mkdir -p "$2"; out=$(realpath "$2"); options=$3; py=${PYTHON:-python3}; tools=$PWD/tools
b=$out/build; make -s $options CFLAGS="$FLAGS" BUILD="$b" "$b/prunedata" "$b/prunescreen"
make -s $options CFLAGS="$FLAGS -DTHIRD=1 -DFAST=1 -DWAYS=1024" BUILD="$b/third" "$b/third/searchrecord"
step(){ [ -s "$1" ] || { local to=$1; shift; "$@" > "$to.tmp" && mv "$to.tmp" "$to"; }; } # step FILE COMMAND: skipped when FILE is there
all(){ for p in $(jobs -p); do wait $p; done; }
if ! [ -s "$out/pruner.net" ]; then
 for s in 1 2; do step "$out/label$s.bin" "$b/prunedata" 77700000$s ${LABEL:-900} "$net" & done; all
 STEPS=$PRUNER_STEPS THREADS=${PRUNER_THREADS:-1} "$py" "$tools/pruner.py" "$out/pruner.tmp" 16 24 128 ${FIT:-3000} 40 "$out"/label[12].bin > "$out/pruner.log"; mv "$out/pruner.tmp" "$out/pruner.net"
fi
step "$out/held.bin" "$b/prunedata" 888000001 15 "$net"
step "$out/screen.csv" "$b/prunescreen" "$out/pruner.net" "$out/held.bin"; grep "mass 0.800" "$out/screen.csv"
export PRUNER_NET=$out/pruner.net
for s in 1 2 3 4; do step "$out/record$s.csv" "$b/third/searchrecord" 99000000$s ${RECORD:-1200} "$net" & done; all
cd "$out"; REPLAY=${REPLAY:-0} "$py" -W ignore "$tools/adaptive.py" record[1-4].csv > replay.txt; "$py" "$tools/adaptive3.py" adaptive.txt three.txt record[1-4].csv
rm -f label[12].bin held.bin; echo "done: $out/pruner.net $out/three.txt"
